// prg_engine_cursor.inl
// PrgRuntimeSession::Impl method group. Included inside Impl struct in prg_engine.cpp.
// This file must not be compiled separately.

        static constexpr int kFirstWorkArea = 1;
        static constexpr int kLastWorkArea = 32767;

        int next_available_work_area() const
        {
            const auto &session = current_session_state();
            int candidate = std::clamp(session.next_work_area, kFirstWorkArea, kLastWorkArea);
            const int first_candidate = candidate;
            do
            {
                if (!session.cursors.contains(candidate))
                {
                    return candidate;
                }
                candidate = candidate == kLastWorkArea ? kFirstWorkArea : candidate + 1;
            } while (candidate != first_candidate);

            // SELECT(0) reports zero when the bounded VFP work-area set is full.
            // Callers that open a cursor will surface their existing target failure.
            return 0;
        }

        int allocate_work_area()
        {
            DataSessionState &session = current_session_state();
            const int allocated = next_available_work_area();
            if (allocated == 0)
            {
                return 0;
            }
            session.next_work_area = allocated == kLastWorkArea ? kFirstWorkArea : allocated + 1;
            return allocated;
        }

        int reserve_work_area(int requested_area)
        {
            DataSessionState &session = current_session_state();
            if (requested_area <= 0)
            {
                return allocate_work_area();
            }
            if (requested_area > kLastWorkArea)
            {
                return 0;
            }
            if (requested_area >= session.next_work_area)
            {
                session.next_work_area = requested_area == kLastWorkArea ? kFirstWorkArea : requested_area + 1;
            }
            return requested_area;
        }

        int select_work_area(int requested_area)
        {
            DataSessionState &session = current_session_state();
            requested_area = reserve_work_area(requested_area);
            if (requested_area == 0)
            {
                // Exhaustion is a failure sentinel; a failed SELECT/USE must
                // leave the previously selected work area unchanged.
                return 0;
            }
            session.selected_work_area = requested_area;
            return session.selected_work_area;
        }

        CursorState *find_cursor_by_area(int area)
        {
            auto &session = current_session_state();
            const auto found = session.cursors.find(area);
            return found == session.cursors.end() ? nullptr : &found->second;
        }

        const CursorState *find_cursor_by_area(int area) const
        {
            const auto &session = current_session_state();
            const auto found = session.cursors.find(area);
            return found == session.cursors.end() ? nullptr : &found->second;
        }

        CursorState *find_cursor_by_alias(const std::string &alias)
        {
            const std::string normalized = normalize_identifier(alias);
            if (normalized.empty())
            {
                return find_cursor_by_area(current_selected_work_area());
            }

            auto &session = current_session_state();
            const auto found = std::find_if(session.aliases.begin(), session.aliases.end(), [&](const auto &pair)
                                            { return normalize_identifier(pair.second) == normalized; });
            if (found == session.aliases.end())
            {
                return nullptr;
            }
            return find_cursor_by_area(found->first);
        }

        const CursorState *find_cursor_by_alias(const std::string &alias) const
        {
            const std::string normalized = normalize_identifier(alias);
            if (normalized.empty())
            {
                return find_cursor_by_area(current_selected_work_area());
            }

            const auto &session = current_session_state();
            const auto found = std::find_if(session.aliases.begin(), session.aliases.end(), [&](const auto &pair)
                                            { return normalize_identifier(pair.second) == normalized; });
            if (found == session.aliases.end())
            {
                return nullptr;
            }
            return find_cursor_by_area(found->first);
        }

        CursorState *find_cursor_by_source_path(const std::string &path)
        {
            const std::string normalized_path = normalize_path(path);
            if (normalized_path.empty())
            {
                return nullptr;
            }
            std::string default_table_path = normalized_path;
            if (copperfin::platform::path_from_utf8_string(default_table_path).extension().empty())
            {
                default_table_path += ".dbf";
            }

            auto &session = current_session_state();
            const auto found = std::find_if(
                session.cursors.begin(),
                session.cursors.end(),
                [&](const auto &entry)
                {
                    const CursorState &cursor = entry.second;
                    return !cursor.source_path.empty() &&
                           (paths_equal_for_platform(cursor.source_path, normalized_path) ||
                            paths_equal_for_platform(cursor.source_path, default_table_path));
                });
            return found == session.cursors.end() ? nullptr : &found->second;
        }

        const CursorState *find_cursor_by_source_path(const std::string &path) const
        {
            const std::string normalized_path = normalize_path(path);
            if (normalized_path.empty())
            {
                return nullptr;
            }
            std::string default_table_path = normalized_path;
            if (copperfin::platform::path_from_utf8_string(default_table_path).extension().empty())
            {
                default_table_path += ".dbf";
            }

            const auto &session = current_session_state();
            const auto found = std::find_if(
                session.cursors.begin(),
                session.cursors.end(),
                [&](const auto &entry)
                {
                    const CursorState &cursor = entry.second;
                    return !cursor.source_path.empty() &&
                           (paths_equal_for_platform(cursor.source_path, normalized_path) ||
                            paths_equal_for_platform(cursor.source_path, default_table_path));
                });
            return found == session.cursors.end() ? nullptr : &found->second;
        }

        CursorState *resolve_cursor_target(const std::string &designator)
        {
            const std::string trimmed = trim_copy(designator);
            if (trimmed.empty())
            {
                return find_cursor_by_area(current_selected_work_area());
            }

            const std::string normalized_designator =
                trimmed.size() >= 2U && trimmed.front() == '\'' && trimmed.back() == '\''
                    ? unquote_string(trimmed)
                    : trimmed;

            const bool numeric_selection = std::all_of(normalized_designator.begin(), normalized_designator.end(), [](unsigned char ch)
                                                       { return std::isdigit(ch) != 0; });
            if (numeric_selection)
            {
                const auto parsed_area = copperfin::platform::try_parse_invariant_integer<int>(normalized_designator);
                return parsed_area.has_value() ? find_cursor_by_area(*parsed_area) : nullptr;
            }
            if (CursorState *cursor = find_cursor_by_alias(normalized_designator))
            {
                return cursor;
            }
            return find_cursor_by_source_path(normalized_designator);
        }

        const CursorState *resolve_cursor_target(const std::string &designator) const
        {
            const std::string trimmed = trim_copy(designator);
            if (trimmed.empty())
            {
                return find_cursor_by_area(current_selected_work_area());
            }

            const std::string normalized_designator =
                trimmed.size() >= 2U && trimmed.front() == '\'' && trimmed.back() == '\''
                    ? unquote_string(trimmed)
                    : trimmed;

            const bool numeric_selection = std::all_of(normalized_designator.begin(), normalized_designator.end(), [](unsigned char ch)
                                                       { return std::isdigit(ch) != 0; });
            if (numeric_selection)
            {
                const auto parsed_area = copperfin::platform::try_parse_invariant_integer<int>(normalized_designator);
                return parsed_area.has_value() ? find_cursor_by_area(*parsed_area) : nullptr;
            }
            if (const CursorState *cursor = find_cursor_by_alias(normalized_designator))
            {
                return cursor;
            }
            return find_cursor_by_source_path(normalized_designator);
        }

        void close_cursor(const std::string &designator)
        {
            DataSessionState &session = current_session_state();
            CursorState *cursor = resolve_cursor_target(designator);
            if (cursor == nullptr)
            {
                return;
            }
            const int closed_work_area = cursor->work_area;
            if (session.selected_work_area == cursor->work_area)
            {
                session.selected_work_area = cursor->work_area;
            }
            release_shared_lock_ownership_for_cursor(*cursor, session, current_data_session);
            session.relations.erase(
                std::remove_if(
                    session.relations.begin(),
                    session.relations.end(),
                    [&](const DataSessionState::RelationState &relation)
                    {
                        return relation.parent_work_area == closed_work_area ||
                               relation.child_work_area == closed_work_area;
                    }),
                session.relations.end());
            session.aliases.erase(cursor->work_area);
            session.table_locks.erase(cursor->work_area);
            session.record_locks.erase(cursor->work_area);
            unregister_open_cursor_alias(session, cursor->work_area, cursor->alias);
            session.cursors.erase(cursor->work_area);
            session.next_work_area = std::min(session.next_work_area, closed_work_area);
        }

        // #6243 review: returns false if `parent` was closed or replaced by
        // a relation expression partway through synchronization, so a
        // caller that needs to know (e.g. a mutation command that must not
        // report success while continuing through a freed target) can
        // react. Every pre-existing caller ignored the previous void
        // return, so they remain unaffected by this signature change.
        bool synchronize_relations_for_parent(
            CursorState &parent,
            const Frame &frame,
            int target_data_session = 0)
        {
            // RQ-CF-PRG-035: post-expression synchronization belongs to the
            // captured cursor's session, even if the callback selected another.
            if (relation_synchronization_active)
            {
                return true;
            }

            struct RelationSynchronizationGuard
            {
                bool &active;

                explicit RelationSynchronizationGuard(bool &active_value)
                    : active(active_value)
                {
                    active = true;
                }

                ~RelationSynchronizationGuard()
                {
                    active = false;
                }
            } guard(relation_synchronization_active);

            const int relation_data_session =
                target_data_session == 0 ? current_data_session : target_data_session;
            const auto session = data_sessions.find(relation_data_session);
            if (session == data_sessions.end())
            {
                return true;
            }
            const auto relations = session->second.relations;
            const CursorGenerationReference parent_reference = capture_cursor_generation_reference(&parent);
            for (const auto &relation : relations)
            {
                if (resolve_cursor_generation_reference(parent_reference) == nullptr)
                {
                    // An earlier relation's expression already closed or
                    // replaced this exact parent cursor -- stop touching it
                    // (including this iteration's own parent.work_area
                    // comparison) rather than continuing through freed
                    // state.
                    return false;
                }
                if (relation.parent_work_area != parent.work_area)
                {
                    continue;
                }

                const auto child_entry = session->second.cursors.find(relation.child_work_area);
                CursorState *child = child_entry == session->second.cursors.end()
                    ? nullptr
                    : &child_entry->second;
                if (child == nullptr)
                {
                    continue;
                }

                if (parent.bof || parent.eof || parent.recno == 0U)
                {
                    child->found = false;
                    (void)move_cursor_to(*child, static_cast<long long>(child->record_count + 1U));
                    continue;
                }

                const CursorGenerationReference child_reference = capture_cursor_generation_reference(child);
                const std::string search_key = value_as_string(
                    evaluate_expression(relation.expression, frame, &parent));
                if (resolve_cursor_generation_reference(parent_reference) == nullptr)
                {
                    return false;
                }
                child = resolve_cursor_generation_reference(child_reference);
                if (child == nullptr)
                {
                    // #6247: the relation's own key expression closed or
                    // replaced its own child cursor -- nothing left to seek
                    // into. Fail the whole synchronization call catchably
                    // instead of continuing through freed state.
                    return false;
                }
                if (child->active_order_expression.empty() && child->orders.empty())
                {
                    child->found = false;
                    (void)move_cursor_to(*child, static_cast<long long>(child->record_count + 1U));
                    continue;
                }

                (void)seek_in_cursor(*child, search_key, frame);
            }
            return true;
        }

        std::string relation_key_for_cursor(
            const DataSessionState::RelationState &relation,
            const CursorState &cursor,
            const Frame &frame)
        {
            if (cursor.bof || cursor.eof || cursor.recno == 0U)
            {
                return {};
            }

            return uppercase_copy(trim_copy(value_as_string(
                evaluate_expression(relation.expression, frame, &cursor))));
        }

        bool relation_matches_current_parent(
            const DataSessionState::RelationState &relation,
            const CursorState &parent,
            const CursorState &child,
            const Frame &frame)
        {
            if (parent.bof || parent.eof || parent.recno == 0U ||
                child.bof || child.eof || child.recno == 0U)
            {
                return false;
            }

            return relation_key_for_cursor(relation, parent, frame) ==
                   relation_key_for_cursor(relation, child, frame);
        }

        // #6247 review: returns false only when a relation-key expression
        // closed or replaced a participating cursor (this child, a walked
        // parent, or either side of a relation-key match evaluation) --
        // callers must treat that as a catchable failure, not as "nothing
        // needed adjusting" (the prior bool result was never checked by its
        // only caller, so repurposing it here changes no observable
        // behavior for the ordinary case). relation_matches_current_parent()
        // evaluates the exact arbitrary relation-key expression this whole
        // function exists to guard against, so every call to it below is
        // followed by a generation revalidation of both the parent and the
        // child before the result is used for anything else.
        bool synchronize_skip_parent_for_child(
            CursorState &child,
            const Frame &frame,
            long long delta,
            int target_data_session = 0)
        {
            // RQ-CF-PRG-035: resolve relation peers from the target generation's
            // session rather than the callback-selected session.
            if (delta == 0)
            {
                return true;
            }

            const int direction = delta > 0 ? 1 : -1;
            const int relation_data_session =
                target_data_session == 0 ? current_data_session : target_data_session;
            const auto session = data_sessions.find(relation_data_session);
            if (session == data_sessions.end())
            {
                return true;
            }
            const CursorGenerationReference child_reference = capture_cursor_generation_reference(&child);
            const auto child_alive = [&]() -> bool
            {
                return resolve_cursor_generation_reference(child_reference) != nullptr;
            };

            const auto relations = session->second.relations;
            for (const auto &relation : relations)
            {
                if (!child_alive())
                {
                    // An earlier relation's processing in this same loop
                    // already closed or replaced this child.
                    return false;
                }
                if (!relation.skip_one_to_many || relation.child_work_area != child.work_area)
                {
                    continue;
                }

                const auto parent_entry = session->second.cursors.find(relation.parent_work_area);
                CursorState *parent = parent_entry == session->second.cursors.end()
                    ? nullptr
                    : &parent_entry->second;
                if (parent == nullptr)
                {
                    continue;
                }
                const CursorGenerationReference parent_reference = capture_cursor_generation_reference(parent);

                const bool already_matches = relation_matches_current_parent(relation, *parent, child, frame);
                parent = resolve_cursor_generation_reference(parent_reference);
                if (parent == nullptr || !child_alive())
                {
                    return false;
                }
                if (already_matches)
                {
                    continue;
                }

                const std::size_t max_parent_steps = parent->record_count + 1U;
                for (std::size_t step = 0U; step < max_parent_steps; ++step)
                {
                    bool parent_lost = false;
                    const bool parent_moved = move_by_visible_records(*parent, frame, direction, &parent_lost);
                    if (parent_lost || !child_alive())
                    {
                        return false;
                    }
                    if (!parent_moved)
                    {
                        break;
                    }

                    if (!synchronize_relations_for_parent(*parent, frame, relation_data_session))
                    {
                        return false;
                    }
                    parent = resolve_cursor_generation_reference(parent_reference);
                    if (parent == nullptr || !child_alive())
                    {
                        return false;
                    }

                    const bool matches_now = relation_matches_current_parent(relation, *parent, child, frame);
                    parent = resolve_cursor_generation_reference(parent_reference);
                    if (parent == nullptr || !child_alive())
                    {
                        return false;
                    }
                    if (!matches_now)
                    {
                        continue;
                    }

                    if (direction < 0)
                    {
                        // Parent synchronization seeks the first matching child. For reverse
                        // child navigation, walk to the last visible child in that group.
                        while (true)
                        {
                            const CursorPositionSnapshot before_next = capture_cursor_snapshot(child);
                            bool child_lost = false;
                            const bool child_moved = move_by_visible_records(child, frame, 1, &child_lost);
                            if (child_lost || !child_alive())
                            {
                                return false;
                            }
                            if (resolve_cursor_generation_reference(parent_reference) == nullptr)
                            {
                                return false;
                            }
                            if (!child_moved)
                            {
                                restore_cursor_snapshot(child, before_next);
                                break;
                            }
                            const bool still_matches =
                                relation_matches_current_parent(relation, *parent, child, frame);
                            parent = resolve_cursor_generation_reference(parent_reference);
                            if (parent == nullptr || !child_alive())
                            {
                                return false;
                            }
                            if (!still_matches)
                            {
                                restore_cursor_snapshot(child, before_next);
                                break;
                            }
                        }
                    }
                    break;
                }
            }
            return true;
        }

        vfp::DbfTableParseResult parse_table_path(
            const std::string &table_path,
            std::size_t max_records)
        {
            if (!options.require_verified_file_byte_overrides || table_path.empty())
            {
                return vfp::parse_dbf_table_from_file(table_path, max_records);
            }

            const auto logical_table_path = copperfin::platform::path_from_utf8_string(table_path);
            std::filesystem::path snapshot_root;
            const auto verified_table_path = materialize_verified_file_snapshot(
                logical_table_path,
                snapshot_root,
                "Runtime.Prg.Database.Error.VerifiedBytesUnavailable",
                false,
                true);
            if (!verified_table_path.has_value())
            {
                return {.ok = false, .error = last_error_message};
            }

            const auto result = vfp::parse_dbf_table_from_file(
                copperfin::platform::path_to_utf8_string(*verified_table_path),
                max_records);
            if (!snapshot_root.empty())
            {
                std::error_code snapshot_error;
                std::filesystem::remove_all(snapshot_root, snapshot_error);
            }
            return result;
        }

        vfp::DbfParseResult parse_table_header_path(const std::string &table_path)
        {
            // Header-only twin of parse_table_path(): avoids reading every record's
            // bytes for callers (e.g. LUPDATE()) that only need the 32-byte header,
            // while still going through the same verified-snapshot materialization
            // for require_verified_file_byte_overrides sessions.
            if (!options.require_verified_file_byte_overrides || table_path.empty())
            {
                return vfp::parse_dbf_header_from_file(table_path);
            }

            const auto logical_table_path = copperfin::platform::path_from_utf8_string(table_path);
            std::filesystem::path snapshot_root;
            const auto verified_table_path = materialize_verified_file_snapshot(
                logical_table_path,
                snapshot_root,
                "Runtime.Prg.Database.Error.VerifiedBytesUnavailable",
                false,
                true);
            if (!verified_table_path.has_value())
            {
                return {.ok = false, .error = last_error_message};
            }

            const auto result = vfp::parse_dbf_header_from_file(
                copperfin::platform::path_to_utf8_string(*verified_table_path));
            if (!snapshot_root.empty())
            {
                std::error_code snapshot_error;
                std::filesystem::remove_all(snapshot_root, snapshot_error);
            }
            return result;
        }

        vfp::DbfParseResult parse_cursor_table_header(const CursorState &cursor)
        {
            if (cursor.source_path.empty())
            {
                return vfp::parse_dbf_header_from_file(cursor.source_path);
            }
            return parse_table_header_path(cursor.source_path);
        }

        vfp::DbfTableParseResult parse_cursor_table(
            const CursorState &cursor,
            std::size_t max_records) const
        {
            if (cursor.source_path.empty())
            {
                return vfp::parse_dbf_table_from_file(cursor.source_path, max_records);
            }

            // Const cursor readers still need the session-owned snapshot and diagnostic state.
            auto *mutable_impl = const_cast<Impl *>(this);
            auto result = mutable_impl->parse_table_path(cursor.source_path, max_records);
            if (!options.require_verified_file_byte_overrides || !result.ok)
            {
                return result;
            }

            for (const auto &[recno, committed_record] : cursor.verified_committed_records)
            {
                if (recno == 0U)
                {
                    continue;
                }
                if (recno <= result.table.records.size())
                {
                    result.table.records[recno - 1U] = committed_record;
                    continue;
                }
                if (recno == result.table.records.size() + 1U)
                {
                    result.table.records.push_back(committed_record);
                }
            }
            return result;
        }

        std::vector<CursorState::OrderState> load_cursor_orders(const std::string &table_path) const
        {
            std::vector<CursorState::OrderState> orders;
            std::filesystem::path snapshot_root;
            std::string inspection_path = table_path;
            vfp::AssetByteOverrides inspection_byte_overrides;
            if (options.require_verified_file_byte_overrides)
            {
                auto *mutable_impl = const_cast<Impl *>(this);
                const auto verified_table_path = mutable_impl->materialize_verified_table_snapshot(
                    copperfin::platform::path_from_utf8_string(table_path),
                    snapshot_root);
                if (!verified_table_path.has_value())
                {
                    return orders;
                }
                inspection_path = copperfin::platform::path_to_utf8_string(*verified_table_path);

                const auto logical_table_path = copperfin::platform::path_from_utf8_string(table_path);
                for (const std::string &extension : {std::string{".cdx"},
                                                     std::string{".idx"},
                                                     std::string{".ndx"},
                                                     std::string{".mdx"}})
                {
                    std::filesystem::path expected_path = logical_table_path;
                    expected_path.replace_extension(extension);
                    const auto verified = mutable_impl->find_verified_database_file_byte_override(expected_path);
                    if (verified == options.verified_file_byte_overrides.end() || verified->second.empty())
                    {
                        continue;
                    }

                    const auto snapshot_index_path = mutable_impl->verified_database_index_snapshot_path(
                        logical_table_path,
                        expected_path,
                        extension);
                    inspection_byte_overrides.emplace(
                        copperfin::platform::path_to_utf8_string(snapshot_root / snapshot_index_path.filename()),
                        verified->second);
                }
            }

            const auto inspection = vfp::inspect_asset(
                inspection_path,
                {},
                &inspection_byte_overrides);
            if (!inspection.ok)
            {
                if (!snapshot_root.empty())
                {
                    std::error_code snapshot_error;
                    std::filesystem::remove_all(snapshot_root, snapshot_error);
                }
                return orders;
            }

            const auto logical_index_path = [&](const std::string &path)
            {
                if (snapshot_root.empty())
                {
                    return normalize_path(path);
                }
                const auto logical_table_path = copperfin::platform::path_from_utf8_string(table_path);
                return normalize_path(copperfin::platform::path_to_utf8_string(
                    logical_table_path.parent_path() /
                    copperfin::platform::path_from_utf8_string(path).filename()));
            };

            for (const auto &index_asset : inspection.indexes)
            {
                if (!index_asset.probe.tags.empty())
                {
                    for (const auto &tag : index_asset.probe.tags)
                    {
                        if (tag.key_expression_hint.empty())
                        {
                            continue;
                        }
                        orders.push_back({.name = tag.name_hint.empty() ? collapse_identifier(tag.key_expression_hint) : tag.name_hint,
                                          .expression = tag.key_expression_hint,
                                          .for_expression = tag.for_expression_hint,
                                          .index_path = logical_index_path(index_asset.path),
                                          .normalization_hint = tag.normalization_hint,
                                          .collation_hint = tag.collation_hint,
                                          .key_domain_hint = index_asset.probe.key_domain_hint,
                                          .descending = tag.descending_hint});
                    }
                    continue;
                }

                if (!index_asset.probe.key_expression_hint.empty())
                {
                    const std::string fallback_name = copperfin::platform::path_to_utf8_string(
                        copperfin::platform::path_from_utf8_string(index_asset.path).stem());
                    // Classic single-order (non-tagged) .IDX/.NDX files have
                    // no per-tag descriptor to carry a descending_hint --
                    // IndexProbe itself has no such field yet. #5358's fix
                    // is scoped to the far more common compound (CDX)
                    // multi-tag case above, which is what the recorded VFP9
                    // evidence covers; persisted direction for single-order
                    // files is left as a known follow-up.
                    orders.push_back({.name = fallback_name.empty() ? collapse_identifier(index_asset.probe.key_expression_hint) : fallback_name,
                                      .expression = index_asset.probe.key_expression_hint,
                                      .for_expression = index_asset.probe.for_expression_hint,
                                      .index_path = logical_index_path(index_asset.path),
                                      .normalization_hint = index_asset.probe.normalization_hint,
                                      .collation_hint = index_asset.probe.collation_hint,
                                      .key_domain_hint = index_asset.probe.key_domain_hint,
                                      .descending = false});
                }
            }

            if (!snapshot_root.empty())
            {
                std::error_code snapshot_error;
                std::filesystem::remove_all(snapshot_root, snapshot_error);
            }

            return orders;
        }

        std::string format_order_metadata_detail(
            const std::string &order_name,
            const std::string &normalization_hint,
            const std::string &collation_hint,
            bool descending = false) const
        {
            std::string detail = order_name.empty() ? "0" : order_name;
            if (!normalization_hint.empty() || !collation_hint.empty() || descending)
            {
                detail += " [";
                bool needs_separator = false;
                if (!normalization_hint.empty())
                {
                    detail += "norm=" + normalization_hint;
                    needs_separator = true;
                }
                if (!collation_hint.empty())
                {
                    if (needs_separator)
                    {
                        detail += ", ";
                    }
                    detail += "coll=" + collation_hint;
                    needs_separator = true;
                }
                if (descending)
                {
                    if (needs_separator)
                    {
                        detail += ", ";
                    }
                    detail += "dir=descending";
                }
                detail += "]";
            }
            return detail;
        }

        std::optional<bool> parse_order_direction_override(const std::string &text) const
        {
            const std::string upper = uppercase_copy(trim_copy(text));
            if (upper == "DESCENDING")
            {
                return true;
            }
            if (upper == "ASCENDING")
            {
                return false;
            }
            return std::nullopt;
        }

        struct SeekFunctionOrderDesignator
        {
            std::string order_designator;
            std::optional<bool> descending_override;
        };

        SeekFunctionOrderDesignator parse_seek_function_order_designator(const std::string &raw_designator) const
        {
            SeekFunctionOrderDesignator parsed{
                .order_designator = trim_copy(raw_designator),
                .descending_override = std::nullopt};
            if (parsed.order_designator.empty())
            {
                return parsed;
            }

            const std::string upper = uppercase_copy(parsed.order_designator);
            constexpr const char *descending_suffix = " DESCENDING";
            constexpr const char *ascending_suffix = " ASCENDING";

            if (upper.size() > std::char_traits<char>::length(descending_suffix) &&
                upper.rfind(descending_suffix) == upper.size() - std::char_traits<char>::length(descending_suffix))
            {
                parsed.order_designator = trim_copy(parsed.order_designator.substr(
                    0U,
                    parsed.order_designator.size() - std::char_traits<char>::length(descending_suffix)));
                parsed.descending_override = true;
                return parsed;
            }

            if (upper.size() > std::char_traits<char>::length(ascending_suffix) &&
                upper.rfind(ascending_suffix) == upper.size() - std::char_traits<char>::length(ascending_suffix))
            {
                parsed.order_designator = trim_copy(parsed.order_designator.substr(
                    0U,
                    parsed.order_designator.size() - std::char_traits<char>::length(ascending_suffix)));
                parsed.descending_override = false;
            }

            return parsed;
        }

        int compare_order_keys(
            const std::string &left,
            const std::string &right,
            const std::string &key_domain_hint,
            bool descending) const
        {
            const int comparison = compare_index_keys(left, right, key_domain_hint);
            return descending ? -comparison : comparison;
        }

        bool order_normalization_hint_contains(const std::string &hints, const std::string &token) const
        {
            std::stringstream stream(hints);
            std::string part;
            while (std::getline(stream, part, ','))
            {
                if (lowercase_copy(trim_copy(part)) == token)
                {
                    return true;
                }
            }
            return false;
        }

        bool order_for_expression_matches_record(const std::string &for_expression, const vfp::DbfRecord &record) const
        {
            const std::string trimmed = trim_copy(for_expression);
            std::string canonical = uppercase_copy(trim_copy(trimmed));
            canonical.erase(
                std::remove_if(canonical.begin(), canonical.end(), [](unsigned char ch)
                               { return std::isspace(ch) != 0; }),
                canonical.end());
            if (canonical.empty())
            {
                return true;
            }
            if (canonical == "DELETED()=.F.")
            {
                return !record.deleted;
            }
            if (canonical == "DELETED()=.T.")
            {
                return record.deleted;
            }

            const auto split_top_level_comparison = [](const std::string &expression)
                -> std::optional<std::tuple<std::string, std::string, std::string>>
            {
                static constexpr std::array<const char *, 8U> operators = {
                    "==",
                    "<>",
                    "!=",
                    ">=",
                    "<=",
                    "=",
                    ">",
                    "<"};
                int depth = 0;
                char quote = '\0';
                for (std::size_t index = 0; index < expression.size(); ++index)
                {
                    const char ch = expression[index];
                    if (quote != '\0')
                    {
                        if (ch == quote)
                        {
                            quote = '\0';
                        }
                        continue;
                    }
                    if (ch == '\'' || ch == '"')
                    {
                        quote = ch;
                        continue;
                    }
                    if (ch == '(')
                    {
                        ++depth;
                        continue;
                    }
                    if (ch == ')' && depth > 0)
                    {
                        --depth;
                        continue;
                    }
                    if (depth != 0)
                    {
                        continue;
                    }

                    for (const char *operator_text : operators)
                    {
                        const std::size_t length = std::char_traits<char>::length(operator_text);
                        if (index + length > expression.size())
                        {
                            continue;
                        }
                        if (expression.compare(index, length, operator_text) == 0)
                        {
                            return std::make_tuple(
                                trim_copy(expression.substr(0U, index)),
                                std::string(operator_text),
                                trim_copy(expression.substr(index + length)));
                        }
                    }
                }
                return std::nullopt;
            };

            const auto parse_boolean_literal = [](const std::string &expression) -> std::optional<bool>
            {
                const std::string upper = uppercase_copy(trim_copy(expression));
                if (upper == ".T." || upper == ".TRUE.")
                {
                    return true;
                }
                if (upper == ".F." || upper == ".FALSE.")
                {
                    return false;
                }
                return std::nullopt;
            };

            const auto evaluate_filter_operand = [&](const std::string &expression)
            {
                struct EvaluatedOperand
                {
                    std::string text;
                    std::optional<double> numeric;
                    std::optional<bool> boolean;
                };

                EvaluatedOperand operand{};
                const std::string upper = uppercase_copy(trim_copy(expression));
                if (upper == "DELETED()")
                {
                    operand.boolean = record.deleted;
                    operand.text = record.deleted ? ".T." : ".F.";
                    return operand;
                }

                operand.text = evaluate_index_expression(expression, record);
                operand.numeric = try_parse_numeric_index_value(operand.text);
                operand.boolean = parse_boolean_literal(expression);
                if (!operand.boolean.has_value())
                {
                    operand.boolean = parse_boolean_literal(operand.text);
                }
                return operand;
            };

            const auto comparison = split_top_level_comparison(trimmed);
            if (!comparison.has_value())
            {
                return true;
            }

            const auto &[left_expression, operator_text, right_expression] = *comparison;
            if (left_expression.empty() || right_expression.empty())
            {
                return true;
            }

            const auto left = evaluate_filter_operand(left_expression);
            const auto right = evaluate_filter_operand(right_expression);

            int relation = 0;
            if (left.boolean.has_value() && right.boolean.has_value())
            {
                relation = left.boolean == right.boolean ? 0 : (*left.boolean ? 1 : -1);
            }
            else if (left.numeric.has_value() && right.numeric.has_value())
            {
                if (*left.numeric < *right.numeric)
                {
                    relation = -1;
                }
                else if (*left.numeric > *right.numeric)
                {
                    relation = 1;
                }
            }
            else
            {
                relation = compare_index_keys(left.text, right.text, "");
            }

            if (operator_text == "=" || operator_text == "==")
            {
                return relation == 0;
            }
            if (operator_text == "<>" || operator_text == "!=")
            {
                return relation != 0;
            }
            if (operator_text == ">")
            {
                return relation > 0;
            }
            if (operator_text == ">=")
            {
                return relation >= 0;
            }
            if (operator_text == "<")
            {
                return relation < 0;
            }
            if (operator_text == "<=")
            {
                return relation <= 0;
            }
            return true;
        }

        std::string normalize_seek_key_for_order(std::string value, const std::string &normalization_hint) const
        {
            if (order_normalization_hint_contains(normalization_hint, "alltrim"))
            {
                value = trim_copy(std::move(value));
            }
            else
            {
                if (order_normalization_hint_contains(normalization_hint, "ltrim"))
                {
                    value.erase(
                        value.begin(),
                        std::find_if(value.begin(), value.end(), [](unsigned char ch)
                                     { return std::isspace(ch) == 0; }));
                }
                if (order_normalization_hint_contains(normalization_hint, "rtrim"))
                {
                    value.erase(
                        std::find_if(value.rbegin(), value.rend(), [](unsigned char ch)
                                     { return std::isspace(ch) == 0; })
                            .base(),
                        value.end());
                }
            }

            if (order_normalization_hint_contains(normalization_hint, "upper"))
            {
                value = uppercase_copy(std::move(value));
            }
            else if (order_normalization_hint_contains(normalization_hint, "lower"))
            {
                value = lowercase_copy(std::move(value));
            }

            return value;
        }

        std::string normalize_seek_key_for_collation(
            std::string value,
            const std::string &collation_hint,
            const std::string &key_domain_hint) const
        {
            if (key_domain_hint == "numeric_or_date")
            {
                return value;
            }

            const std::string normalized_collation_hint = lowercase_copy(trim_copy(collation_hint));
            if (normalized_collation_hint == "case-folded")
            {
                return uppercase_copy(std::move(value));
            }

            const auto found_collate = current_set_state().find("collate");
            const std::string session_collate = uppercase_copy(trim_copy(
                found_collate == current_set_state().end() ? std::string{"MACHINE"} : found_collate->second));
            if (!session_collate.empty() && session_collate != "MACHINE")
            {
                return uppercase_copy(std::move(value));
            }

            return value;
        }

        std::string derive_order_normalization_hint(const std::string &expression) const
        {
            const std::string upper = uppercase_copy(trim_copy(expression));
            std::vector<std::string> hints;
            const auto append_hint = [&](const std::string &hint)
            {
                if (std::find(hints.begin(), hints.end(), hint) == hints.end())
                {
                    hints.push_back(hint);
                }
            };

            if (upper.find("UPPER(") != std::string::npos)
            {
                append_hint("upper");
            }
            if (upper.find("LOWER(") != std::string::npos)
            {
                append_hint("lower");
            }
            if (upper.find("ALLTRIM(") != std::string::npos)
            {
                append_hint("alltrim");
            }
            if (upper.find("LTRIM(") != std::string::npos)
            {
                append_hint("ltrim");
            }
            if (upper.find("RTRIM(") != std::string::npos)
            {
                append_hint("rtrim");
            }

            std::string joined;
            for (std::size_t index = 0; index < hints.size(); ++index)
            {
                if (index != 0U)
                {
                    joined += ",";
                }
                joined += hints[index];
            }
            return joined;
        }

        std::string derive_order_collation_hint(
            const std::string &expression,
            const std::string &normalization_hint) const
        {
            const std::string upper = uppercase_copy(trim_copy(expression));
            if (upper.find("UPPER(") != std::string::npos || upper.find("LOWER(") != std::string::npos)
            {
                return "case-folded";
            }
            if (upper.find("CHRTRAN(") != std::string::npos ||
                upper.find("STRTRAN(") != std::string::npos ||
                !normalization_hint.empty())
            {
                return "expression-normalized";
            }
            return {};
        }

        struct TemporaryOrderExpressionState
        {
            std::string expression;
            std::string for_expression;
        };

        TemporaryOrderExpressionState parse_temporary_order_expression_state(const std::string &raw_expression) const
        {
            TemporaryOrderExpressionState parsed{
                .expression = trim_copy(raw_expression),
                .for_expression = {}};
            if (parsed.expression.empty())
            {
                return parsed;
            }

            const std::size_t for_position = find_keyword_top_level(parsed.expression, "FOR");
            if (for_position == std::string::npos)
            {
                return parsed;
            }

            const std::string order_expression = trim_copy(parsed.expression.substr(0U, for_position));
            const std::string for_expression = trim_copy(parsed.expression.substr(for_position + 3U));
            if (order_expression.empty() || for_expression.empty())
            {
                return parsed;
            }

            parsed.expression = order_expression;
            parsed.for_expression = for_expression;
            return parsed;
        }

        std::string derive_order_key_domain_hint(const CursorState &cursor, const std::string &expression) const
        {
            const std::string normalized_expression = collapse_identifier(unquote_identifier(trim_copy(expression)));
            if (normalized_expression.empty())
            {
                return {};
            }

            std::vector<vfp::DbfFieldDescriptor> descriptors;
            if (cursor.remote)
            {
                descriptors = cursor.remote_fields;
                if (descriptors.empty() && !cursor.remote_records.empty())
                {
                    descriptors.reserve(cursor.remote_records.front().values.size());
                    for (const auto &value : cursor.remote_records.front().values)
                    {
                        descriptors.push_back(vfp::DbfFieldDescriptor{
                            .name = value.field_name,
                            .type = value.field_type,
                            .length = 0U,
                            .decimal_count = 0U});
                    }
                }
            }
            else if (!cursor.source_path.empty())
            {
                const auto table_result = parse_cursor_table(cursor, cursor.record_count);
                if (table_result.ok)
                {
                    descriptors = table_result.table.fields;
                }
            }

            for (const auto &descriptor : descriptors)
            {
                if (collapse_identifier(descriptor.name) != normalized_expression)
                {
                    continue;
                }

                switch (std::toupper(static_cast<unsigned char>(descriptor.type)))
                {
                case 'N':
                case 'F':
                case 'B':
                case 'I':
                case 'Y':
                case 'D':
                case 'T':
                    return "numeric_or_date";
                default:
                    return {};
                }
            }

            return {};
        }

        // Keep DataSessionState::open_cursor_aliases (normalized alias -> work_area) in
        // sync with session.cursors at every insertion/removal site. This lets
        // can_open_table_cursor()'s alias-uniqueness check be an O(log n) lookup
        // instead of an O(n) scan of every currently open cursor -- opening N cursors
        // one at a time (a common xBase pattern with no upper bound other than the
        // 32767 work-area ceiling) was previously O(n^2) overall.
        static void register_open_cursor_alias(DataSessionState &session, int work_area, const std::string &alias)
        {
            const std::string normalized_alias = normalize_identifier(alias);
            if (!normalized_alias.empty())
            {
                session.open_cursor_aliases[normalized_alias] = work_area;
            }
        }

        static void unregister_open_cursor_alias(DataSessionState &session, int work_area, const std::string &alias)
        {
            const std::string normalized_alias = normalize_identifier(alias);
            if (normalized_alias.empty())
            {
                return;
            }
            const auto existing = session.open_cursor_aliases.find(normalized_alias);
            if (existing != session.open_cursor_aliases.end() && existing->second == work_area)
            {
                session.open_cursor_aliases.erase(existing);
            }
        }

        std::uint64_t ensure_cursor_binding_identity(CursorState &cursor)
        {
            if (cursor.binding_identity == 0U)
            {
                if (next_cursor_binding_identity == 0U)
                {
                    throw std::overflow_error("cursor binding identity space exhausted");
                }
                cursor.binding_identity = next_cursor_binding_identity++;
            }
            return cursor.binding_identity;
        }

        CursorExpressionReference capture_cursor_expression_reference(const CursorState *cursor)
        {
            if (cursor == nullptr)
            {
                return {};
            }

            // RQ-CF-PRG-034: the normal expression path evaluates against a
            // cursor in the current data session. Locate that binding directly
            // by work area so cursor-lifetime validation does not add a linear
            // scan to every field expression.
            const auto capture_from_session = [this, cursor](int data_session, DataSessionState &session)
                -> std::optional<CursorExpressionReference>
            {
                const auto candidate = session.cursors.find(cursor->work_area);
                if (candidate == session.cursors.end() || &candidate->second != cursor)
                {
                    return std::nullopt;
                }
                const auto effective_alias = session.aliases.find(candidate->first);
                return CursorExpressionReference{
                    .data_session = data_session,
                    .work_area = candidate->first,
                    .binding_identity = ensure_cursor_binding_identity(candidate->second),
                    .alias = normalize_identifier(
                        effective_alias == session.aliases.end()
                            ? candidate->second.alias
                            : effective_alias->second),
                    .bind_explicit_designators = false,
                    .detached_cursor = nullptr};
            };

            if (auto captured = capture_from_session(current_data_session, current_session_state());
                captured.has_value())
            {
                return *captured;
            }
            for (auto &[data_session, session] : data_sessions)
            {
                if (data_session == current_data_session)
                {
                    continue;
                }
                if (auto captured = capture_from_session(data_session, session); captured.has_value())
                {
                    return *captured;
                }
            }
            return CursorExpressionReference{
                .data_session = 0,
                .work_area = cursor->work_area,
                .binding_identity = cursor->binding_identity,
                .alias = normalize_identifier(cursor->alias),
                .bind_explicit_designators = false,
                .detached_cursor = cursor};
        }

        bool cursor_expression_reference_matches_designator(
            const CursorExpressionReference &reference,
            const std::string &designator) const
        {
            const std::string trimmed = trim_copy(designator);
            if (trimmed.empty())
            {
                return true;
            }
            if (!reference.bind_explicit_designators)
            {
                return false;
            }
            const std::string unquoted =
                trimmed.size() >= 2U && trimmed.front() == '\'' && trimmed.back() == '\''
                    ? unquote_string(trimmed)
                    : trimmed;
            const bool numeric = !unquoted.empty() &&
                std::all_of(
                    unquoted.begin(),
                    unquoted.end(),
                    [](unsigned char ch)
                    {
                        return std::isdigit(ch) != 0;
                    });
            if (numeric)
            {
                const auto area = copperfin::platform::try_parse_invariant_integer<int>(unquoted);
                return area.has_value() && *area == reference.work_area;
            }
            return !reference.alias.empty() && normalize_identifier(unquoted) == reference.alias;
        }

        const CursorState *resolve_cursor_expression_reference(const CursorExpressionReference &reference) const
        {
            if (reference.detached_cursor != nullptr)
            {
                return reference.detached_cursor;
            }
            if (reference.binding_identity == 0U)
            {
                return nullptr;
            }
            const auto session = data_sessions.find(reference.data_session);
            if (session == data_sessions.end())
            {
                return nullptr;
            }
            const auto cursor = session->second.cursors.find(reference.work_area);
            return cursor != session->second.cursors.end() &&
                       cursor->second.binding_identity == reference.binding_identity
                ? &cursor->second
                : nullptr;
        }

        CursorGenerationReference capture_cursor_generation_reference(const CursorState *cursor)
        {
            // RQ-CF-PRG-035: use the same session/work-area generation identity
            // as nested CURVAL/OLDVAL evaluation without retaining its pointer.
            const CursorExpressionReference reference = capture_cursor_expression_reference(cursor);
            return CursorGenerationReference{
                .data_session = reference.data_session,
                .work_area = reference.work_area,
                .binding_identity = reference.binding_identity};
        }

        CursorState *resolve_cursor_generation_reference(const CursorGenerationReference &reference)
        {
            // RQ-CF-PRG-035: an ABA replacement in the same work area is not
            // the command target captured before expression evaluation.
            return const_cast<CursorState *>(resolve_cursor_expression_reference(
                CursorExpressionReference{
                    .data_session = reference.data_session,
                    .work_area = reference.work_area,
                    .binding_identity = reference.binding_identity,
                    .alias = {},
                    .bind_explicit_designators = false,
                    .detached_cursor = nullptr}));
        }

        bool can_open_table_cursor(
            const std::string &resolved_path,
            const std::string &alias,
            bool remote,
            bool allow_again,
            int target_area)
        {
            DataSessionState &session = current_session_state();
            const std::string normalized_alias = normalize_identifier(alias);
            const std::string normalized_path = normalize_path(resolved_path);

            if (!normalized_alias.empty())
            {
                const auto existing = session.open_cursor_aliases.find(normalized_alias);
                if (existing != session.open_cursor_aliases.end() && existing->second != target_area)
                {
                    last_error_message = runtime_text("Runtime.Prg.Cursor.Error.AliasAlreadyOpen", {{"alias", alias}});
                    return false;
                }
            }

            if (!remote && !allow_again && !normalized_path.empty())
            {
                for (const auto &[work_area, cursor] : session.cursors)
                {
                    if (work_area == target_area)
                    {
                        continue;
                    }

                    if (normalize_path(cursor.source_path) == normalized_path)
                    {
                        last_error_message = runtime_text("Runtime.Prg.Cursor.Error.TableAlreadyOpenUseAgainRequired", {{"path", resolved_path}});
                        return false;
                    }
                }
            }

            return true;
        }

        std::optional<int> resolve_use_target_work_area(const std::string &in_expression, const Frame &frame)
        {
            const std::string trimmed_expression = trim_copy(in_expression);
            if (trimmed_expression.empty())
            {
                return current_selected_work_area();
            }

            const std::string area_text = evaluate_cursor_designator_expression(trimmed_expression, frame);
            if (area_text.empty())
            {
                return 0;
            }

            const bool numeric_selection = std::all_of(area_text.begin(), area_text.end(), [](unsigned char ch)
                                                       { return std::isdigit(ch) != 0; });
            if (numeric_selection)
            {
                const auto parsed_area = copperfin::platform::try_parse_invariant_integer<int>(area_text);
                if (!parsed_area.has_value())
                {
                    last_error_message = runtime_text(
                        "Runtime.Prg.Cursor.Error.UseTargetWorkAreaNotFound",
                        {{"target", area_text}});
                    return std::nullopt;
                }
                if (*parsed_area > kLastWorkArea)
                {
                    last_error_message = runtime_text(
                        "Runtime.Prg.Cursor.Error.UseTargetWorkAreaNotFound",
                        {{"target", area_text}});
                    return std::nullopt;
                }
                return *parsed_area;
            }

            CursorState *existing = find_cursor_by_alias(area_text);
            if (existing == nullptr)
            {
                last_error_message = runtime_text("Runtime.Prg.Cursor.Error.UseTargetWorkAreaNotFound", {{"target", area_text}});
                return std::nullopt;
            }

            return existing->work_area;
        }

        std::string resolve_sql_cursor_auto_target()
        {
            return find_cursor_by_area(current_selected_work_area()) == nullptr ? std::string{} : "0";
        }

        bool is_set_enabled(const std::string &option_name) const
        {
            const auto session_found = set_state_by_session.find(current_data_session);
            if (session_found == set_state_by_session.end())
            {
                return false;
            }

            const auto found = session_found->second.find(normalize_identifier(option_name));
            if (found == session_found->second.end())
            {
                return false;
            }

            const std::string normalized_value = normalize_identifier(found->second);
                     return normalized_value != "off" && normalized_value != "false" && normalized_value != "0" &&
                         normalized_value != ".f." && normalized_value != "no" && normalized_value != "n";
        }

        bool is_set_enabled_or_default(const std::string &option_name, bool default_value) const
        {
            const auto session_found = set_state_by_session.find(current_data_session);
            if (session_found == set_state_by_session.end())
            {
                return default_value;
            }

            const auto found = session_found->second.find(normalize_identifier(option_name));
            if (found == session_found->second.end())
            {
                return default_value;
            }

            const std::string normalized_value = normalize_identifier(found->second);
            return normalized_value != "off" && normalized_value != "false" && normalized_value != "0" &&
                   normalized_value != ".f." && normalized_value != "no" && normalized_value != "n";
        }

        std::map<std::string, std::string> &current_set_state()
        {
            auto [iterator, inserted] = set_state_by_session.try_emplace(current_data_session);
            if (inserted)
            {
                // RQ-CF-PRG-SET-CENTURY-WINDOW-001: one parsing window,
                // independent display; fresh private sessions do not inherit it.
                iterator->second["epoch"] = std::to_string(default_set_century_epoch());
                iterator->second["century"] = current_data_session == 1 ? "on" : "off";
            }
            return iterator->second;
        }

        const std::map<std::string, std::string> &current_set_state() const
        {
            const auto found = set_state_by_session.find(current_data_session);
            if (found != set_state_by_session.end())
            {
                return found->second;
            }

            static const std::map<std::string, std::string> empty_state;
            return empty_state;
        }

        std::pair<std::string, std::string> current_textmerge_delimiters() const
        {
            const auto &set_state = current_set_state();
            const auto left_found = set_state.find("textmerge_left_delimiter");
            const auto right_found = set_state.find("textmerge_right_delimiter");

            const std::string left_delimiter =
                left_found == set_state.end() || left_found->second.empty()
                    ? std::string{"<<"}
                    : left_found->second;
            const std::string right_delimiter =
                right_found == set_state.end() || right_found->second.empty()
                    ? std::string{">>"}
                    : right_found->second;
            return {left_delimiter, right_delimiter};
        }

        bool move_cursor_to(CursorState &cursor, long long target_recno)
        {
            if ((cursor.buffering_mode == 2 || cursor.buffering_mode == 3) &&
                cursor.recno != 0U &&
                !cursor.eof &&
                cursor.buffered_records.contains(cursor.recno) &&
                (target_recno <= 0 || static_cast<std::size_t>(target_recno) != cursor.recno))
            {
                if (!commit_buffered_record(cursor, cursor.recno))
                {
                    return false;
                }
            }

            // VFP table buffers expose pending appended rows through negative
            // RECNO() values. Copperfin keeps their internal DBF-oriented
            // positions positive so mutation, admission, and rollback paths
            // never treat a public negative identity as a physical record
            // index. Translate the public identity only at navigation.
            bool pending_append_target = false;
            if (target_recno < 0 && (cursor.buffering_mode == 4 || cursor.buffering_mode == 5) &&
                target_recno != std::numeric_limits<long long>::min())
            {
                const std::size_t requested_append = static_cast<std::size_t>(-target_recno);
                if (requested_append >= 1U &&
                    requested_append <= cursor.buffered_appended_records.size())
                {
                    auto appended_record = cursor.buffered_appended_records.begin();
                    std::advance(appended_record, static_cast<std::ptrdiff_t>(requested_append - 1U));
                    target_recno = static_cast<long long>(*appended_record);
                    pending_append_target = true;
                }
            }
            if (pending_append_target)
            {
                // A later append can remain pending beyond the physical
                // count after TABLEUPDATE() materialized an earlier append
                // and then failed.  Its public negative navigation must not
                // be converted to EOF merely because that count is stale.
                cursor.recno = static_cast<std::size_t>(target_recno);
                cursor.bof = false;
                cursor.eof = false;
                return true;
            }
            if (cursor.record_count == 0U)
            {
                cursor.recno = 1U;
                cursor.bof = true;
                cursor.eof = true;
                return true;
            }

            if (target_recno <= 0)
            {
                cursor.recno = 1U;
                cursor.bof = true;
                cursor.eof = false;
                return true;
            }

            const auto record_count = static_cast<long long>(cursor.record_count);
            if (target_recno > record_count)
            {
                cursor.recno = static_cast<std::size_t>(record_count + 1);
                cursor.bof = false;
                cursor.eof = true;
                return true;
            }

            cursor.recno = static_cast<std::size_t>(target_recno);
            cursor.bof = false;
            cursor.eof = false;
            return true;
        }

        bool activate_order(
            CursorState &cursor,
            const std::string &order_designator,
            std::optional<bool> descending_override = std::nullopt,
            bool allow_temporary_expression = true,
            bool force_temporary_expression = false)
        {
            const std::string trimmed = trim_copy(order_designator);
            if (!force_temporary_expression && (trimmed.empty() || trimmed == "0"))
            {
                cursor.active_order_name.clear();
                cursor.active_order_expression.clear();
                cursor.active_order_for_expression.clear();
                cursor.active_order_path.clear();
                cursor.active_order_normalization_hint.clear();
                cursor.active_order_collation_hint.clear();
                cursor.active_order_key_domain_hint.clear();
                cursor.active_order_descending = false;
                return true;
            }
            if (force_temporary_expression)
            {
                if (trimmed.empty())
                {
                    last_error_message = runtime_text("Runtime.Prg.Cursor.Error.RequestedOrderMissing");
                    return false;
                }
                const TemporaryOrderExpressionState parsed = parse_temporary_order_expression_state(trimmed);
                const std::string normalization_hint = derive_order_normalization_hint(parsed.expression);
                cursor.active_order_name = uppercase_copy(parsed.expression);
                cursor.active_order_expression = parsed.expression;
                cursor.active_order_for_expression = parsed.for_expression;
                cursor.active_order_path.clear();
                cursor.active_order_normalization_hint = normalization_hint;
                cursor.active_order_collation_hint = derive_order_collation_hint(parsed.expression, normalization_hint);
                cursor.active_order_key_domain_hint = derive_order_key_domain_hint(cursor, parsed.expression);
                cursor.active_order_descending = descending_override.value_or(false);
                return true;
            }

            std::string target_name = trimmed;
            if (starts_with_insensitive(target_name, "TAG "))
            {
                target_name = trim_copy(target_name.substr(4U));
            }
            target_name = unquote_identifier(target_name);

            const bool numeric_selection = !target_name.empty() &&
                                           std::all_of(target_name.begin(), target_name.end(), [](unsigned char ch)
                                                       { return std::isdigit(ch) != 0; });
            if (numeric_selection)
            {
                const auto parsed_index = copperfin::platform::try_parse_invariant_integer<int>(target_name);
                if (!parsed_index.has_value() || *parsed_index <= 0)
                {
                    last_error_message = runtime_text("Runtime.Prg.Cursor.Error.RequestedOrderMissing");
                    return false;
                }
                const std::size_t index = static_cast<std::size_t>(*parsed_index - 1);
                if (index >= cursor.orders.size())
                {
                    last_error_message = runtime_text("Runtime.Prg.Cursor.Error.RequestedOrderMissing");
                    return false;
                }

                cursor.active_order_name = cursor.orders[index].name;
                cursor.active_order_expression = cursor.orders[index].expression;
                cursor.active_order_for_expression = cursor.orders[index].for_expression;
                cursor.active_order_path = cursor.orders[index].index_path;
                cursor.active_order_normalization_hint = cursor.orders[index].normalization_hint;
                cursor.active_order_collation_hint = cursor.orders[index].collation_hint;
                cursor.active_order_key_domain_hint = cursor.orders[index].key_domain_hint.empty()
                    ? derive_order_key_domain_hint(cursor, cursor.orders[index].expression)
                    : cursor.orders[index].key_domain_hint;
                cursor.active_order_descending = descending_override.value_or(cursor.orders[index].descending);
                return true;
            }

            const std::string normalized_target = collapse_identifier(target_name);
            const auto found = std::find_if(cursor.orders.begin(), cursor.orders.end(), [&](const CursorState::OrderState &order)
                                            { return collapse_identifier(order.name) == normalized_target; });
            if (found == cursor.orders.end())
            {
                if (allow_temporary_expression)
                {
                    const TemporaryOrderExpressionState parsed = parse_temporary_order_expression_state(target_name);
                    const std::string normalization_hint = derive_order_normalization_hint(parsed.expression);
                    cursor.active_order_name = uppercase_copy(parsed.expression);
                    cursor.active_order_expression = parsed.expression;
                    cursor.active_order_for_expression = parsed.for_expression;
                    cursor.active_order_path.clear();
                    cursor.active_order_normalization_hint = normalization_hint;
                    cursor.active_order_collation_hint = derive_order_collation_hint(parsed.expression, normalization_hint);
                    cursor.active_order_key_domain_hint = derive_order_key_domain_hint(cursor, parsed.expression);
                    cursor.active_order_descending = descending_override.value_or(false);
                    return true;
                }
                last_error_message = runtime_text("Runtime.Prg.Cursor.Error.RequestedOrderMissing");
                return false;
            }

            cursor.active_order_name = found->name;
            cursor.active_order_expression = found->expression;
            cursor.active_order_for_expression = found->for_expression;
            cursor.active_order_path = found->index_path;
            cursor.active_order_normalization_hint = found->normalization_hint;
            cursor.active_order_collation_hint = found->collation_hint;
            cursor.active_order_key_domain_hint = found->key_domain_hint.empty()
                ? derive_order_key_domain_hint(cursor, found->expression)
                : found->key_domain_hint;
            cursor.active_order_descending = descending_override.value_or(found->descending);
            return true;
        }

        bool seek_in_cursor(
            CursorState &cursor,
            const std::string &search_key,
            const Frame &frame,
            const CursorPositionSnapshot *filter_evaluation_context = nullptr,
            bool *cursor_lost = nullptr)
        {
            if (cursor_lost != nullptr)
            {
                *cursor_lost = false;
            }
            cursor.found = false;
            if (!cursor.remote && cursor.source_path.empty())
            {
                last_error_message = runtime_text("Runtime.Prg.Cursor.Error.SeekRequiresLocalTableBackedCursor");
                return false;
            }

            if (cursor.active_order_expression.empty())
            {
                if (!cursor.orders.empty())
                {
                    cursor.active_order_name = cursor.orders.front().name;
                    cursor.active_order_expression = cursor.orders.front().expression;
                    cursor.active_order_for_expression = cursor.orders.front().for_expression;
                    cursor.active_order_path = cursor.orders.front().index_path;
                    cursor.active_order_normalization_hint = cursor.orders.front().normalization_hint;
                    cursor.active_order_collation_hint = cursor.orders.front().collation_hint;
                    cursor.active_order_key_domain_hint = cursor.orders.front().key_domain_hint;
                    cursor.active_order_descending = cursor.orders.front().descending;
                }
                else
                {
                    last_error_message = runtime_text("Runtime.Prg.Cursor.Error.SeekRequiresActiveOrder");
                    return false;
                }
            }

            const std::string normalized_target = normalize_seek_key_for_collation(
                normalize_seek_key_for_order(search_key, cursor.active_order_normalization_hint),
                cursor.active_order_collation_hint,
                cursor.active_order_key_domain_hint);
            std::vector<IndexedCandidate> candidates;
            std::vector<vfp::DbfRecord> local_records;
            if (cursor.remote)
            {
                candidates.reserve(cursor.remote_records.size());
                for (const auto &record : cursor.remote_records)
                {
                    if (!order_for_expression_matches_record(cursor.active_order_for_expression, record))
                    {
                        continue;
                    }
                    candidates.push_back({.key = normalize_seek_key_for_collation(
                                               normalize_seek_key_for_order(
                                                   evaluate_index_expression(cursor.active_order_expression, record),
                                                   cursor.active_order_normalization_hint),
                                               cursor.active_order_collation_hint,
                                               cursor.active_order_key_domain_hint),
                                          .recno = record.record_index + 1U});
                }
            }
            else
            {
                auto table_result = parse_cursor_table(cursor, cursor.record_count);
                if (!table_result.ok)
                {
                    last_error_message = table_result.error;
                    return false;
                }

                local_records = std::move(table_result.table.records);
                candidates.reserve(local_records.size());
                for (const auto &record : local_records)
                {
                    if (!order_for_expression_matches_record(cursor.active_order_for_expression, record))
                    {
                        continue;
                    }
                    candidates.push_back({.key = normalize_seek_key_for_collation(
                                               normalize_seek_key_for_order(
                                                   evaluate_index_expression(cursor.active_order_expression, record),
                                                   cursor.active_order_normalization_hint),
                                               cursor.active_order_collation_hint,
                                               cursor.active_order_key_domain_hint),
                                          .recno = record.record_index + 1U});
                }
            }

            std::sort(candidates.begin(), candidates.end(), [&](const IndexedCandidate &left, const IndexedCandidate &right)
                      {
            const int comparison = compare_order_keys(
                left.key,
                right.key,
                cursor.active_order_key_domain_hint,
                cursor.active_order_descending);
            if (comparison != 0) {
                return comparison < 0;
            }
            return left.recno < right.recno; });

            const auto lower = std::lower_bound(
                candidates.begin(),
                candidates.end(),
                normalized_target,
                [&](const IndexedCandidate &candidate, const std::string &value)
                {
                    return compare_order_keys(
                               candidate.key,
                               value,
                               cursor.active_order_key_domain_hint,
                               cursor.active_order_descending) < 0;
                });

            const bool exact_match_required = is_set_enabled("exact");
            const auto is_match = [&](const std::string &candidate)
            {
                if (compare_index_keys(
                        candidate,
                        normalized_target,
                        cursor.active_order_key_domain_hint) == 0)
                {
                    return true;
                }
                if (exact_match_required ||
                    cursor.active_order_key_domain_hint == "numeric_or_date")
                {
                    return false;
                }
                return candidate.rfind(normalized_target, 0U) == 0U;
            };

            // #6321/RQ-CF-PRG-035 disclosed gap: cursor's own SET FILTER can
            // close or replace `cursor` itself. Every touch of `cursor` below
            // this point checks this flag first rather than continuing
            // through what filter_expression_matches_record() has already
            // confirmed may be a dangling reference.
            bool candidate_scan_cursor_lost = false;
            const auto candidate_is_visible = [&](const IndexedCandidate &candidate)
            {
                const auto &records = cursor.remote ? cursor.remote_records : local_records;
                if (candidate.recno == 0U || candidate.recno > records.size())
                {
                    return false;
                }
                if (is_set_enabled("deleted") && records[candidate.recno - 1U].deleted)
                {
                    return false;
                }
                bool cursor_lost = false;
                const bool matches = filter_expression_matches_record(
                    cursor,
                    frame,
                    records[candidate.recno - 1U],
                    candidate.recno,
                    cursor_lost,
                    filter_evaluation_context);
                if (cursor_lost)
                {
                    candidate_scan_cursor_lost = true;
                    return false;
                }
                return matches;
            };

            auto next = lower;
            while (!candidate_scan_cursor_lost && next != candidates.end() && is_match(next->key))
            {
                if (candidate_is_visible(*next))
                {
                    move_cursor_to(cursor, static_cast<long long>(next->recno));
                    cursor.found = true;
                    return true;
                }
                ++next;
            }

            if (!candidate_scan_cursor_lost && is_set_enabled("near"))
            {
                while (next != candidates.end())
                {
                    if (candidate_is_visible(*next))
                    {
                        move_cursor_to(cursor, static_cast<long long>(next->recno));
                        cursor.found = false;
                        return false;
                    }
                    if (candidate_scan_cursor_lost)
                    {
                        break;
                    }
                    ++next;
                }
            }

            if (candidate_scan_cursor_lost)
            {
                if (cursor_lost != nullptr)
                {
                    *cursor_lost = true;
                }
                return false;
            }

            move_cursor_to(cursor, static_cast<long long>(cursor.record_count + 1U));
            return false;
        }

        CursorPositionSnapshot capture_cursor_snapshot(const CursorState &cursor) const
        {
            return {
                .recno = cursor.recno,
                .found = cursor.found,
                .bof = cursor.bof,
                .eof = cursor.eof,
                .active_order_name = cursor.active_order_name,
                .active_order_expression = cursor.active_order_expression,
                .active_order_for_expression = cursor.active_order_for_expression,
                .active_order_path = cursor.active_order_path,
                .active_order_normalization_hint = cursor.active_order_normalization_hint,
                .active_order_collation_hint = cursor.active_order_collation_hint,
                .active_order_key_domain_hint = cursor.active_order_key_domain_hint,
                .active_order_descending = cursor.active_order_descending};
        }
