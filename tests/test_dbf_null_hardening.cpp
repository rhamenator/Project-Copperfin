// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/runtime/prg_engine.h"
#include "copperfin/localization/localization.h"
#include "copperfin/vfp/asset_inspector.h"
#include "copperfin/vfp/dbf_table.h"
#include "../src/vfp/dbf_table_raw_mutation.h"
#include "../src/security/secure_clear.h"
#include "../src/security/secure_file_wipe.h"
#include "prg_engine_test_support.h"
#include "test_environment_support.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#if !defined(_WIN32)
#include <sys/resource.h>
#include <unistd.h>
#endif

namespace {

using namespace copperfin::test_support;

namespace fs = std::filesystem;

// Governing requirement: RQ-CF-PRG-DBF-NULL-HARDENING-001.
//
// Assigning .NULL. to a nullable field sets its _NullFlags bit (the flag stays authoritative) and
// must not leave the previous value behind: the record slot is blanked, a memo field's pointer is
// cleared and its superseded FPT block is zero-filled (unless another pointer still references the
// block), and the whole-table / memo working buffers that held the old value are wiped.

std::string slurp(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}

bool contains(const std::string &haystack, const std::string &needle) {
    return haystack.find(needle) != std::string::npos;
}

std::size_t occurrences(const std::string &haystack, const std::string &needle) {
    std::size_t count = 0U;
    for (std::size_t at = haystack.find(needle); at != std::string::npos; at = haystack.find(needle, at + 1U)) {
        ++count;
    }
    return count;
}

fs::path fresh_dir(const std::string &name) {
    std::error_code ignored;
    const fs::path dir = fs::temp_directory_path() / ("copperfin_dbf_null_hardening_" + name);
    fs::remove_all(dir, ignored);
    fs::create_directories(dir / "script");
    return dir;
}

bool run_script(const fs::path &dir, const std::string &body, std::string &message) {
    write_text(dir / "script" / "run.prg", body + "RETURN\n");
    auto session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options((dir / "script" / "run.prg").string(), dir.string(), false));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    message = state.message;
    return state.completed;
}

std::uint16_t le_u16(const std::string &bytes, std::size_t at) {
    return static_cast<std::uint16_t>(static_cast<unsigned char>(bytes[at]) |
                                      (static_cast<unsigned char>(bytes[at + 1U]) << 8U));
}

std::uint32_t le_u32(const std::string &bytes, std::size_t at) {
    return static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[at])) |
        (static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[at + 1U])) << 8U) |
        (static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[at + 2U])) << 16U) |
        (static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[at + 3U])) << 24U);
}

void write_binary(const fs::path &path, const std::string &bytes) {
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
}

void write_le_u16(std::string &bytes, std::size_t at, std::uint16_t value) {
    bytes[at] = static_cast<char>(value & 0xFFU);
    bytes[at + 1U] = static_cast<char>((value >> 8U) & 0xFFU);
}

void write_le_u32(std::string &bytes, std::size_t at, std::uint32_t value) {
    for (unsigned int byte = 0U; byte < 4U; ++byte) {
        bytes[at + byte] = static_cast<char>((value >> (byte * 8U)) & 0xFFU);
    }
}

std::string nullable_field_name(std::size_t index) {
    std::string name = "F";
    if (index < 10U) {
        name += '0';
    }
    name += std::to_string(index);
    return name;
}

bool create_nullable_bitmap_fixture(const fs::path &path, std::size_t nullable_count) {
    std::vector<copperfin::vfp::DbfFieldDescriptor> fields;
    std::vector<std::string> row;
    for (std::size_t index = 0U; index < nullable_count; ++index) {
        fields.push_back({.name = nullable_field_name(index), .type = 'C', .length = 1U, .nullable = true});
        row.emplace_back();
    }
    const auto created = copperfin::vfp::create_dbf_table_file(path.string(), fields, {row});
    return created.ok;
}

void test_writer_nullflags_capacity_boundary() {
    constexpr std::size_t maximum_bitmap_bytes = std::numeric_limits<std::uint8_t>::max();
    constexpr std::size_t maximum_nullable_fields = maximum_bitmap_bytes * 8U;
    const fs::path dir = fresh_dir("writer_nullflags_capacity");

    const auto make_fields = [](std::size_t count) {
        std::vector<copperfin::vfp::DbfFieldDescriptor> fields;
        fields.reserve(count);
        for (std::size_t index = 0U; index < count; ++index) {
            fields.push_back({
                .name = nullable_field_name(index),
                .type = 'N',
                .length = 1U,
                .nullable = true
            });
        }
        return fields;
    };
    const auto make_null_row = [](std::size_t count) {
        return std::vector<std::string>(count, "NULL");
    };

    const fs::path supported_path = dir / "supported.dbf";
    const auto supported_fields = make_fields(maximum_nullable_fields);
    const auto supported = copperfin::vfp::create_dbf_table_file(
        supported_path.string(), supported_fields, {make_null_row(maximum_nullable_fields)});
    expect(supported.ok,
        "writer capacity: 2,040 nullable fields should fit the 255-byte descriptor: " + supported.error);

    if (supported.ok) {
        const std::string bytes = slurp(supported_path);
        const auto parsed = copperfin::vfp::parse_dbf_table_from_file(supported_path.string());
        expect(parsed.ok, "writer capacity: the 2,040-field control should parse: " + parsed.error);

        std::size_t bitmap_offset = 0U;
        std::size_t bitmap_length = 0U;
        for (const auto &field : parsed.table.fields) {
            if (field.name == "_NullFlags") {
                bitmap_offset = field.offset;
                bitmap_length = field.length;
                break;
            }
        }
        expect(bitmap_length == maximum_bitmap_bytes,
            "writer capacity: 2,040 nullable fields should serialize a 255-byte bitmap");
        if (bitmap_length == maximum_bitmap_bytes) {
            const std::size_t bitmap_start = static_cast<std::size_t>(le_u16(bytes, 8U)) + bitmap_offset;
            expect(bitmap_start <= bytes.size() && bitmap_length <= bytes.size() - bitmap_start,
                "writer capacity: the full bitmap should lie within the serialized record");
            if (bitmap_start <= bytes.size() && bitmap_length <= bytes.size() - bitmap_start) {
                for (std::size_t index = 0U; index < bitmap_length; ++index) {
                    expect(static_cast<unsigned char>(bytes[bitmap_start + index]) == 0xFFU,
                        "writer capacity: each of the 2,040 NULL bits should be serialized");
                }
            }
        }

        bool first_null = false;
        bool last_null = false;
        if (parsed.ok && !parsed.table.records.empty()) {
            for (const auto &value : parsed.table.records.front().values) {
                if (value.field_name == nullable_field_name(0U)) {
                    first_null = value.is_null;
                }
                if (value.field_name == nullable_field_name(maximum_nullable_fields - 1U)) {
                    last_null = value.is_null;
                }
            }
        }
        expect(first_null, "writer capacity: the first parsed field should remain NULL");
        expect(last_null, "writer capacity: the last parsed field should remain NULL");
    }

    const fs::path unsupported_path = dir / "unsupported.dbf";
    auto unsupported_fields = make_fields(maximum_nullable_fields + 1U);
    unsupported_fields.push_back({.name = "NOTES", .type = 'M', .length = 4U});
    auto unsupported_row = make_null_row(maximum_nullable_fields + 1U);
    unsupported_row.emplace_back("memo payload");
    const auto unsupported = copperfin::vfp::create_dbf_table_file(
        unsupported_path.string(), unsupported_fields, {unsupported_row});
    expect(!unsupported.ok,
        "writer capacity: 2,041 nullable fields must fail rather than wrap the bitmap width");
    expect(contains(unsupported.error, "_NullFlags"),
        "writer capacity: the rejected-schema diagnostic should identify _NullFlags");
    expect(contains(unsupported.error, "255"),
        "writer capacity: the rejected-schema diagnostic should identify the 255-byte capacity");
    expect(!fs::exists(unsupported_path),
        "writer capacity: rejected creation must not publish a DBF file");
    expect(!fs::exists(dir / "unsupported.fpt"),
        "writer capacity: rejected creation must not publish an FPT sidecar");

    if (supported.ok) {
        const std::string original_bytes = slurp(supported_path);
        const auto rewrite = copperfin::vfp::add_dbf_table_field(
            supported_path.string(),
            {.name = nullable_field_name(maximum_nullable_fields),
             .type = 'N',
             .length = 1U,
             .nullable = true});
        expect(!rewrite.ok,
            "writer capacity: schema rewrite adding a 2,041st nullable field must fail");
        expect(contains(rewrite.error, "_NullFlags"),
            "writer capacity: schema-rewrite diagnostic should identify _NullFlags");
        expect(contains(rewrite.error, "255"),
            "writer capacity: schema-rewrite diagnostic should identify the 255-byte capacity");
        expect(slurp(supported_path) == original_bytes,
            "writer capacity: rejected schema rewrite must preserve the original DBF bytes");
        expect(!fs::exists(dir / "supported.fpt"),
            "writer capacity: rejected schema rewrite must not create an FPT sidecar");
    }

    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

std::string create_nullflags_layout_fixture(const fs::path &path) {
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
        {.name = "F00", .type = 'C', .length = 1U, .nullable = true},
        {.name = "KEEP", .type = 'C', .length = 1U, .nullable = false}
    };
    const auto created = copperfin::vfp::create_dbf_table_file(path.string(), fields, {{"", "K"}});
    expect(created.ok, "_NullFlags layout fixture creation should succeed: " + created.error);
    return created.ok ? slurp(path) : std::string{};
}

std::string make_duplicate_nullflags_fixture(const fs::path &path) {
    std::string bytes = create_nullflags_layout_fixture(path);
    if (bytes.empty()) {
        return {};
    }

    const std::uint16_t header_length = le_u16(bytes, 8U);
    const std::uint16_t record_length = le_u16(bytes, 10U);
    const std::size_t original_nullflags_descriptor = 32U + (2U * 32U);
    if (bytes.size() <= original_nullflags_descriptor + 32U || header_length <= original_nullflags_descriptor || record_length != 4U) {
        expect(false, "duplicate _NullFlags fixture should have expected descriptor and record layout");
        return {};
    }

    std::string duplicate = bytes.substr(original_nullflags_descriptor, 32U);
    write_le_u32(duplicate, 12U, static_cast<std::uint32_t>(record_length));
    bytes.insert(original_nullflags_descriptor, duplicate);
    write_le_u16(bytes, 8U, static_cast<std::uint16_t>(header_length + 32U));
    write_le_u16(bytes, 10U, static_cast<std::uint16_t>(record_length + 1U));
    // Keep the duplicate ranges disjoint: the first descriptor points to the
    // final pad byte, while the second retains the writer's original bitmap.
    bytes.insert(bytes.end() - 1, ' ');
    write_binary(path, bytes);
    return bytes;
}

std::string make_nullflags_offset_fixture(const fs::path &path, std::uint32_t offset) {
    std::string bytes = create_nullflags_layout_fixture(path);
    if (bytes.empty()) {
        return {};
    }
    const std::size_t nullflags_descriptor = 32U + (2U * 32U);
    write_le_u32(bytes, nullflags_descriptor + 12U, offset);
    write_binary(path, bytes);
    return bytes;
}

std::string make_overlapping_user_fields_fixture(
    const fs::path &path,
    std::uint32_t second_offset,
    std::uint8_t second_length) {
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
        {.name = "FIRST", .type = 'C', .length = 8U, .nullable = false},
        {.name = "SECOND", .type = 'C', .length = 8U, .nullable = false}
    };
    const auto created = copperfin::vfp::create_dbf_table_file(
        path.string(), fields, {{"AAAAAAAA", "BBBBBBBB"}});
    expect(created.ok, "ordinary overlapping-layout fixture creation should succeed: " + created.error);
    if (!created.ok) {
        return {};
    }
    std::string bytes = slurp(path);
    const std::size_t second_descriptor = 32U + 32U;
    if (bytes.size() < second_descriptor + 16U) {
        expect(false, "ordinary overlapping-layout fixture should contain both field descriptors");
        return {};
    }
    write_le_u32(bytes, second_descriptor + 12U, second_offset);
    bytes[second_descriptor + 16U] = static_cast<char>(second_length);
    write_binary(path, bytes);
    return bytes;
}

std::string make_invalid_user_field_bounds_fixture(
    const fs::path &path,
    std::uint32_t second_offset,
    std::uint8_t second_length,
    std::uint16_t record_length) {
    std::string bytes = make_overlapping_user_fields_fixture(path, 9U, 8U);
    if (bytes.empty()) {
        return {};
    }
    const std::size_t second_descriptor = 32U + 32U;
    write_le_u32(bytes, second_descriptor + 12U, second_offset);
    bytes[second_descriptor + 16U] = static_cast<char>(second_length);
    write_le_u16(bytes, 10U, record_length);
    write_binary(path, bytes);
    return bytes;
}

void test_ordinary_overlapping_field_layout_fails_closed() {
    struct OverlapCase {
        const char *name;
        std::uint32_t second_offset;
        std::uint8_t second_length;
        const char *byte_range;
    };
    const std::vector<OverlapCase> cases = {
        {"offset_5", 5U, 8U, "5..8"},
        {"contained_field", 3U, 3U, "3..5"},
        {"identical_offset", 1U, 8U, "1..8"}
    };
    const std::vector<std::pair<std::string, std::function<copperfin::vfp::DbfWriteResult(const std::string&)>>> mutations = {
        {"replace_targeted", [](const std::string &path) {
            return copperfin::vfp::replace_record_field_value(path, 0U, "SECOND", "ZZZZZZZZ", false, false);
        }},
        {"replace_full_rewrite", [](const std::string &path) {
            return copperfin::vfp::replace_record_field_value_full_rewrite(path, 0U, "SECOND", "ZZZZZZZZ", false, false);
        }},
        {"append_targeted", [](const std::string &path) {
            return copperfin::vfp::append_blank_record_to_file(path);
        }},
        {"append_full_rewrite", [](const std::string &path) {
            return copperfin::vfp::append_blank_record_to_file_full_rewrite(path);
        }},
        {"delete_marker", [](const std::string &path) {
            return copperfin::vfp::set_record_deleted_flag(path, 0U, true);
        }},
        {"truncate", [](const std::string &path) {
            return copperfin::vfp::truncate_dbf_table_file(path, 0U);
        }},
        {"pack", [](const std::string &path) {
            return copperfin::vfp::pack_dbf_table_file(path);
        }},
        {"zap", [](const std::string &path) {
            return copperfin::vfp::zap_dbf_table_file(path);
        }}
    };

    for (const OverlapCase &overlap_case : cases) {
        const fs::path root = fresh_dir(std::string("ordinary_field_overlap_") + overlap_case.name);
        const std::string fixture_bytes = make_overlapping_user_fields_fixture(
            root / "source.dbf", overlap_case.second_offset, overlap_case.second_length);
        expect(!fixture_bytes.empty(), std::string(overlap_case.name) + ": fixture bytes should be available");
        if (fixture_bytes.empty()) {
            continue;
        }

        const fs::path parse_path = root / "parse.dbf";
        write_binary(parse_path, fixture_bytes);
        const auto parsed = copperfin::vfp::parse_dbf_table_from_file(parse_path.string());
        const auto fields = copperfin::vfp::parse_dbf_fields_from_file(parse_path.string());
        expect(!parsed.ok, std::string(overlap_case.name) + ": full parser should reject overlapping fields");
        expect(!fields.ok, std::string(overlap_case.name) + ": fields-only parser should reject overlapping fields");
        expect(parsed.table.records.empty(), std::string(overlap_case.name) + ": full parser must not expose records");
        expect(fields.fields.empty(), std::string(overlap_case.name) + ": fields-only parser must not expose descriptors");
        for (const std::string *error : {&parsed.error, &fields.error}) {
            expect(contains(*error, "FIRST"), "overlap diagnostic should identify the first field");
            expect(contains(*error, "SECOND"), "overlap diagnostic should identify the second field");
            expect(contains(*error, overlap_case.byte_range), "overlap diagnostic should identify the exact byte range");
        }

        for (const auto &[suffix, mutation] : mutations) {
            const fs::path path = root / (std::string(overlap_case.name) + "_" + suffix + ".dbf");
            write_binary(path, fixture_bytes);
            const auto result = mutation(path.string());
            const std::string label = std::string(overlap_case.name) + " " + suffix;
            expect(!result.ok, label + " must reject overlapping fields before writing");
            expect(slurp(path) == fixture_bytes, label + " must preserve the DBF bytes on rejection");
            expect(contains(result.error, "FIRST") && contains(result.error, "SECOND") &&
                       contains(result.error, overlap_case.byte_range),
                   label + " diagnostic should name both fields and the overlap range");
        }

        std::error_code ignored;
        fs::remove_all(root, ignored);
    }
}

void test_ordinary_field_width_and_record_bounds_fail_closed() {
    struct InvalidLayoutCase {
        const char *name;
        std::uint32_t second_offset;
        std::uint8_t second_length;
        std::uint16_t record_length;
        const char *byte_range;
        const char *inspection_code;
    };
    const std::vector<InvalidLayoutCase> cases = {
        {"zero_width", 9U, 0U, 9U, "9..9", "dbf.field_length_invalid"},
        {"outside_record", 10U, 2U, 11U, "10..11", "dbf.field_layout_overflow"}
    };
    const std::vector<std::pair<std::string, std::function<copperfin::vfp::DbfWriteResult(const std::string&)>>> mutations = {
        {"replace_targeted", [](const std::string &path) {
            return copperfin::vfp::replace_record_field_value(path, 0U, "SECOND", "ZZ", false, false);
        }},
        {"replace_full_rewrite", [](const std::string &path) {
            return copperfin::vfp::replace_record_field_value_full_rewrite(path, 0U, "SECOND", "ZZ", false, false);
        }},
        {"append_targeted", [](const std::string &path) {
            return copperfin::vfp::append_blank_record_to_file(path);
        }},
        {"append_full_rewrite", [](const std::string &path) {
            return copperfin::vfp::append_blank_record_to_file_full_rewrite(path);
        }},
        {"delete_marker", [](const std::string &path) {
            return copperfin::vfp::set_record_deleted_flag(path, 0U, true);
        }},
        {"truncate", [](const std::string &path) {
            return copperfin::vfp::truncate_dbf_table_file(path, 0U);
        }},
        {"pack", [](const std::string &path) {
            return copperfin::vfp::pack_dbf_table_file(path);
        }},
        {"zap", [](const std::string &path) {
            return copperfin::vfp::zap_dbf_table_file(path);
        }}
    };

    for (const InvalidLayoutCase &invalid_case : cases) {
        const fs::path root = fresh_dir(std::string("ordinary_field_bounds_") + invalid_case.name);
        const std::string fixture_bytes = make_invalid_user_field_bounds_fixture(
            root / "source.dbf", invalid_case.second_offset, invalid_case.second_length, invalid_case.record_length);
        expect(!fixture_bytes.empty(), std::string(invalid_case.name) + ": fixture bytes should be available");
        if (fixture_bytes.empty()) {
            continue;
        }

        const fs::path parse_path = root / "parse.dbf";
        write_binary(parse_path, fixture_bytes);
        const auto parsed = copperfin::vfp::parse_dbf_table_from_file(parse_path.string());
        const auto fields = copperfin::vfp::parse_dbf_fields_from_file(parse_path.string());
        expect(!parsed.ok, std::string(invalid_case.name) + ": full parser should reject invalid field bounds");
        expect(!fields.ok, std::string(invalid_case.name) + ": fields-only parser should reject invalid field bounds");
        expect(parsed.table.records.empty(), std::string(invalid_case.name) + ": full parser must not expose records");
        expect(fields.fields.empty(), std::string(invalid_case.name) + ": fields-only parser must not expose descriptors");
        for (const std::string *error : {&parsed.error, &fields.error}) {
            expect(contains(*error, "SECOND"), "invalid-bounds diagnostic should identify the field");
            expect(contains(*error, invalid_case.byte_range), "invalid-bounds diagnostic should identify the byte range");
        }

        const auto inspection = copperfin::vfp::inspect_asset(parse_path.string());
        const auto inspection_issue = std::find_if(
            inspection.validation_issues.begin(), inspection.validation_issues.end(), [&](const auto &issue) {
                return issue.code == invalid_case.inspection_code;
            });
        expect(
            inspection_issue != inspection.validation_issues.end(),
            std::string(invalid_case.name) + ": inspector should classify the field layout violation");
        if (inspection_issue != inspection.validation_issues.end()) {
            expect(contains(inspection_issue->message, "SECOND"),
                   std::string(invalid_case.name) + ": inspector diagnostic should identify the field");
            expect(contains(inspection_issue->message, invalid_case.byte_range),
                   std::string(invalid_case.name) + ": inspector diagnostic should identify the byte range");
        }

        for (const auto &[suffix, mutation] : mutations) {
            const fs::path path = root / (std::string(invalid_case.name) + "_" + suffix + ".dbf");
            write_binary(path, fixture_bytes);
            const auto result = mutation(path.string());
            const std::string label = std::string(invalid_case.name) + " " + suffix;
            expect(!result.ok, label + " must reject invalid field bounds before writing");
            expect(slurp(path) == fixture_bytes, label + " must preserve the DBF bytes on rejection");
            expect(contains(result.error, "SECOND"), label + " diagnostic should identify the field");
            expect(contains(result.error, invalid_case.byte_range), label + " diagnostic should identify the byte range");
        }

        std::error_code ignored;
        fs::remove_all(root, ignored);
    }
}

void test_mutation_rejects_unterminated_header_without_scanning_record_bytes() {
    const fs::path root = fresh_dir("unterminated_header_payload_not_descriptor");
    const fs::path path = root / "malformed.dbf";
    std::string bytes(106U, '\0');
    bytes[0U] = static_cast<char>(0x30U);
    write_le_u32(bytes, 4U, 1U);
    write_le_u16(bytes, 8U, 65U);
    write_le_u16(bytes, 10U, 40U);
    std::copy_n("FIRST", 5U, bytes.begin() + 32);
    bytes[43U] = 'C';
    write_le_u32(bytes, 44U, 1U);
    bytes[48U] = 1;
    // There is no aligned descriptor terminator at byte 64. The following
    // record starts with bytes that resemble an invalid field descriptor; a
    // descriptor walk that escapes the declared header would expose its name
    // in the mutation diagnostic.
    std::copy_n("SENSITIVE", 9U, bytes.begin() + 64);
    bytes[75U] = 'C';
    write_le_u32(bytes, 76U, 1000U);
    bytes[80U] = 5;
    bytes[105U] = static_cast<char>(0x1AU);
    write_binary(path, bytes);

    const auto active_catalog = copperfin::localization::load_catalogs(
        copperfin::localization::resolve_catalog_root(),
        copperfin::localization::select_locale());
    const std::string expected_error = active_catalog.translate("Vfp.DbfTable.Error.TableHeaderTruncated");
    const auto replace_result = copperfin::vfp::replace_record_field_value(path.string(), 0U, "FIRST", "SAFE");
    expect(!replace_result.ok, "REPLACE must reject a DBF whose declared header has no aligned terminator");
    expect(replace_result.error == expected_error,
           "REPLACE should return the localized bounded-header error without falling back to a whole-file rewrite");
    expect(!contains(replace_result.error, "SENSITIVE"),
           "record payload bytes must not be surfaced as descriptor names");
    expect(slurp(path) == bytes, "rejected malformed-header REPLACE must preserve every DBF byte");

    const auto zap_result = copperfin::vfp::zap_dbf_table_file(path.string());
    expect(!zap_result.ok, "ZAP must reject a DBF whose declared header has no aligned terminator");
    expect(zap_result.error == expected_error,
           "ZAP should report the localized bounded-header error for an unterminated descriptor region");
    expect(!contains(zap_result.error, "SENSITIVE"),
           "record payload bytes must not be surfaced as descriptor names");
    expect(slurp(path) == bytes, "rejected malformed-header ZAP must preserve every DBF byte");

    std::error_code ignored;
    fs::remove_all(root, ignored);
}

void test_ordinary_field_cannot_claim_deletion_marker() {
    const fs::path root = fresh_dir("ordinary_field_deletion_marker");
    const fs::path source_path = root / "source.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
        {.name = "FIRST", .type = 'C', .length = 8U, .nullable = false},
        {.name = "SECOND", .type = 'C', .length = 8U, .nullable = false}
    };
    const auto created = copperfin::vfp::create_dbf_table_file(
        source_path.string(), fields, {{"AAAAAAAA", "BBBBBBBB"}});
    expect(created.ok, "deletion-marker fixture creation should succeed: " + created.error);
    if (!created.ok) {
        std::error_code ignored;
        fs::remove_all(root, ignored);
        return;
    }

    std::string invalid_bytes = slurp(source_path);
    write_le_u32(invalid_bytes, 32U + 12U, 0U);
    const fs::path invalid_path = root / "invalid.dbf";
    write_binary(invalid_path, invalid_bytes);

    const auto parsed = copperfin::vfp::parse_dbf_table_from_file(invalid_path.string());
    const auto parsed_fields = copperfin::vfp::parse_dbf_fields_from_file(invalid_path.string());
    expect(!parsed.ok, "full parser must reject a field that claims deletion byte 0");
    expect(!parsed_fields.ok, "fields-only parser must reject a field that claims deletion byte 0");
    expect(parsed.table.records.empty(), "full parser must not expose records after deletion-marker conflict");
    expect(parsed_fields.fields.empty(), "fields-only parser must not expose descriptors after deletion-marker conflict");
    for (const std::string* error : {&parsed.error, &parsed_fields.error}) {
        expect(contains(*error, "FIRST"), "parser diagnostic should identify the field claiming deletion byte 0");
        expect(contains(*error, "byte 0"), "parser diagnostic should identify deletion byte 0");
    }

    const auto inspection = copperfin::vfp::inspect_asset(invalid_path.string());
    expect(
        std::any_of(inspection.validation_issues.begin(), inspection.validation_issues.end(), [](const auto& issue) {
            return issue.code == "dbf.field_offset_invalid";
        }),
        "inspector should report a field claiming deletion byte 0 as an invalid offset");

    const std::vector<std::pair<std::string, std::function<copperfin::vfp::DbfWriteResult(const std::string&)>>> mutations = {
        {"replace_targeted", [](const std::string& path) {
            return copperfin::vfp::replace_record_field_value(path, 0U, "FIRST", "ZZZZZZZZ", false, false);
        }},
        {"replace_full_rewrite", [](const std::string& path) {
            return copperfin::vfp::replace_record_field_value_full_rewrite(path, 0U, "FIRST", "ZZZZZZZZ", false, false);
        }},
        {"append_targeted", [](const std::string& path) {
            return copperfin::vfp::append_blank_record_to_file(path);
        }},
        {"append_full_rewrite", [](const std::string& path) {
            return copperfin::vfp::append_blank_record_to_file_full_rewrite(path);
        }},
        {"delete_marker", [](const std::string& path) {
            return copperfin::vfp::set_record_deleted_flag(path, 0U, true);
        }},
        {"truncate", [](const std::string& path) {
            return copperfin::vfp::truncate_dbf_table_file(path, 0U);
        }},
        {"pack", [](const std::string& path) {
            return copperfin::vfp::pack_dbf_table_file(path);
        }},
        {"zap", [](const std::string& path) {
            return copperfin::vfp::zap_dbf_table_file(path);
        }}
    };
    for (const auto& [suffix, mutation] : mutations) {
        const fs::path path = root / (suffix + ".dbf");
        write_binary(path, invalid_bytes);
        const auto result = mutation(path.string());
        expect(!result.ok, suffix + " must reject a field claiming deletion byte 0");
        expect(slurp(path) == invalid_bytes, suffix + " must preserve DBF bytes on rejection");
        expect(
            contains(result.error, "FIRST") && contains(result.error, "byte 0"),
            suffix + " diagnostic should identify the field and deletion marker byte");
    }

    std::error_code ignored;
    fs::remove_all(root, ignored);
}

void expect_invalid_nullflags_layout_is_rejected_before_mutation(
    const std::string &label,
    const std::string &fixture_bytes,
    const std::vector<std::string> &diagnostic_parts) {
    if (fixture_bytes.empty()) {
        expect(false, label + "fixture bytes should be available");
        return;
    }

    const fs::path root = fresh_dir("nullflags_layout_" + label);
    const fs::path parse_path = root / "parse.dbf";
    write_binary(parse_path, fixture_bytes);
    const auto parsed = copperfin::vfp::parse_dbf_table_from_file(parse_path.string());
    const auto fields = copperfin::vfp::parse_dbf_fields_from_file(parse_path.string());
    expect(!parsed.ok, label + "full parser should reject the invalid _NullFlags layout");
    expect(!fields.ok, label + "fields-only parser should reject the invalid _NullFlags layout");
    expect(parsed.table.records.empty(), label + "full parser must not expose partial records");
    expect(fields.fields.empty(), label + "fields-only parser must not expose partial descriptors");
    for (const std::string &part : diagnostic_parts) {
        expect(contains(parsed.error, part), label + "full parser diagnostic should identify " + part);
        expect(contains(fields.error, part), label + "fields-only diagnostic should identify " + part);
    }

    const auto check_mutation = [&](
        const std::string &suffix,
        auto mutation) {
        const fs::path path = root / (suffix + ".dbf");
        write_binary(path, fixture_bytes);
        const auto result = mutation(path.string());
        expect(!result.ok, label + " " + suffix + " must reject before writing");
        expect(slurp(path) == fixture_bytes, label + " " + suffix + " must preserve the DBF byte-for-byte");
        for (const std::string &part : diagnostic_parts) {
            expect(contains(result.error, part), label + " " + suffix + " diagnostic should identify " + part);
        }
    };

    check_mutation("replace_targeted", [](const std::string &path) {
        return copperfin::vfp::replace_record_field_value(path, 0U, "F00", "", false, true);
    });
    check_mutation("replace_full_rewrite", [](const std::string &path) {
        return copperfin::vfp::replace_record_field_value_full_rewrite(path, 0U, "F00", "", false, true);
    });
    check_mutation("append_targeted", [](const std::string &path) {
        return copperfin::vfp::append_blank_record_to_file(path);
    });
    check_mutation("append_full_rewrite", [](const std::string &path) {
        return copperfin::vfp::append_blank_record_to_file_full_rewrite(path);
    });
    check_mutation("delete_marker", [](const std::string &path) {
        return copperfin::vfp::set_record_deleted_flag(path, 0U, true);
    });
    check_mutation("truncate", [](const std::string &path) {
        return copperfin::vfp::truncate_dbf_table_file(path, 0U);
    });
    check_mutation("pack", [](const std::string &path) {
        return copperfin::vfp::pack_dbf_table_file(path);
    });
    check_mutation("zap", [](const std::string &path) {
        return copperfin::vfp::zap_dbf_table_file(path);
    });

    std::error_code ignored;
    fs::remove_all(root, ignored);
}

void test_nullflags_duplicate_and_overlapping_descriptors_fail_closed() {
    const fs::path duplicate_dir = fresh_dir("nullflags_duplicate_source");
    const std::string duplicate_bytes = make_duplicate_nullflags_fixture(duplicate_dir / "duplicate.dbf");
    expect_invalid_nullflags_layout_is_rejected_before_mutation(
        "duplicate", duplicate_bytes, {"_NullFlags", "3..3", "4..4"});

    const fs::path field_overlap_dir = fresh_dir("nullflags_field_overlap_source");
    const std::string field_overlap_bytes = make_nullflags_offset_fixture(field_overlap_dir / "field-overlap.dbf", 1U);
    expect_invalid_nullflags_layout_is_rejected_before_mutation(
        "field_overlap", field_overlap_bytes, {"F00", "1..1"});

    const fs::path delete_overlap_dir = fresh_dir("nullflags_delete_overlap_source");
    const std::string delete_overlap_bytes = make_nullflags_offset_fixture(delete_overlap_dir / "delete-overlap.dbf", 0U);
    expect_invalid_nullflags_layout_is_rejected_before_mutation(
        "delete_overlap", delete_overlap_bytes, {"byte 0", "0..0"});

    std::error_code ignored;
    fs::remove_all(duplicate_dir, ignored);
    fs::remove_all(field_overlap_dir, ignored);
    fs::remove_all(delete_overlap_dir, ignored);
}

void test_nullflags_bitmap_width_and_record_bounds_fail_closed() {
    // The writer supplies valid controls at byte boundaries 8/9 and 16/17.
    // Every user field remains a non-NULL blank when its bit is clear.
    for (const std::size_t count : {8U, 9U, 16U, 17U}) {
        const fs::path dir = fresh_dir("nullflags_valid_" + std::to_string(count));
        const fs::path path = dir / "valid.dbf";
        const bool created = create_nullable_bitmap_fixture(path, count);
        expect(created, "valid bitmap: fixture creation should succeed");
        if (!created) {
            std::error_code ignored;
            fs::remove_all(dir, ignored);
            continue;
        }
        const auto parsed = copperfin::vfp::parse_dbf_table_from_file(path.string());
        const auto fields = copperfin::vfp::parse_dbf_fields_from_file(path.string());
        const std::string label = "valid bitmap (" + std::to_string(count) + "): ";
        const std::string bytes = slurp(path);
        const std::size_t null_flags_descriptor = 32U + (count * 32U);
        const std::size_t required_bytes = (count + 7U) / 8U;
        expect(parsed.ok, label + "full table parser should accept the writer's complete bitmap: " + parsed.error);
        expect(fields.ok, label + "fields-only parser should accept the writer's complete bitmap: " + fields.error);
        expect(fields.fields.size() == count + 1U, label + "fields-only result should retain each user field and the bitmap descriptor");
        expect(bytes.size() > null_flags_descriptor + 16U &&
                static_cast<unsigned char>(bytes[null_flags_descriptor + 16U]) == required_bytes,
            label + "the writer-generated bitmap should have one bit per nullable field");
        if (parsed.ok && !parsed.table.records.empty()) {
            expect(parsed.table.records.front().values.size() == count + 1U,
                label + "the full result should contain each user field and the bitmap descriptor");
            for (std::size_t index = 0U; index < count && index < parsed.table.records.front().values.size(); ++index) {
                const auto &value = parsed.table.records.front().values[index];
                expect(!value.is_null && value.display_value.empty(),
                    label + "a cleared bitmap bit must preserve a non-NULL blank in " + nullable_field_name(index));
            }
        }
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }

    // Each malformed control shortens the bitmap by exactly one byte, including
    // the one-byte boundary where the descriptor becomes length zero.
    for (const std::size_t count : {8U, 9U, 16U, 17U}) {
        const fs::path dir = fresh_dir("nullflags_short_" + std::to_string(count));
        const fs::path path = dir / "short.dbf";
        const bool created = create_nullable_bitmap_fixture(path, count);
        expect(created, "short bitmap: fixture creation should succeed");
        if (!created) {
            std::error_code ignored;
            fs::remove_all(dir, ignored);
            continue;
        }
        std::string bytes = slurp(path);
        const std::size_t null_flags_descriptor = 32U + (count * 32U);
        if (bytes.size() < null_flags_descriptor + 20U) {
            expect(false, "short bitmap: fixture must contain the complete _NullFlags descriptor");
            std::error_code ignored;
            fs::remove_all(dir, ignored);
            continue;
        }
        const std::size_t required_bytes = (count + 7U) / 8U;
        bytes[null_flags_descriptor + 16U] = static_cast<char>(required_bytes - 1U);
        write_binary(path, bytes);

        const auto parsed = copperfin::vfp::parse_dbf_table_from_file(path.string());
        const auto fields = copperfin::vfp::parse_dbf_fields_from_file(path.string());
        const std::string label = "short bitmap (" + std::to_string(count) + "): ";
        expect(!parsed.ok, label + "full table parser must reject an undersized _NullFlags bitmap");
        expect(!fields.ok, label + "fields-only parser must reject an undersized _NullFlags bitmap");
        expect(!parsed.error.empty(), label + "full table parser should return a structured diagnostic");
        expect(!fields.error.empty(), label + "fields-only parser should return a structured diagnostic");
        expect(parsed.table.records.empty(), label + "full table parser must not expose partial records");
        expect(fields.fields.empty(), label + "fields-only parser must not expose partial descriptors");
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }

    const fs::path dir = fresh_dir("nullflags_out_of_record");
    const fs::path path = dir / "outside.dbf";
    constexpr std::size_t nullable_count = 9U;
    const bool created = create_nullable_bitmap_fixture(path, nullable_count);
    expect(created, "out-of-record bitmap: fixture creation should succeed");
    if (!created) {
        std::error_code ignored;
        fs::remove_all(dir, ignored);
        return;
    }
    std::string bytes = slurp(path);
    const std::size_t null_flags_descriptor = 32U + (nullable_count * 32U);
    if (bytes.size() < null_flags_descriptor + 20U) {
        expect(false, "out-of-record bitmap: fixture must contain the complete _NullFlags descriptor");
        std::error_code ignored;
        fs::remove_all(dir, ignored);
        return;
    }
    const std::uint32_t record_length = le_u16(bytes, 10U);
    const std::uint32_t outside_offset = record_length;
    for (unsigned int byte = 0U; byte < 4U; ++byte) {
        bytes[null_flags_descriptor + 12U + byte] =
            static_cast<char>((outside_offset >> (byte * 8U)) & 0xFFU);
    }
    expect(le_u32(bytes, null_flags_descriptor + 12U) == outside_offset,
        "out-of-record bitmap fixture should encode the intended offset");
    write_binary(path, bytes);
    const auto parsed = copperfin::vfp::parse_dbf_table_from_file(path.string());
    const auto fields = copperfin::vfp::parse_dbf_fields_from_file(path.string());
    expect(!parsed.ok, "full table parser must reject a _NullFlags span beyond the record");
    expect(!fields.ok, "fields-only parser must reject a _NullFlags span beyond the record");
    expect(!parsed.error.empty(), "out-of-record full table parse should return a structured diagnostic");
    expect(!fields.error.empty(), "out-of-record fields-only parse should return a structured diagnostic");
    expect(parsed.table.records.empty(), "out-of-record full table parse must not expose partial records");
    expect(fields.fields.empty(), "out-of-record fields-only parse must not expose partial descriptors");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_mutations_reject_missing_or_short_nullflags_bitmap_before_writing() {
    struct InvalidBitmapCase {
        std::string label;
        std::size_t nullable_count;
        std::function<void(std::string&)> corrupt;
    };

    const std::vector<InvalidBitmapCase> cases = {
        {
            "missing",
            1U,
            [](std::string& bytes) {
                const std::size_t descriptor = 32U + 32U;
                bytes[descriptor + 11U] = 'C';
            }
        },
        {
            "zero_length",
            1U,
            [](std::string& bytes) {
                const std::size_t descriptor = 32U + 32U;
                bytes[descriptor + 16U] = 0;
            }
        },
        {
            "short_nonzero",
            9U,
            [](std::string& bytes) {
                const std::size_t descriptor = 32U + (9U * 32U);
                bytes[descriptor + 16U] = 1;
            }
        },
        {
            "out_of_record",
            1U,
            [](std::string& bytes) {
                const std::size_t descriptor = 32U + 32U;
                write_le_u32(bytes, descriptor + 12U, le_u16(bytes, 10U));
            }
        }
    };

    for (const InvalidBitmapCase& invalid_case : cases) {
        const fs::path root = fresh_dir("mutation_bitmap_" + invalid_case.label);
        const fs::path source = root / "source.dbf";
        const bool created = create_nullable_bitmap_fixture(source, invalid_case.nullable_count);
        expect(created, invalid_case.label + ": fixture creation should succeed");
        if (!created) {
            std::error_code ignored;
            fs::remove_all(root, ignored);
            continue;
        }
        const auto appended = copperfin::vfp::append_blank_record_to_file(source.string());
        expect(appended.ok, invalid_case.label + ": second record creation should succeed: " + appended.error);
        if (!appended.ok) {
            std::error_code ignored;
            fs::remove_all(root, ignored);
            continue;
        }

        std::string malformed_bytes = slurp(source);
        invalid_case.corrupt(malformed_bytes);
        const auto check_api = [&](const std::string& path_suffix, auto mutation, bool is_null) {
            const fs::path path = root / (path_suffix + ".dbf");
            write_binary(path, malformed_bytes);
            const auto result = mutation(path.string(), is_null);
            expect(!result.ok,
                invalid_case.label + " " + path_suffix + (is_null ? " set-NULL" : " clear-NULL") +
                    " mutation must reject an invalid bitmap");
            expect(contains(result.error, "_NullFlags") &&
                   (contains(result.error, "bitmap") || contains(result.error, "mapa de bits")),
                invalid_case.label + " " + path_suffix + " should return the structured bitmap diagnostic: " + result.error);
            expect(slurp(path) == malformed_bytes,
                invalid_case.label + " " + path_suffix + (is_null ? " set-NULL" : " clear-NULL") +
                    " must preserve the DBF byte-for-byte");
        };

        for (const bool is_null : {true, false}) {
            check_api("targeted", [is_null](const std::string& path, bool) {
                return copperfin::vfp::replace_record_field_value(
                    path, 0U, "F00", is_null ? "" : "X", false, is_null);
            }, is_null);
            check_api("full_rewrite", [is_null](const std::string& path, bool) {
                return copperfin::vfp::replace_record_field_value_full_rewrite(
                    path, 0U, "F00", is_null ? "" : "X", false, is_null);
            }, is_null);
        }

        const auto check_non_field_mutation = [&](const std::string& path_suffix, auto mutation) {
            const fs::path path = root / (path_suffix + ".dbf");
            write_binary(path, malformed_bytes);
            const auto result = mutation(path.string());
            expect(!result.ok,
                invalid_case.label + " " + path_suffix + " must reject an invalid bitmap");
            expect(contains(result.error, "_NullFlags") &&
                   (contains(result.error, "bitmap") || contains(result.error, "mapa de bits")),
                invalid_case.label + " " + path_suffix +
                    " should return the structured bitmap diagnostic: " + result.error);
            expect(slurp(path) == malformed_bytes,
                invalid_case.label + " " + path_suffix + " must preserve the DBF byte-for-byte");
        };
        check_non_field_mutation("staged_append", [](const std::string& path) {
            return copperfin::vfp::stage_dbf_raw_record_appends(
                path, {{std::nullopt, {}}});
        });
        check_non_field_mutation("staged_reorder", [](const std::string& path) {
            return copperfin::vfp::stage_dbf_raw_record_reorder(path, {1U, 0U});
        });

        {
            const fs::path path = root / "schema_rewrite.dbf";
            write_binary(path, malformed_bytes);
            const auto parsed = copperfin::vfp::parse_dbf_table_from_file(path.string());
            if (invalid_case.label == "missing") {
                expect(parsed.ok,
                    "missing-bitmap schema-rewrite regression must reach the rewrite boundary");
            }
            const auto result = copperfin::vfp::add_dbf_table_field(
                path.string(), copperfin::vfp::DbfFieldDescriptor{"ADDED", 'C', 0U, 1U, 0U, false});
            expect(!result.ok,
                invalid_case.label + " schema rewrite must reject an invalid _NullFlags bitmap");
            expect(contains(result.error, "_NullFlags") &&
                   (contains(result.error, "bitmap") || contains(result.error, "mapa de bits")),
                invalid_case.label + " schema rewrite should return the structured bitmap diagnostic: " + result.error);
            expect(slurp(path) == malformed_bytes,
                invalid_case.label + " rejected schema rewrite must preserve the DBF byte-for-byte");
        }

        std::error_code ignored;
        fs::remove_all(root, ignored);
    }

    const fs::path prg_root = fresh_dir("mutation_bitmap_missing_prg");
    const fs::path prg_table_path = prg_root / "missing.dbf";
    const bool prg_fixture_created = create_nullable_bitmap_fixture(prg_table_path, 1U);
    expect(prg_fixture_created, "missing bitmap PRG fixture creation should succeed");
    if (prg_fixture_created) {
        std::string malformed_bytes = slurp(prg_table_path);
        malformed_bytes[32U + 32U + 11U] = 'C';
        write_binary(prg_table_path, malformed_bytes);

        std::string message;
        const bool completed = run_script(
            prg_root,
            "USE missing\n"
            "REPLACE F00 WITH .NULL.\n"
            "TABLEUPDATE(.T.)\n"
            "USE\n",
            message);
        expect(!completed,
            "missing bitmap PRG mutation should surface the structured write failure: " + message);
        expect(contains(message, "_NullFlags") &&
               (contains(message, "bitmap") || contains(message, "mapa de bits")),
            "missing bitmap PRG mutation should identify the invalid bitmap in its diagnostic: " + message);
        expect(slurp(prg_table_path) == malformed_bytes,
            "missing bitmap PRG mutation must preserve the DBF byte-for-byte");
    }
    std::error_code ignored;
    fs::remove_all(prg_root, ignored);
}

void test_null_blanks_the_dbf_slot_for_every_field_type() {
    const fs::path dir = fresh_dir("slots");
    std::string message;
    const bool ok = run_script(dir,
        "CREATE TABLE secrets (NAME C(12) NULL, AMT N(8,2) NULL, DT D NULL, FLAG L NULL, QTY I NULL)\n"
        "APPEND BLANK\n"
        "REPLACE NAME WITH 'topsecret', AMT WITH 1234.56, DT WITH DATE(2026,1,2), FLAG WITH .T., QTY WITH 987654\n"
        "USE\nUSE secrets\n"
        "REPLACE NAME WITH .NULL., AMT WITH .NULL., DT WITH .NULL., FLAG WITH .NULL., QTY WITH .NULL.\n"
        "STRTOFILE(IIF(ISNULL(NAME),'1','0')+IIF(ISNULL(AMT),'1','0')+IIF(ISNULL(DT),'1','0')+"
        "IIF(ISNULL(FLAG),'1','0')+IIF(ISNULL(QTY),'1','0'), 'flags.txt')\n"
        "USE\n",
        message);
    expect(ok, "null slots: script should complete: " + message);
    expect(read_text(dir / "flags.txt") == "11111", "null slots: every field must still read as .NULL. (the flag is authoritative)");
    const std::string dbf = slurp(dir / "secrets.dbf");
    expect(!contains(dbf, "topsecret"), "null slots: the character value must not remain in the record");
    expect(!contains(dbf, "1234.56"), "null slots: the numeric value must not remain in the record");
    expect(!contains(dbf, "20260102"), "null slots: the date value must not remain in the record");
    const std::size_t header_length = le_u16(dbf, 8U);
    const std::size_t record_start = header_length + 1U;   // past the deletion flag
    const std::string name_slot = dbf.substr(record_start, 12U);
    expect(name_slot == std::string(12U, ' '), "null slots: the C(12) slot should be blank");
    const std::string amt_slot = dbf.substr(record_start + 12U, 8U);
    expect(amt_slot == std::string(8U, ' '), "null slots: the N(8,2) slot should be blank");
    const std::string qty_bytes = std::string("\x06\x12\x0F\x00", 4U);   // 987654 little-endian
    expect(!contains(dbf.substr(record_start), qty_bytes), "null slots: the integer value must not remain in the record");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_assigning_a_value_after_null_clears_the_flag() {
    const fs::path dir = fresh_dir("reassign");
    std::string message;
    const bool ok = run_script(dir,
        "CREATE TABLE t (NAME C(12) NULL)\n"
        "APPEND BLANK\n"
        "REPLACE NAME WITH .NULL.\n"
        "USE\nUSE t\n"
        "REPLACE NAME WITH 'back'\n"
        "STRTOFILE(IIF(ISNULL(NAME),'1','0')+ALLTRIM(NAME), 'out.txt')\n"
        "USE\n",
        message);
    expect(ok, "reassign: script should complete: " + message);
    expect(read_text(dir / "out.txt") == "0back", "reassign: a value assigned after .NULL. must read back and clear the flag");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// Two memo rows; nulling the first must leave the second untouched.
const char *kMemoSetup =
    "CREATE TABLE notes (ID N(3), NOTE M NULL)\n"
    "APPEND BLANK\nREPLACE ID WITH 1, NOTE WITH 'memo-secret-text-one'\n"
    "APPEND BLANK\nREPLACE ID WITH 2, NOTE WITH 'keep-me-please'\n"
    "USE\nUSE notes\n";

void test_null_memo_scrubs_the_superseded_block() {
    const fs::path dir = fresh_dir("memo_null");
    std::string message;
    const bool ok = run_script(dir,
        std::string(kMemoSetup) +
        "GO 1\nREPLACE NOTE WITH .NULL.\n"
        "STRTOFILE(IIF(ISNULL(NOTE),'1','0'), 'first.txt')\n"
        "GO 2\nSTRTOFILE(ALLTRIM(NOTE), 'second.txt')\n"
        "USE\n",
        message);
    expect(ok, "memo null: script should complete: " + message);
    expect(read_text(dir / "first.txt") == "1", "memo null: the nulled memo field must read as .NULL. (its flag is now set)");
    expect(read_text(dir / "second.txt") == "keep-me-please", "memo null: the other row's memo must be untouched");
    const std::string fpt = slurp(dir / "notes.fpt");
    expect(!contains(fpt, "memo-secret-text-one"), "memo null: the superseded block must be scrubbed from the FPT");
    expect(contains(fpt, "keep-me-please"), "memo null: the other row's block must remain in the FPT");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_overwriting_a_memo_scrubs_the_old_block() {
    const fs::path dir = fresh_dir("memo_overwrite");
    std::string message;
    const bool ok = run_script(dir,
        "CREATE TABLE notes (NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE NOTE WITH 'old-secret-A'\n"
        "USE\nUSE notes\n"
        "REPLACE NOTE WITH 'new-B'\n"
        "STRTOFILE(ALLTRIM(NOTE), 'out.txt')\n"
        "USE\n",
        message);
    expect(ok, "memo overwrite: script should complete: " + message);
    expect(read_text(dir / "out.txt") == "new-B", "memo overwrite: the new text must read back");
    const std::string fpt = slurp(dir / "notes.fpt");
    expect(!contains(fpt, "old-secret-A"), "memo overwrite: the replaced text must be scrubbed from the FPT");
    expect(contains(fpt, "new-B"), "memo overwrite: the new text must be in the FPT");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_additive_memo_append_scrubs_the_superseded_block() {
    const fs::path dir = fresh_dir("memo_additive");
    std::string message;
    const bool ok = run_script(dir,
        "CREATE TABLE notes (NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE NOTE WITH 'AAAA-secret'\n"
        "USE\nUSE notes\n"
        "REPLACE NOTE WITH ' BBBB' ADDITIVE\n"
        "STRTOFILE(ALLTRIM(NOTE), 'out.txt')\n"
        "USE\n",
        message);
    expect(ok, "memo additive: script should complete: " + message);
    expect(read_text(dir / "out.txt") == "AAAA-secret BBBB", "memo additive: the combined text must read back");
    const std::string fpt = slurp(dir / "notes.fpt");
    expect(occurrences(fpt, "AAAA-secret") == 1U,
        "memo additive: only the new combined block may contain the old text, got " + std::to_string(occurrences(fpt, "AAAA-secret")));
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// A block still referenced by another record must never be scrubbed.
void test_a_shared_memo_block_is_not_scrubbed() {
    const fs::path dir = fresh_dir("memo_shared");
    std::string message;
    bool ok = run_script(dir,
        "CREATE TABLE notes (ID N(3), NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE ID WITH 1, NOTE WITH 'shared-block-text'\n"
        "APPEND BLANK\nREPLACE ID WITH 2\n"
        "USE\n",
        message);
    expect(ok, "memo shared: setup should complete: " + message);
    std::string dbf = slurp(dir / "notes.dbf");
    const std::size_t header_length = le_u16(dbf, 8U);
    const std::size_t record_length = le_u16(dbf, 10U);
    const std::size_t pointer_offset = 1U + 3U;   // deletion flag + ID N(3)
    const std::size_t first = header_length + pointer_offset;
    const std::size_t second = header_length + record_length + pointer_offset;
    for (std::size_t index = 0U; index < 4U; ++index) {
        dbf[second + index] = dbf[first + index];   // record 2 now points at record 1's block
    }
    {
        std::ofstream file(dir / "notes.dbf", std::ios::binary | std::ios::trunc);
        file.write(dbf.data(), static_cast<std::streamsize>(dbf.size()));
    }
    ok = run_script(dir,
        "USE notes\nGO 1\nREPLACE NOTE WITH .NULL.\n"
        "GO 2\nSTRTOFILE(ALLTRIM(NOTE), 'second.txt')\n"
        "USE\n",
        message);
    expect(ok, "memo shared: script should complete: " + message);
    expect(read_text(dir / "second.txt") == "shared-block-text", "memo shared: the other record must still read the shared block");
    expect(contains(slurp(dir / "notes.fpt"), "shared-block-text"), "memo shared: a block another record references must not be scrubbed");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_memo_scrub_can_be_disabled_by_environment() {
    const fs::path dir = fresh_dir("memo_env");
    copperfin::test_support::ScopedEnvironmentValue disable_scrub("COPPERFIN_DBF_MEMO_SCRUB", "off");
    std::string message;
    const bool ok = run_script(dir,
        "CREATE TABLE notes (NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE NOTE WITH 'kept-when-disabled'\n"
        "USE\nUSE notes\nREPLACE NOTE WITH .NULL.\n"
        "STRTOFILE(IIF(ISNULL(NOTE),'1','0'), 'out.txt')\nUSE\n",
        message);
    expect(ok, "memo env: script should complete: " + message);
    expect(read_text(dir / "out.txt") == "1", "memo env: the null flag is set whether or not the scrub runs");
    expect(contains(slurp(dir / "notes.fpt"), "kept-when-disabled"),
        "memo env: COPPERFIN_DBF_MEMO_SCRUB=off must leave the superseded block as VFP9 does");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// Every field type, through the runtime: the field reads as .NULL., the old value is not in the
// record, and (where the type stores inline) the slot holds a canonical blank/zero.
void test_null_blanks_inline_storage_for_every_inline_type() {
    struct Spec { const char *name; const char *decl; const char *value; const char *needle; };
    const Spec specs[] = {
        {"C", "C(12)", "'SECRETVALUE'", "SECRETVALUE"},
        {"N", "N(10,2)", "123456.78", "123456.78"},
        {"F", "F(10,2)", "123456.78", "123456.78"},
        {"D", "D", "DATE(2026,1,2)", "20260102"},
        {"T", "T", "DATETIME(2026,1,2,3,4,5)", ""},
        {"L", "L", ".T.", ""},
        {"I", "I", "987654", ""},
        {"B", "B(4)", "3.14159", ""},
        {"Y", "Y", "1234.5678", ""},
        {"V", "V(20)", "'SECRETVALUE'", "SECRETVALUE"},
        {"Q", "Q(20)", "'SECRETVALUE'", "SECRETVALUE"},
    };
    for (const Spec &spec : specs) {
        const fs::path dir = fresh_dir(std::string("inline_") + spec.name);
        std::string message;
        const bool ok = run_script(dir,
            std::string("CREATE TABLE tt (ID N(3), F ") + spec.decl + " NULL)\n"
            "APPEND BLANK\nREPLACE ID WITH 1, F WITH " + spec.value + "\n"
            "USE\nUSE tt\n"
            "REPLACE F WITH .NULL.\n"
            "STRTOFILE(IIF(ISNULL(F),'NULL','NOTNULL'), 'isnull.txt')\n"
            "USE\n",
            message);
        const std::string label = std::string("inline type ") + spec.name + ": ";
        expect(ok, label + "script should complete: " + message);
        expect(read_text(dir / "isnull.txt") == "NULL", label + "the field must read as .NULL.");
        const std::string dbf = slurp(dir / "tt.dbf");
        if (spec.needle[0] != '\0') {
            expect(!contains(dbf, spec.needle), label + "the old value must not remain in the record");
        }
        // The record is: deletion flag, ID N(3), the field, then the _NullFlags byte. The field's
        // slot must be entirely blank (spaces), zero, or the logical-null '?' -- never the old bytes.
        const std::size_t header_length = le_u16(dbf, 8U);
        const std::size_t record_length = le_u16(dbf, 10U);
        const std::string record = dbf.substr(header_length, record_length);
        const std::string slot = record.substr(4U, record_length - 4U - 1U);
        bool canonical = true;
        for (const char ch : slot) {
            canonical = canonical && (ch == ' ' || ch == '\0' || ch == '?');
        }
        expect(canonical, label + "the slot must be a canonical blank/zero after NULL");
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }
}

// General ('G'), Picture ('P') and Blob ('W') fields hold a block pointer into the FPT. A Blob is
// created as a Memo and retyped, because the DBF layer has no Blob payload writer of its own.
void test_null_reclaims_the_fpt_block_of_general_picture_and_blob_fields() {
    for (const char type : {'G', 'P', 'W'}) {
        const fs::path dir = fresh_dir(std::string("pointer_") + type);
        const std::string path = (dir / "obj.dbf").string();
        const char create_as = type == 'W' ? 'M' : type;
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
            {.name = "KEEP", .type = 'M', .length = 4U},
            {.name = "OBJ", .type = create_as, .length = 4U, .nullable = true},
        };
        const auto created = copperfin::vfp::create_dbf_table_file(
            path, fields, {{"keep-me-please", std::string("SECRET-") + type + "-PAYLOAD"}});
        const std::string label = std::string("pointer type ") + type + ": ";
        expect(created.ok, label + "fixture should be created: " + created.error);
        if (type == 'W') {
            // Retype the second descriptor M -> W (the type byte is at offset 11 of each descriptor).
            std::fstream file(path, std::ios::in | std::ios::out | std::ios::binary);
            file.seekp(32 + 32 + 11);
            file.put('W');
        }
        const std::string payload = std::string("SECRET-") + type + "-PAYLOAD";
        expect(contains(slurp(dir / "obj.fpt"), payload), label + "fixture: the payload should be in the FPT");

        const auto nulled = copperfin::vfp::replace_record_field_value(path, 0U, "OBJ", "", false, true);
        expect(nulled.ok, label + "REPLACE ... WITH .NULL. should succeed: " + nulled.error);
        const std::string fpt = slurp(dir / "obj.fpt");
        expect(!contains(fpt, payload), label + "the superseded FPT block must be scrubbed");
        expect(contains(fpt, "keep-me-please"), label + "the other field's block must be untouched");

        const std::string dbf = slurp(path);
        const std::size_t header_length = le_u16(dbf, 8U);
        const std::size_t record_length = le_u16(dbf, 10U);
        const std::size_t obj_offset = header_length + 1U + 4U;   // deletion flag + KEEP pointer
        expect(dbf.substr(obj_offset, 4U) == std::string(4U, '\0'), label + "the pointer must be cleared");
        // The hidden _NullFlags byte is the last byte of the record; OBJ is the only nullable field,
        // so its bit is bit 0.
        const unsigned char flags = static_cast<unsigned char>(dbf[header_length + record_length - 1U]);
        expect((flags & 0x01U) != 0U, label + "the field's _NullFlags bit must be set");
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }
}

// Assigning a non-null value to a Blob repoints or rewrites its pointer: the superseded block goes.
void test_replacing_a_blob_pointer_reclaims_the_old_block() {
    const fs::path dir = fresh_dir("blob_replace");
    const std::string path = (dir / "blob.dbf").string();
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
        {.name = "OBJ", .type = 'M', .length = 4U, .nullable = true},
    };
    const auto created = copperfin::vfp::create_dbf_table_file(path, fields, {{"BLOB-ORIGINAL-PAYLOAD"}});
    expect(created.ok, "blob replace: fixture should be created: " + created.error);
    {
        std::fstream file(path, std::ios::in | std::ios::out | std::ios::binary);
        file.seekp(32 + 11);
        file.put('W');
    }
    const auto replaced = copperfin::vfp::replace_record_field_value(path, 0U, "OBJ", "0x00000000", false, false);
    expect(replaced.ok, "blob replace: the opaque assignment should succeed: " + replaced.error);
    expect(!contains(slurp(dir / "blob.fpt"), "BLOB-ORIGINAL-PAYLOAD"),
        "blob replace: the block the old pointer referenced must be scrubbed");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// Table buffering keeps the pre-edit and pending copies of a row; wiping them on TABLEUPDATE/TABLEREVERT
// must not change what those commands do.
void test_buffered_null_keeps_commit_and_revert_semantics() {
    const fs::path dir = fresh_dir("buffered");
    std::string message;
    const bool ok = run_script(dir,
        "CREATE TABLE t (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'topsecret'\n"
        "USE\nUSE t\n"
        "CURSORSETPROP('Buffering', 5)\n"
        "REPLACE NAME WITH .NULL.\n"
        "STRTOFILE(IIF(ISNULL(NAME),'1','0'), 'pending.txt')\n"
        "TABLEREVERT(.T.)\n"
        "STRTOFILE(IIF(ISNULL(NAME),'1','0')+ALLTRIM(NAME), 'reverted.txt')\n"
        "REPLACE NAME WITH .NULL.\n"
        "TABLEUPDATE(.T.)\n"
        "STRTOFILE(IIF(ISNULL(NAME),'1','0'), 'committed.txt')\n"
        "USE\n",
        message);
    expect(ok, "buffered null: script should complete: " + message);
    expect(read_text(dir / "pending.txt") == "1", "buffered null: the pending value reads as .NULL.");
    expect(read_text(dir / "reverted.txt") == "0topsecret", "buffered null: TABLEREVERT must restore the original value");
    expect(read_text(dir / "committed.txt") == "1", "buffered null: TABLEUPDATE must commit the .NULL.");
    expect(!contains(slurp(dir / "t.dbf"), "topsecret"), "buffered null: the committed record must not hold the old value");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// Command UNDO keeps a full pre-image of the table (DBF and FPT) so a REPLACE can be undone. That
// pre-image holds exactly the value a NULL assignment supersedes, so it must not outlive the point at
// which the command can still be undone: it is wiped when the session ends, and when the journal entry
// is consumed or dropped.
std::string scan_tree_for(const fs::path &root, const std::string &needle) {
    std::error_code ignored;
    if (!fs::exists(root, ignored)) {
        return {};
    }
    for (const auto &entry : fs::recursive_directory_iterator(root, ignored)) {
        if (entry.is_regular_file(ignored) && contains(slurp(entry.path()), needle)) {
            return entry.path().string();
        }
    }
    return {};
}

fs::path find_journal_backup(const fs::path &root) {
    std::error_code ignored;
    if (!fs::exists(root, ignored)) {
        return {};
    }
    fs::path newest;
    fs::file_time_type newest_time{};
    for (const auto &entry : fs::recursive_directory_iterator(root, ignored)) {
        if (entry.is_regular_file(ignored) && entry.path().filename().string().starts_with("backup_")) {
            const fs::path journal = entry.path().parent_path() / "journal.log";
            const auto modified = fs::last_write_time(journal, ignored);
            if (ignored) {
                ignored.clear();
                continue;
            }
            if (newest.empty() || modified > newest_time ||
                (modified == newest_time && entry.path().parent_path().filename() > newest.parent_path().filename())) {
                newest = entry.path();
                newest_time = modified;
            }
        }
    }
    return newest;
}

fs::path find_retained_journal_with_child(const fs::path &root, const fs::path &child_name) {
    std::error_code error;
    if (!fs::exists(root, error) || error) {
        return {};
    }
    for (const auto &entry : fs::directory_iterator(root, error)) {
        if (error) {
            return {};
        }
        if (entry.is_directory(error) && !error && fs::is_directory(entry.path() / child_name, error) && !error) {
            return entry.path();
        }
        error.clear();
    }
    return {};
}

void test_transaction_and_command_undo_retire_journal_on_hardlink_rejection() {
    for (const std::string mode : {"transaction", "command-undo"}) {
        const bool transaction_case = mode == "transaction";
        const fs::path dir = fresh_dir("journal_hardlink_" + mode);
        const fs::path runtime_temp = dir / "runtime_temp";
        fs::create_directories(runtime_temp);
        const fs::path script = dir / "script" / "run.prg";
        std::string body;
        std::size_t pause_line = 0U;
        if (mode == "transaction") {
            body =
                "CREATE TABLE notes (NAME C(12) NULL)\n"
                "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
                "USE\nUSE notes\n"
                "BEGIN TRANSACTION\n"
                "REPLACE NAME WITH .NULL.\n"
                "END TRANSACTION\n"
                "USE\nUSE notes\n"
                "STRTOFILE(IIF(ISNULL(NAME), 'NULL', ALLTRIM(NAME)), 'transaction-result.txt')\n"
                "USE\nRETURN\n";
            pause_line = 8U;
        } else {
            const fs::path setup_script = dir / "script" / "setup.prg";
            write_text(setup_script,
                "CREATE TABLE notes (NAME C(12) NULL)\n"
                "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
                "USE\nRETURN\n");
            auto setup_options = make_runtime_session_options(setup_script.string(), dir.string(), false);
            setup_options.temp_directory = runtime_temp.string();
            auto setup_session = copperfin::runtime::PrgRuntimeSession::create(setup_options);
            const auto setup_state = setup_session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(setup_state.completed, "command-undo: fixture setup should complete: " + setup_state.message);
            body =
                "USE notes\n"
                "REPLACE NAME WITH 'replacement'\n"
                "UNDO\nUSE\nUSE notes\n"
                "STRTOFILE(ALLTRIM(NAME), 'transaction-result.txt')\n"
                "USE\nRETURN\n";
            pause_line = 3U;
        }
        write_text(script, body);
        const fs::path outside = dir / "outside-sentinel";
        write_text(outside, "DO-NOT-ZERO");
        {
            auto options = make_runtime_session_options(script.string(), dir.string(), false);
            options.temp_directory = runtime_temp.string();
            auto session = copperfin::runtime::PrgRuntimeSession::create(options);
            session.add_breakpoint({script.string(), pause_line});
            const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
                mode + ": runtime should pause immediately before the journal cleanup/replay command: " + paused.message);
            const fs::path journal_root = runtime_temp /
                (mode == "transaction" ? "transactions" : "command_undo");
            const fs::path backup = find_journal_backup(journal_root);
            expect(!backup.empty(), mode + ": runtime should have an actual on-disk pre-image at the pause");
            if (!backup.empty()) {
                std::error_code link_error;
                fs::create_hard_link(outside, backup.parent_path() / "outside_alias", link_error);
                expect(!link_error, mode + ": controlled outside hard link should be created: " + link_error.message());
                if (!link_error) {
                    const auto continued = session.run(copperfin::runtime::DebugResumeAction::continue_run);
                    expect(continued.completed,
                        mode + ": data commit/undo should complete after journal retirement even if wiping is rejected: " + continued.message);
                    expect(read_text(outside) == "DO-NOT-ZERO",
                        mode + ": outside hard-link alias bytes must be preserved exactly");
                    const fs::path retired_backup = find_journal_backup(runtime_temp / "retired_journals");
                    expect(!retired_backup.empty() && fs::exists(retired_backup),
                        mode + ": rejected wipe must retain the retired pre-image outside the replay directory");
                    if (!retired_backup.empty()) {
                        const std::string retained_preimage = slurp(retired_backup);
                        expect(!retained_preimage.empty() &&
                                   std::any_of(retained_preimage.begin(), retained_preimage.end(),
                                       [](char value) { return value != '\0'; }),
                            mode + ": rejected wipe must retain the original pre-image bytes for manual recovery");
                    }
                    expect(!fs::exists(backup),
                        mode + ": the exact completed journal must leave its replay directory");
                    const std::string expected_value = mode == "transaction" ? "NULL" : "original";
                    expect(read_text(dir / "transaction-result.txt") == expected_value,
                        mode + ": the live table must reflect the completed commit or undo");
                }
            }
        }
        if (transaction_case) {
            const fs::path newer_script = dir / "script" / "newer.prg";
            write_text(newer_script,
                "USE notes\nREPLACE NAME WITH 'newer-work'\nUSE\nRETURN\n");
            auto newer_options = make_runtime_session_options(newer_script.string(), dir.string(), false);
            newer_options.temp_directory = runtime_temp.string();
            auto newer_session = copperfin::runtime::PrgRuntimeSession::create(newer_options);
            const auto newer_state = newer_session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(newer_state.completed, "transaction: later write should complete: " + newer_state.message);
            const fs::path verify_script = dir / "script" / "verify.prg";
            write_text(verify_script,
                "USE notes\nSTRTOFILE(ALLTRIM(NAME), 'newer-result.txt')\nUSE\nRETURN\n");
            auto verify_options = make_runtime_session_options(verify_script.string(), dir.string(), false);
            verify_options.temp_directory = runtime_temp.string();
            auto verify_session = copperfin::runtime::PrgRuntimeSession::create(verify_options);
            const auto verify_state = verify_session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(verify_state.completed, "transaction: restart verification should complete: " + verify_state.message);
            expect(read_text(dir / "newer-result.txt") == "newer-work",
                "transaction: a retired commit journal must not overwrite newer work on restart");
        }
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }
}

void test_transaction_retirement_failure_does_not_replay_resolved_journal() {
    const fs::path dir = fresh_dir("journal_retirement_blocked");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    // A regular file prevents creation of the quarantine directory while still
    // allowing the journal itself to record its resolved outcome.
    write_text(runtime_temp / "retired_journals", "block-quarantine");
    const fs::path script = dir / "script" / "run.prg";
    write_text(script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nUSE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'committed'\n"
        "END TRANSACTION\n"
        "USE\nRETURN\n");
    auto options = make_runtime_session_options(script.string(), dir.string(), false);
    options.temp_directory = runtime_temp.string();
    auto session = copperfin::runtime::PrgRuntimeSession::create(options);
    const auto committed = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(committed.completed, "blocked retirement: completed commit should not become a rollback: " + committed.message);

    const fs::path journal = find_journal_backup(runtime_temp / "transactions");
    expect(!journal.empty(), "blocked retirement: unresolved directory should remain for cleanup retry");
    if (!journal.empty()) {
        std::ifstream marker(journal.parent_path() / "resolved", std::ios::binary);
        std::string marker_contents;
        std::getline(marker, marker_contents);
        expect(marker && marker_contents == "RESOLVED\t1",
            "blocked retirement: journal must durably record its completed outcome before retirement");
        marker.close();
        std::error_code marker_error;
        fs::remove(journal.parent_path() / "resolved", marker_error);
        expect(!marker_error, "blocked retirement: simulate interruption before pending-marker rename");
        write_text(journal.parent_path() / "resolved.pending.0", "RESOLVED\t1\n");
    }

    const fs::path newer_script = dir / "script" / "newer.prg";
    write_text(newer_script, "USE notes\nREPLACE NAME WITH 'newer-work'\nUSE\nRETURN\n");
    auto newer_options = make_runtime_session_options(newer_script.string(), dir.string(), false);
    newer_options.temp_directory = runtime_temp.string();
    auto newer_session = copperfin::runtime::PrgRuntimeSession::create(newer_options);
    const auto newer_state = newer_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(newer_state.completed, "blocked retirement: later unrelated startup/write should proceed: " + newer_state.message);

    const fs::path verify_script = dir / "script" / "verify.prg";
    write_text(verify_script,
        "USE notes\nSTRTOFILE(ALLTRIM(NAME), 'verify.txt')\nUSE\nRETURN\n");
    auto verify_options = make_runtime_session_options(verify_script.string(), dir.string(), false);
    verify_options.temp_directory = runtime_temp.string();
    auto verify_session = copperfin::runtime::PrgRuntimeSession::create(verify_options);
    const auto verified = verify_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(verified.completed, "blocked retirement: restart verification should complete: " + verified.message);
    expect(read_text(dir / "verify.txt") == "newer-work",
        "blocked retirement: resolved pre-image must not overwrite later writes on restart");

    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_transaction_rollback_backup_failure_blocks_until_recovery_can_resume() {
    const fs::path dir = fresh_dir("rollback_backup_failure");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path setup_script = dir / "script" / "setup.prg";
    write_text(setup_script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nRETURN\n");
    {
        auto setup_options = make_runtime_session_options(setup_script.string(), dir.string(), false);
        setup_options.temp_directory = runtime_temp.string();
        auto setup_session = copperfin::runtime::PrgRuntimeSession::create(setup_options);
        const auto setup_state = setup_session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(setup_state.completed, "rollback backup failure: setup should complete: " + setup_state.message);
    }

    const fs::path script = dir / "script" / "rollback.prg";
    write_text(script,
        "USE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'txn-value'\n"
        "ROLLBACK\n"
        "USE\nRETURN\n");
    auto options = make_runtime_session_options(script.string(), dir.string(), false);
    options.temp_directory = runtime_temp.string();
    const fs::path table = dir / "notes.dbf";
    fs::path backup;
    const fs::path saved_backup = dir / "saved-backup";
    std::error_code error;
    std::string transaction_bytes;
    {
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        session.add_breakpoint({script.string(), 4U});
        const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
            "rollback backup failure: pause before rollback: " + paused.message);
        transaction_bytes = slurp(table);
        backup = find_journal_backup(runtime_temp / "transactions");
        expect(!backup.empty(), "rollback backup failure: transaction should have a pre-image backup");
        fs::rename(backup, saved_backup, error);
        expect(!error, "rollback backup failure: simulate unavailable pre-image: " + error.message());
        const auto failed_rollback = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(failed_rollback.reason == copperfin::runtime::DebugPauseReason::error,
            "rollback backup failure must fail closed when its pre-image is unavailable");
        expect(slurp(table) == transaction_bytes,
            "rollback backup failure must not alter table bytes without a complete pre-image");
    }

    const fs::path unrelated_script = dir / "script" / "unrelated.prg";
    write_text(unrelated_script, "x = 1\nRETURN\n");
    auto blocked_options = make_runtime_session_options(unrelated_script.string(), dir.string(), false);
    blocked_options.temp_directory = runtime_temp.string();
    auto blocked_session = copperfin::runtime::PrgRuntimeSession::create(blocked_options);
    const auto blocked_state = blocked_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(blocked_state.reason == copperfin::runtime::DebugPauseReason::error,
        "unresolved rollback must block execution while its pre-image is unavailable");
    expect(slurp(table) == transaction_bytes,
        "blocked recovery must not replay an old pre-image over in-progress table bytes");

    fs::rename(saved_backup, backup, error);
    expect(!error, "rollback backup failure: restore pre-image for retry: " + error.message());
    auto retry_options = make_runtime_session_options(unrelated_script.string(), dir.string(), false);
    retry_options.temp_directory = runtime_temp.string();
    auto retry_session = copperfin::runtime::PrgRuntimeSession::create(retry_options);
    const auto retry_state = retry_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(retry_state.completed,
        "rollback recovery should resume when its pre-image is restored: " + retry_state.message);
    const fs::path verify_script = dir / "script" / "verify.prg";
    write_text(verify_script,
        "USE notes\nSTRTOFILE(ALLTRIM(NAME), 'verify.txt')\nUSE\nRETURN\n");
    auto verify_options = make_runtime_session_options(verify_script.string(), dir.string(), false);
    verify_options.temp_directory = runtime_temp.string();
    auto verify_session = copperfin::runtime::PrgRuntimeSession::create(verify_options);
    const auto verify_state = verify_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(verify_state.completed, "rollback backup failure: verify recovery: " + verify_state.message);
    expect(read_text(dir / "verify.txt") == "original",
        "resumed rollback should restore the original table bytes");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_malformed_resolved_marker_preserves_transaction_recovery_journal() {
    const fs::path dir = fresh_dir("malformed_resolved_marker");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path script = dir / "script" / "rollback.prg";
    write_text(script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nUSE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'changed'\n"
        "USE\nROLLBACK\nRETURN\n");
    auto options = make_runtime_session_options(script.string(), dir.string(), false);
    options.temp_directory = runtime_temp.string();
    {
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        session.add_breakpoint({script.string(), 8U});
        const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
            "malformed marker: pause with an outstanding transaction: " + paused.message);
        const fs::path backup = find_journal_backup(runtime_temp / "transactions");
        expect(!backup.empty(), "malformed marker: transaction pre-image must exist");
        if (!backup.empty())
        {
            write_text(backup.parent_path() / "resolved", "malformed\n");
            const fs::path unrelated_script = dir / "script" / "unrelated.prg";
            write_text(unrelated_script, "x = 1\nRETURN\n");
            auto unrelated_options = make_runtime_session_options(
                unrelated_script.string(), dir.string(), false);
            unrelated_options.temp_directory = runtime_temp.string();
            auto unrelated_session = copperfin::runtime::PrgRuntimeSession::create(unrelated_options);
            const auto unrelated = unrelated_session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(unrelated.reason == copperfin::runtime::DebugPauseReason::error,
                "malformed resolution marker must block ambiguous recovery rather than discard it");
            expect(fs::exists(backup) && fs::file_size(backup) > 0U,
                "malformed resolution marker must preserve the pre-image for recovery");
        }
    }
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_transaction_cleanup_failure_cannot_replay_wiped_preimage() {
    const fs::path dir = fresh_dir("journal_cleanup_failure");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path script = dir / "script" / "run.prg";
    write_text(script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nUSE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH .NULL.\n"
        "END TRANSACTION\n"
        "USE\nUSE notes\n"
        "STRTOFILE(IIF(ISNULL(NAME), 'NULL', ALLTRIM(NAME)), 'committed.txt')\n"
        "USE\nRETURN\n");
    {
        auto options = make_runtime_session_options(script.string(), dir.string(), false);
        options.temp_directory = runtime_temp.string();
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        session.add_breakpoint({script.string(), 8U});
        const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
            "cleanup failure: pause immediately before transaction commit: " + paused.message);
        const fs::path backup = find_journal_backup(runtime_temp / "transactions");
        expect(!backup.empty(), "cleanup failure: transaction should have a pre-image before commit");
        if (!backup.empty()) {
            copperfin::security::secure_file_wipe_test_hooks::fail_next_removal_after_wipe_for_testing();
            const auto continued = session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(!copperfin::security::secure_file_wipe_test_hooks::removal_failure_after_wipe_is_armed_for_testing(),
                "cleanup failure: deterministic post-wipe failure hook should be consumed");
            expect(continued.completed,
                "cleanup failure after retirement should not roll back a committed transaction: " + continued.message);
            expect(read_text(dir / "committed.txt") == "NULL",
                "cleanup failure after retirement must leave the committed table intact");
            expect(find_journal_backup(runtime_temp / "transactions").empty(),
                "cleanup failure must not leave a replayable transaction journal");
            const fs::path retired_backup = find_journal_backup(runtime_temp / "retired_journals");
            expect(!retired_backup.empty(),
                "cleanup failure should retain the retired journal as non-replayable evidence");
            if (!retired_backup.empty()) {
                const std::string retained_bytes = read_text(retired_backup);
                expect(!retained_bytes.empty() &&
                           std::all_of(retained_bytes.begin(), retained_bytes.end(), [](char value) { return value == '\0'; }),
                    "injected cleanup failure must occur after the retained pre-image has been wiped");
            }
        }
    }
    const fs::path retired_backup = find_journal_backup(runtime_temp / "retired_journals");
    expect(!retired_backup.empty(),
        "cleanup failure: completed journal should remain in the retired cleanup area");
    if (!retired_backup.empty()) {
        const fs::path resolved_marker = retired_backup.parent_path() / "resolved";
        write_text(resolved_marker, std::string("\0", 1U));
        const std::string interrupted_marker = slurp(resolved_marker);
        expect(interrupted_marker.size() == 1U && interrupted_marker.front() == '\0',
            "cleanup failure: fixture must model interruption after wiping the completion marker");
    }
    const fs::path newer_script = dir / "script" / "newer.prg";
    write_text(newer_script, "USE notes\nREPLACE NAME WITH 'newer-work'\nUSE\nRETURN\n");
    auto newer_options = make_runtime_session_options(newer_script.string(), dir.string(), false);
    newer_options.temp_directory = runtime_temp.string();
    auto newer_session = copperfin::runtime::PrgRuntimeSession::create(newer_options);
    const auto newer_state = newer_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(newer_state.completed,
        "interrupted retired cleanup must not block a later session: " + newer_state.message);
    expect(!find_journal_backup(runtime_temp / "retired_journals").empty(),
        "interrupted cleanup evidence should remain available without being replayed");
    const fs::path verify_script = dir / "script" / "verify.prg";
    write_text(verify_script,
        "USE notes\nSTRTOFILE(ALLTRIM(NAME), 'verify.txt')\nUSE\nRETURN\n");
    auto verify_options = make_runtime_session_options(verify_script.string(), dir.string(), false);
    verify_options.temp_directory = runtime_temp.string();
    auto verify_session = copperfin::runtime::PrgRuntimeSession::create(verify_options);
    const auto verify_state = verify_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(verify_state.completed,
        "cleanup failure after commit: restart verification should complete: " + verify_state.message);
    expect(read_text(dir / "verify.txt") == "newer-work",
        "cleanup failure after commit must not replay its retired pre-image over later writes");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

void test_transaction_rollback_cleanup_keeps_resolved_marker_authoritative() {
#if !defined(_WIN32)
    if (::geteuid() == 0) {
        return;
    }
    const fs::path dir = fresh_dir("rollback_cleanup_resolved_marker");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path script = dir / "script" / "rollback.prg";
    write_text(script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nUSE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'changed'\n"
        "ROLLBACK\n"
        "USE\nUSE notes\n"
        "STRTOFILE(ALLTRIM(NAME), 'rollback-result.txt')\n"
        "USE\nRETURN\n");
    {
        auto options = make_runtime_session_options(script.string(), dir.string(), false);
        options.temp_directory = runtime_temp.string();
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        session.add_breakpoint({script.string(), 8U});
        const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
            "rollback cleanup: pause immediately before rollback: " + paused.message);
        const fs::path backup = find_journal_backup(runtime_temp / "transactions");
        expect(!backup.empty(), "rollback cleanup: transaction pre-image should exist");
        if (!backup.empty()) {
            const fs::path blocked = backup.parent_path() / "blocked-cleanup";
            fs::create_directories(blocked);
            write_text(blocked / "sentinel", "cleanup-failure-sentinel");
            std::error_code permission_error;
            fs::permissions(blocked, fs::perms::owner_read | fs::perms::owner_exec,
                fs::perm_options::replace, permission_error);
            expect(!permission_error, "rollback cleanup: block retired-directory removal: " + permission_error.message());
            if (!permission_error) {
                const auto rolled_back = session.run(copperfin::runtime::DebugResumeAction::continue_run);
                expect(rolled_back.completed,
                    "rollback cleanup should still finish after journal retirement: " + rolled_back.message);
                expect(read_text(dir / "rollback-result.txt") == "original",
                    "rollback cleanup failure must preserve the restored table value");
            }
        }
    }

    const fs::path retired_root = find_retained_journal_with_child(
        runtime_temp / "retired_journals", "blocked-cleanup");
    expect(!retired_root.empty(), "rollback cleanup: failed removal should retain its retired journal");
    if (!retired_root.empty()) {
        // Model the exact crash residue after the secure wipe has zeroed the
        // rollback-intent file but could not remove the nested directory.
        write_text(retired_root / "rollback.started", std::string("\0", 1U));
        std::ifstream resolved(retired_root / "resolved", std::ios::binary);
        std::string resolved_contents;
        std::getline(resolved, resolved_contents);
        expect(resolved && resolved_contents == "RESOLVED\t1",
            "rollback cleanup should repair the resolution marker after the wipe partially completes");
        const std::string rollback_marker = slurp(retired_root / "rollback.started");
        expect(!rollback_marker.empty() &&
                   std::all_of(rollback_marker.begin(), rollback_marker.end(), [](char value) { return value == '\0'; }),
            "rollback cleanup fixture must retain the damaged rollback-intent marker");
    }

    const fs::path unrelated_script = dir / "script" / "unrelated.prg";
    write_text(unrelated_script, "x = 1\nRETURN\n");
    auto restart_options = make_runtime_session_options(unrelated_script.string(), dir.string(), false);
    restart_options.temp_directory = runtime_temp.string();
    auto restarted = copperfin::runtime::PrgRuntimeSession::create(restart_options);
    const auto restart_state = restarted.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(restart_state.completed,
        "a valid resolved marker must take precedence over a wiped rollback-intent marker: " + restart_state.message);
    expect(read_text(dir / "rollback-result.txt") == "original",
        "startup cleanup must not replay a resolved rollback pre-image over the restored table");

    std::error_code permission_error;
    if (!retired_root.empty()) {
        fs::permissions(retired_root / "blocked-cleanup", fs::perms::owner_all,
            fs::perm_options::replace, permission_error);
    }
    expect(!permission_error, "rollback cleanup: restore permissions for test cleanup: " + permission_error.message());
    std::error_code ignored;
    fs::remove_all(dir, ignored);
#endif
}

void test_command_undo_cleanup_repairs_resolved_marker() {
#if !defined(_WIN32)
    if (::geteuid() == 0) {
        return;
    }
    const fs::path dir = fresh_dir("undo_cleanup_resolved_marker");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path setup_script = dir / "script" / "setup.prg";
    write_text(setup_script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nRETURN\n");
    {
        auto options = make_runtime_session_options(setup_script.string(), dir.string(), false);
        options.temp_directory = runtime_temp.string();
        auto setup = copperfin::runtime::PrgRuntimeSession::create(options);
        const auto state = setup.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "undo cleanup: setup should complete: " + state.message);
    }

    const fs::path undo_script = dir / "script" / "undo.prg";
    write_text(undo_script,
        "USE notes\n"
        "REPLACE NAME WITH 'changed'\n"
        "UNDO\n"
        "USE\nRETURN\n");
    {
        auto options = make_runtime_session_options(undo_script.string(), dir.string(), false);
        options.temp_directory = runtime_temp.string();
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        session.add_breakpoint({undo_script.string(), 3U});
        const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
            "undo cleanup: pause immediately before UNDO: " + paused.message);
        const fs::path backup = find_journal_backup(runtime_temp / "command_undo");
        expect(!backup.empty(), "undo cleanup: command pre-image should exist");
        if (!backup.empty()) {
            const fs::path blocked = backup.parent_path() / "blocked-cleanup";
            fs::create_directories(blocked);
            write_text(blocked / "sentinel", "cleanup-failure-sentinel");
            std::error_code permission_error;
            fs::permissions(blocked, fs::perms::owner_read | fs::perms::owner_exec,
                fs::perm_options::replace, permission_error);
            expect(!permission_error, "undo cleanup: block retired-directory removal: " + permission_error.message());
            if (!permission_error) {
                const auto undone = session.run(copperfin::runtime::DebugResumeAction::continue_run);
                expect(undone.completed, "UNDO should finish when only secure cleanup is pending: " + undone.message);
                expect(read_text(dir / "notes.dbf").find("original") != std::string::npos,
                    "UNDO cleanup failure must keep the restored pre-command table bytes");
            }
        }
    }

    const fs::path retired_root = find_retained_journal_with_child(
        runtime_temp / "retired_journals", "blocked-cleanup");
    expect(!retired_root.empty(), "undo cleanup: failed removal should retain its retired journal");
    if (!retired_root.empty()) {
        std::ifstream resolved(retired_root / "resolved", std::ios::binary);
        std::string resolved_contents;
        std::getline(resolved, resolved_contents);
        expect(resolved && resolved_contents == "RESOLVED\t1",
            "command-UNDO cleanup should repair the resolved marker after a partial wipe");
    }

    const fs::path unrelated_script = dir / "script" / "unrelated.prg";
    write_text(unrelated_script, "x = 1\nRETURN\n");
    auto restart_options = make_runtime_session_options(unrelated_script.string(), dir.string(), false);
    restart_options.temp_directory = runtime_temp.string();
    auto restarted = copperfin::runtime::PrgRuntimeSession::create(restart_options);
    const auto restart_state = restarted.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(restart_state.completed,
        "a command-UNDO resolved marker should prevent startup from blocking on retained cleanup evidence: " +
            restart_state.message);
    expect(read_text(dir / "notes.dbf").find("original") != std::string::npos,
        "startup must not replay an undo journal whose resolved marker was repaired");

    std::error_code permission_error;
    if (!retired_root.empty()) {
        fs::permissions(retired_root / "blocked-cleanup", fs::perms::owner_all,
            fs::perm_options::replace, permission_error);
    }
    expect(!permission_error, "undo cleanup: restore permissions for test cleanup: " + permission_error.message());
    std::error_code ignored;
    fs::remove_all(dir, ignored);
#endif
}

void test_transaction_writable_backup_from_read_only_companion() {
    const fs::path dir = fresh_dir("read_only_companion_backup");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path script = dir / "script" / "run.prg";
    write_text(script,
        "CREATE TABLE notes (NAME C(12) NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original'\n"
        "USE\nUSE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'committed'\n"
        "END TRANSACTION\n"
        "USE\nUSE notes\n"
        "STRTOFILE(ALLTRIM(NAME), 'committed.txt')\n"
        "USE\nRETURN\n");
    write_text(dir / "notes.fpt", "read-only-companion");
    std::error_code permission_error;
    fs::permissions(dir / "notes.fpt", fs::perms::owner_read, fs::perm_options::replace, permission_error);
    expect(!permission_error, "read-only companion: make controlled file read-only: " + permission_error.message());
    if (!permission_error) {
        auto options = make_runtime_session_options(script.string(), dir.string(), false);
        options.temp_directory = runtime_temp.string();
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        session.add_breakpoint({script.string(), 6U});
        const auto paused = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
            "read-only companion: pause before transaction backup creation: " + paused.message);
        const auto continued = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(continued.completed,
            "read-only companion backup should be made writable for secure cleanup: " + continued.message);
        expect(read_text(dir / "committed.txt") == "committed",
            "read-only companion must not cause a completed table transaction to roll back");
        expect(read_text(dir / "notes.fpt") == "read-only-companion",
            "making a backup writable must not alter its read-only source companion");
        expect(find_journal_backup(runtime_temp / "retired_journals").empty(),
            "read-only companion: successful cleanup must remove the retired backup, proving it was writable");
    }
    std::error_code ignored;
    fs::permissions(dir / "notes.fpt", fs::perms::owner_write, fs::perm_options::add, ignored);
    fs::remove_all(dir, ignored);
}

void test_transaction_rollback_restores_read_only_companion_and_allows_later_writes() {
    const fs::path dir = fresh_dir("read_only_companion_rollback");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path setup_script = dir / "script" / "setup.prg";
    write_text(setup_script,
        "CREATE TABLE notes (NAME C(12) NULL, NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original', NOTE WITH 'original-memo'\n"
        "USE\nRETURN\n");
    {
        auto setup_options = make_runtime_session_options(setup_script.string(), dir.string(), false);
        setup_options.temp_directory = runtime_temp.string();
        auto setup_session = copperfin::runtime::PrgRuntimeSession::create(setup_options);
        const auto setup_state = setup_session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(setup_state.completed, "read-only rollback: fixture setup should complete: " + setup_state.message);
    }

    const fs::path companion = dir / "notes.fpt";
    const std::string original_companion = slurp(companion);

    const fs::path rollback_script = dir / "script" / "rollback.prg";
    write_text(rollback_script,
        "USE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'rolled-back', NOTE WITH 'transaction-memo'\n"
        "USE\n"
        "ROLLBACK\n"
        "USE\nUSE notes\n"
        "STRTOFILE(ALLTRIM(NAME) + ':' + ALLTRIM(NOTE), 'rollback-result.txt')\n"
        "USE\nRETURN\n");
    auto rollback_options = make_runtime_session_options(rollback_script.string(), dir.string(), false);
    rollback_options.temp_directory = runtime_temp.string();
    auto rollback_session = copperfin::runtime::PrgRuntimeSession::create(rollback_options);
    rollback_session.add_breakpoint({rollback_script.string(), 5U});
    const auto paused = rollback_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(paused.reason == copperfin::runtime::DebugPauseReason::breakpoint,
        "read-only rollback: pause before ROLLBACK after mutating the companion: " + paused.message);
    const std::string mutated_companion = slurp(companion);
    expect(mutated_companion != original_companion,
        "read-only rollback: transaction must change the companion before it is made read-only");
    std::error_code permission_error;
    fs::permissions(companion, fs::perms::owner_read, fs::perm_options::replace, permission_error);
    expect(!permission_error, "read-only rollback: set companion read-only: " + permission_error.message());
    const fs::perms expected_read_only_permissions = fs::status(companion).permissions() & fs::perms::mask;

    const auto rollback_state = rollback_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(rollback_state.completed,
        "read-only rollback: rollback must restore a read-only companion without leaving a replayable journal: " +
            rollback_state.message);
    expect(read_text(dir / "rollback-result.txt") == "original:original-memo",
        "read-only rollback: table and memo values should return to their pre-transaction state");
    expect(slurp(companion) == original_companion,
        "read-only rollback: modified companion bytes must be restored from the journal pre-image");
    const fs::perms restored_permissions = fs::status(companion).permissions();
    expect((restored_permissions & fs::perms::mask) == expected_read_only_permissions,
        "read-only rollback: companion permissions should exactly match the pre-rollback mode");
    expect(find_journal_backup(runtime_temp / "transactions").empty(),
        "read-only rollback: successful restoration must remove the replayable transaction journal");

    const fs::path newer_script = dir / "script" / "newer.prg";
    write_text(newer_script, "USE notes\nREPLACE NAME WITH 'newer-work'\nUSE\nRETURN\n");
    auto newer_options = make_runtime_session_options(newer_script.string(), dir.string(), false);
    newer_options.temp_directory = runtime_temp.string();
    auto newer_session = copperfin::runtime::PrgRuntimeSession::create(newer_options);
    const auto newer_state = newer_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(newer_state.completed, "read-only rollback: later write should complete: " + newer_state.message);
    const fs::path verify_script = dir / "script" / "verify.prg";
    write_text(verify_script,
        "USE notes\nSTRTOFILE(ALLTRIM(NAME), 'verify.txt')\nUSE\nRETURN\n");
    auto verify_options = make_runtime_session_options(verify_script.string(), dir.string(), false);
    verify_options.temp_directory = runtime_temp.string();
    auto verify_session = copperfin::runtime::PrgRuntimeSession::create(verify_options);
    const auto verify_state = verify_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(verify_state.completed, "read-only rollback: restart verification should complete: " + verify_state.message);
    expect(read_text(dir / "verify.txt") == "newer-work",
        "read-only rollback: a completed recovery must not replay its pre-image over later writes");

    std::error_code ignored;
    fs::permissions(companion, fs::perms::owner_write, fs::perm_options::add, ignored);
    fs::remove_all(dir, ignored);
}

void test_transaction_symlink_write_fails_closed_without_partial_changes() {
#if !defined(_WIN32)
    const fs::path dir = fresh_dir("symlinked_table_rollback");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const fs::path setup_script = dir / "script" / "setup.prg";
    write_text(setup_script,
        "CREATE TABLE notes (NAME C(12) NULL, NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'original', NOTE WITH 'original-memo'\n"
        "USE\nRETURN\n");
    auto setup_options = make_runtime_session_options(setup_script.string(), dir.string(), false);
    setup_options.temp_directory = runtime_temp.string();
    auto setup_session = copperfin::runtime::PrgRuntimeSession::create(setup_options);
    const auto setup_state = setup_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(setup_state.completed, "symlink write: setup should complete: " + setup_state.message);

    const fs::path dbf = dir / "notes.dbf";
    const fs::path dbf_target = dir / "backing.dbf";
    const fs::path fpt = dir / "notes.fpt";
    const fs::path fpt_target = dir / "backing.fpt";
    const std::string original_dbf = slurp(dbf);
    const std::string original_fpt = slurp(fpt);
    std::error_code error;
    fs::rename(dbf, dbf_target, error);
    expect(!error, "symlink write: move DBF backing file: " + error.message());
    fs::create_symlink(dbf_target.filename(), dbf, error);
    expect(!error, "symlink write: link DBF table path: " + error.message());
    fs::rename(fpt, fpt_target, error);
    expect(!error, "symlink write: move FPT backing file: " + error.message());
    fs::create_symlink(fpt_target.filename(), fpt, error);
    expect(!error, "symlink write: link FPT companion path: " + error.message());

    const fs::path mutation_script = dir / "script" / "mutation.prg";
    write_text(mutation_script,
        "USE notes\n"
        "BEGIN TRANSACTION\n"
        "REPLACE NAME WITH 'changed', NOTE WITH 'changed-memo'\n"
        "USE\nRETURN\n");
    auto mutation_options = make_runtime_session_options(mutation_script.string(), dir.string(), false);
    mutation_options.temp_directory = runtime_temp.string();
    {
        auto mutation_session = copperfin::runtime::PrgRuntimeSession::create(mutation_options);
        const auto mutation = mutation_session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(mutation.reason == copperfin::runtime::DebugPauseReason::error,
            "symlink mutation must fail closed when the runtime cannot safely write through the link");
        expect(slurp(dbf_target) == original_dbf,
            "symlink mutation failure must not partially change DBF target bytes");
        expect(slurp(fpt_target) == original_fpt,
            "symlink mutation failure must not partially change memo target bytes");
    }
    expect(fs::is_symlink(fs::symlink_status(dbf)), "symlink write must preserve the DBF symlink");
    expect(fs::is_symlink(fs::symlink_status(fpt)), "symlink write must preserve the FPT symlink");
    expect(slurp(dbf_target) == original_dbf, "symlink write must restore DBF target bytes");
    expect(slurp(fpt_target) == original_fpt, "symlink write must restore memo target bytes");
    expect(find_journal_backup(runtime_temp / "transactions").empty(),
        "symlink mutation failure must not leave a replayable transaction journal");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
#endif
}

void test_command_undo_backups_do_not_keep_the_superseded_value() {
    const fs::path dir = fresh_dir("undo_backup");
    const fs::path runtime_temp = dir / "runtime_temp";
    fs::create_directories(runtime_temp);
    const std::string body =
        "CREATE TABLE notes (NAME C(12) NULL, NOTE M NULL)\n"
        "APPEND BLANK\nREPLACE NAME WITH 'topsecret', NOTE WITH 'memo-secret-text'\n"
        "USE\nUSE notes\n"
        "REPLACE NAME WITH .NULL., NOTE WITH .NULL.\n"
        "USE\n";
    write_text(dir / "script" / "run.prg", body + "RETURN\n");
    std::string alive_hit_name;
    std::string alive_hit_memo;
    {
        auto options = make_runtime_session_options((dir / "script" / "run.prg").string(), dir.string(), false);
        options.temp_directory = runtime_temp.string();
        auto session = copperfin::runtime::PrgRuntimeSession::create(options);
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "undo backup: script should complete: " + state.message);
        // While the session is alive the pre-image is still needed for UNDO and is allowed to exist.
        alive_hit_name = scan_tree_for(runtime_temp, "topsecret");
        alive_hit_memo = scan_tree_for(runtime_temp, "memo-secret-text");
    }
    expect(scan_tree_for(runtime_temp, "topsecret").empty(),
        "undo backup: no runtime-temp file may keep the old character value after the session ends, found " +
            scan_tree_for(runtime_temp, "topsecret") + " (alive: " + alive_hit_name + ")");
    expect(scan_tree_for(runtime_temp, "memo-secret-text").empty(),
        "undo backup: no runtime-temp file may keep the old memo text after the session ends, found " +
            scan_tree_for(runtime_temp, "memo-secret-text") + " (alive: " + alive_hit_memo + ")");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// BEGIN TRANSACTION backs the table up the same way; commit and rollback must not leave that backup
// (which holds the pre-transaction value) behind in the temp directory.
void test_transaction_backups_do_not_keep_the_superseded_value() {
    for (const char *ending : {"END TRANSACTION", "ROLLBACK"}) {
        const std::string mode = std::string(ending) == "ROLLBACK" ? "rollback" : "commit";
        const fs::path dir = fresh_dir("txn_" + mode);
        const fs::path runtime_temp = dir / "runtime_temp";
        fs::create_directories(runtime_temp);
        write_text(dir / "script" / "run.prg",
            "CREATE TABLE notes (NAME C(12) NULL, NOTE M NULL)\n"
            "APPEND BLANK\nREPLACE NAME WITH 'txnsecret', NOTE WITH 'txn-memo-secret'\n"
            "USE\nUSE notes\n"
            "BEGIN TRANSACTION\n"
            "REPLACE NAME WITH .NULL., NOTE WITH .NULL.\n" + std::string(ending) + "\n"
            "USE\nRETURN\n");
        {
            auto options = make_runtime_session_options((dir / "script" / "run.prg").string(), dir.string(), false);
            options.temp_directory = runtime_temp.string();
            auto session = copperfin::runtime::PrgRuntimeSession::create(options);
            const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
            expect(state.completed, "transaction " + mode + ": script should complete: " + state.message);
        }
        expect(scan_tree_for(runtime_temp, "txnsecret").empty(),
            "transaction " + mode + ": no runtime-temp file may keep the old value, found " + scan_tree_for(runtime_temp, "txnsecret"));
        expect(scan_tree_for(runtime_temp, "txn-memo-secret").empty(),
            "transaction " + mode + ": no runtime-temp file may keep the old memo text, found " + scan_tree_for(runtime_temp, "txn-memo-secret"));
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }
}

void test_secure_remove_tree_deletes_files_and_never_follows_symlinks() {
    const fs::path dir = fresh_dir("remove_tree");
    const fs::path tree = dir / "tree";
    fs::create_directories(tree / "nested");
    write_text(tree / "a.dbf", std::string(200000U, 'S'));   // larger than one wipe chunk
    write_text(tree / "nested" / "b.fpt", "secret");
    write_text(dir / "outside.txt", "must-survive");
    std::error_code link_error;
#if !defined(_WIN32)
    fs::create_symlink(dir / "outside.txt", tree / "link.txt", link_error);
#else
    link_error = std::make_error_code(std::errc::operation_not_supported);
#endif
    expect(copperfin::security::secure_remove_tree(tree), "secure_remove_tree should succeed for owned files and stable symlinks");
    expect(!fs::exists(tree), "secure_remove_tree must delete the whole tree");
    expect(read_text(dir / "outside.txt") == "must-survive",
        "secure_remove_tree must never follow a symlink out of the tree" + std::string(link_error ? " (no symlinks on this host)" : ""));
    expect(copperfin::security::secure_remove_tree(dir / "does-not-exist"), "missing secure_remove_tree path should be an idempotent success");

#if !defined(_WIN32)
    const fs::path many_files = dir / "many-files";
    fs::create_directories(many_files);
    for (std::size_t index = 0U; index < 300U; ++index) {
        write_text(many_files / ("file-" + std::to_string(index)), "owned-preimage");
    }
    struct rlimit original_limit{};
    const int get_limit_result = ::getrlimit(RLIMIT_NOFILE, &original_limit);
    expect(get_limit_result == 0, "many-file cleanup test should read the current descriptor limit");
    if (get_limit_result == 0) {
        struct rlimit constrained_limit = original_limit;
        bool can_run_many_file_check = true;
        bool changed_limit = false;
        if (constrained_limit.rlim_cur > 128U) {
            constrained_limit.rlim_cur = 128U;
            const int set_limit_result = ::setrlimit(RLIMIT_NOFILE, &constrained_limit);
            expect(set_limit_result == 0, "many-file cleanup test should constrain the descriptor limit");
            can_run_many_file_check = set_limit_result == 0;
            changed_limit = set_limit_result == 0;
        }
        if (can_run_many_file_check) {
            const bool removed_many = copperfin::security::secure_remove_tree(many_files);
            expect(removed_many,
                "secure_remove_tree should not need one open descriptor per journal file");
        }
        if (changed_limit) {
            const int restore_result = ::setrlimit(RLIMIT_NOFILE, &original_limit);
            expect(restore_result == 0, "restore descriptor limit after many-file cleanup test");
        }
        if (!can_run_many_file_check) {
            std::error_code ignored;
            fs::remove_all(many_files, ignored);
        }
    } else {
        std::error_code ignored;
        fs::remove_all(many_files, ignored);
    }
#endif

    const fs::path hardlink_tree = dir / "hardlink-tree";
    const fs::path outside = dir / "outside-sentinel";
    fs::create_directories(hardlink_tree);
    write_text(hardlink_tree / "aaa-ordinary", "KEEP-OWNED-FIRST");
    write_text(hardlink_tree / "zzz-ordinary", "KEEP-OWNED-LAST");
    write_text(outside, "DO-NOT-ZERO");
    std::error_code hardlink_error;
    fs::create_hard_link(outside, hardlink_tree / "preimage", hardlink_error);
    if (!hardlink_error) {
        expect(!copperfin::security::secure_remove_tree(hardlink_tree),
            "secure_remove_tree must reject a regular file with an outside hard-link alias");
        expect(!copperfin::security::secure_remove_tree(outside),
            "secure_remove_tree must also reject a multiply-linked regular-file root");
        expect(fs::exists(hardlink_tree / "preimage"),
            "rejected secure_remove_tree must retain the journal entry for recovery");
        expect(read_text(outside) == "DO-NOT-ZERO",
            "rejected secure_remove_tree must preserve the exact bytes of the outside alias");
        expect(read_text(hardlink_tree / "aaa-ordinary") == "KEEP-OWNED-FIRST" &&
                   read_text(hardlink_tree / "zzz-ordinary") == "KEEP-OWNED-LAST",
            "unsafe-tree preflight must reject before wiping any ordinary file in the same tree");
        expect(fs::hard_link_count(outside) == 2U,
            "rejected secure_remove_tree must not unlink either hard-link name");
    } else {
        expect(false, "test filesystem must support a controlled hard-link regression case: " + hardlink_error.message());
    }

#if !defined(_WIN32)
    for (const std::string& suffix : {std::string("/"), std::string("/.")}) {
        const fs::path outside_directory = dir / (suffix == "/" ? "symlink-root-slash-target" : "symlink-root-dot-target");
        const fs::path symlink_root = dir / (suffix == "/" ? "symlink-root-slash" : "symlink-root-dot");
        fs::create_directories(outside_directory);
        write_text(outside_directory / "secret.txt", "SENTINEL");
        std::error_code root_link_error;
        fs::create_directory_symlink(outside_directory, symlink_root, root_link_error);
        expect(!root_link_error,
            "test filesystem must create a directory symlink for root spelling " + suffix +
                (root_link_error ? ": " + root_link_error.message() : std::string{}));
        if (!root_link_error) {
            const fs::path spelled_root(symlink_root.string() + suffix);
            expect(!copperfin::security::secure_remove_tree(spelled_root),
                "secure_remove_tree must reject a symlink root spelled with " + suffix);
            expect(fs::is_symlink(fs::symlink_status(symlink_root)),
                "rejected symlink-root cleanup must preserve the symlink entry for " + suffix);
            expect(fs::exists(outside_directory / "secret.txt") &&
                       read_text(outside_directory / "secret.txt") == "SENTINEL",
                "rejected symlink-root cleanup must preserve exact outside bytes for " + suffix);
        }
        std::error_code cleanup_error;
        fs::remove(symlink_root, cleanup_error);
        fs::remove_all(outside_directory, cleanup_error);
    }
#endif

    const fs::path replacement_dir = dir / "replacement";
    fs::create_directories(replacement_dir);
    const fs::path checked_path = replacement_dir / "preimage";
    const fs::path displaced_path = replacement_dir / "displaced";
    write_text(checked_path, "ORIGINAL");
    copperfin::security::secure_file_wipe_detail::OpenFile opened;
    expect(copperfin::security::secure_file_wipe_detail::open_file(checked_path, opened),
        "single-link regular file should pass identity-bound preflight");
    fs::rename(checked_path, displaced_path);
    write_text(checked_path, "REPLACEMENT");
    expect(!copperfin::security::secure_file_wipe_detail::wipe_open_file(opened),
        "wipe must reject a pathname replaced after its object was opened");
    expect(read_text(checked_path) == "REPLACEMENT" && read_text(displaced_path) == "ORIGINAL",
        "path replacement rejection must preserve both original and replacement bytes");

    const fs::path ancestor_dir = dir / "ancestor";
    const fs::path displaced_dir = dir / "ancestor-displaced";
    const fs::path external_dir = dir / "external";
    fs::create_directories(ancestor_dir);
    fs::create_directories(external_dir);
    const fs::path anchored_path = ancestor_dir / "preimage";
    const fs::path external_victim = external_dir / "victim";
    write_text(anchored_path, "ORIGINAL-ANCHORED");
    write_text(external_victim, "EXTERNAL-MUST-SURVIVE");
    copperfin::security::secure_file_wipe_detail::OpenFile anchored;
    expect(copperfin::security::secure_file_wipe_detail::open_file(anchored_path, anchored),
        "parent-directory substitution case should open the original file before replacement");
    std::error_code rename_error;
    fs::rename(ancestor_dir, displaced_dir, rename_error);
    if (rename_error) {
#if defined(_WIN32)
        expect(rename_error == std::errc::permission_denied,
            "Windows may deny renaming a directory with an open child file: " + rename_error.message());
        expect(read_text(anchored_path) == "ORIGINAL-ANCHORED" &&
                   read_text(external_victim) == "EXTERNAL-MUST-SURVIVE",
            "a denied parent-directory substitution must preserve the original and external files");
#else
        expect(false, "parent-directory substitution should rename the open directory: " + rename_error.message());
#endif
    } else {
        fs::create_directory_symlink(external_dir, ancestor_dir, link_error);
        if (!link_error) {
#if defined(_WIN32)
            expect(!copperfin::security::secure_file_wipe_detail::wipe_open_file(anchored),
                "wiping must fail closed when the original pathname resolves to a different file");
            expect(read_text(external_victim) == "EXTERNAL-MUST-SURVIVE",
                "replacing a parent directory with a symlink must not redirect wiping to an external victim");
            expect(read_text(displaced_dir / "preimage") == "ORIGINAL-ANCHORED",
                "a substituted pathname must not wipe the displaced original file through the wrong path");
#else
            expect(copperfin::security::secure_file_wipe_detail::wipe_open_file(anchored),
                "wiping should remain anchored to the preflight directory handle after pathname replacement");
            expect(read_text(external_victim) == "EXTERNAL-MUST-SURVIVE",
                "replacing a parent directory with a symlink must not redirect wiping to an external victim");
            expect(read_text(displaced_dir / "preimage") == std::string(17, '\0'),
                "anchored wiping should affect only the exact preflight file object");
#endif
        } else {
            expect(read_text(displaced_dir / "preimage") == "ORIGINAL-ANCHORED" &&
                       read_text(external_victim) == "EXTERNAL-MUST-SURVIVE",
                "when directory symlinks are unavailable, both files must remain unchanged");
        }
    }

    const fs::path regular_file = dir / "single-link-preimage";
    write_text(regular_file, "WIPE-ME");
    expect(copperfin::security::secure_wipe_file(regular_file), "single-link regular file should wipe successfully");
    expect(read_text(regular_file) == std::string("\0\0\0\0\0\0\0", 7),
        "successful secure_wipe_file should zero the original file bytes");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// A memo pointer may be wider than four bytes (M(10) fixtures exist); the shared-block check must
// see it, or replacing another field could scrub a block the wider field still references.
void test_a_block_referenced_by_a_wide_pointer_is_not_scrubbed() {
    const fs::path dir = fresh_dir("wide_pointer");
    const std::string path = (dir / "wide.dbf").string();
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
        {.name = "WIDE", .type = 'M', .length = 10U},
        {.name = "NARROW", .type = 'M', .length = 4U, .nullable = true},
    };
    const auto created = copperfin::vfp::create_dbf_table_file(path, fields, {{"wide-payload-kept", "narrow-payload-gone"}});
    expect(created.ok, "wide pointer: fixture should be created: " + created.error);
    std::string dbf = slurp(dir / "wide.dbf");
    const std::size_t header_length = le_u16(dbf, 8U);
    const std::size_t wide_offset = header_length + 1U;
    const std::size_t narrow_offset = header_length + 1U + 10U;
    for (std::size_t index = 0U; index < 4U; ++index) {
        dbf[narrow_offset + index] = dbf[wide_offset + index];   // NARROW now shares WIDE's block
    }
    {
        std::ofstream file(path, std::ios::binary | std::ios::trunc);
        file.write(dbf.data(), static_cast<std::streamsize>(dbf.size()));
    }
    const auto nulled = copperfin::vfp::replace_record_field_value(path, 0U, "NARROW", "", false, true);
    expect(nulled.ok, "wide pointer: nulling NARROW should succeed: " + nulled.error);
    expect(contains(slurp(dir / "wide.fpt"), "wide-payload-kept"),
        "wide pointer: a block still referenced by an M(10) field must not be scrubbed");
    std::error_code ignored;
    fs::remove_all(dir, ignored);
}

// The scrub trusts nothing in the FPT block header: an inflated length must not let it zero the
// neighbouring blocks, including the one just written for the replacement.
void test_an_inflated_fpt_block_length_does_not_reach_other_blocks() {
    for (const bool past_end : {false, true}) {
        const fs::path dir = fresh_dir(past_end ? "inflated_past_end" : "inflated_in_file");
        const std::string path = (dir / "two.dbf").string();
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields = {
            {.name = "NOTE", .type = 'M', .length = 4U, .nullable = true},
        };
        const auto created = copperfin::vfp::create_dbf_table_file(path, fields, {{"first-payload-text"}, {"second-payload-kept"}});
        expect(created.ok, "inflated length: fixture should be created: " + created.error);
        const std::string dbf = slurp(dir / "two.dbf");
        const std::size_t header_length = le_u16(dbf, 8U);
        const std::size_t record_length = le_u16(dbf, 10U);
        const auto block_of = [&](std::size_t record) {
            const std::size_t at = header_length + record * record_length + 1U;
            return static_cast<std::size_t>(static_cast<unsigned char>(dbf[at])) |
                   (static_cast<std::size_t>(static_cast<unsigned char>(dbf[at + 1U])) << 8U);
        };
        std::string fpt = slurp(dir / "two.fpt");
        const std::size_t block_size = (static_cast<unsigned char>(fpt[6]) << 8U) | static_cast<unsigned char>(fpt[7]);
        const std::size_t first_offset = block_of(0U) * block_size;
        // Claim a payload far longer than the real one: either running past the end of the file, or
        // just long enough to cover the next block.
        const std::uint32_t claimed = past_end ? 0x00FFFFFFU : static_cast<std::uint32_t>(block_size + 100U);
        fpt[first_offset + 4U] = static_cast<char>((claimed >> 24U) & 0xFFU);
        fpt[first_offset + 5U] = static_cast<char>((claimed >> 16U) & 0xFFU);
        fpt[first_offset + 6U] = static_cast<char>((claimed >> 8U) & 0xFFU);
        fpt[first_offset + 7U] = static_cast<char>(claimed & 0xFFU);
        {
            std::ofstream file(dir / "two.fpt", std::ios::binary | std::ios::trunc);
            file.write(fpt.data(), static_cast<std::streamsize>(fpt.size()));
        }
        const auto nulled = copperfin::vfp::replace_record_field_value(path, 0U, "NOTE", "", false, true);
        expect(nulled.ok, "inflated length: nulling should succeed: " + nulled.error);
        const std::string after = slurp(dir / "two.fpt");
        const std::string label = std::string("inflated length (") + (past_end ? "past the end" : "into the next block") + "): ";
        expect(contains(after, "second-payload-kept"), label + "the neighbouring block must survive an untrusted length");
        std::error_code ignored;
        fs::remove_all(dir, ignored);
    }
}

void test_secure_clear_zero_fills_buffers() {
    std::vector<std::uint8_t> bytes(64U, 0xAAU);
    copperfin::security::secure_clear(bytes);
    bool all_zero = true;
    for (const volatile std::uint8_t &byte : bytes) {
        all_zero = all_zero && byte == 0U;
    }
    expect(all_zero, "secure_clear(vector) must zero every byte");
    expect(bytes.size() == 64U, "secure_clear must not change the buffer size");

    std::string text(32U, 'x');
    copperfin::security::secure_clear(text);
    expect(text == std::string(32U, '\0'), "secure_clear(string) must zero every character");

    std::vector<std::uint8_t> guarded(16U, 0x5AU);
    std::vector<std::uint8_t> inactive(16U, 0x5AU);
    {
        copperfin::security::SecureClearGuard active_guard;
        active_guard.add(guarded);
        copperfin::security::SecureClearGuard inactive_guard;
        inactive_guard.set_active(false);
        inactive_guard.add(inactive);
        expect(guarded[0] == 0x5AU, "a guard must not clear before it leaves scope");
    }
    expect(guarded == std::vector<std::uint8_t>(16U, 0U), "a guard must wipe its buffers when it leaves scope");
    expect(inactive == std::vector<std::uint8_t>(16U, 0x5AU), "an inactive guard must leave its buffers alone");

    copperfin::security::secure_clear(nullptr, 8U);   // must not crash
    copperfin::security::secure_clear(bytes.data(), 0U);
}

}  // namespace

int main() {
    // The scrub switch is read from the environment; a value inherited from the caller (for example
    // COPPERFIN_DBF_MEMO_SCRUB=off) must not change the default-behavior cases below. The variable is
    // cleared for the whole run and the caller's value is restored on exit.
    copperfin::test_support::ScopedEnvironmentValue isolated_scrub_setting("COPPERFIN_DBF_MEMO_SCRUB");
    test_writer_nullflags_capacity_boundary();
    test_ordinary_overlapping_field_layout_fails_closed();
    test_ordinary_field_width_and_record_bounds_fail_closed();
    test_mutation_rejects_unterminated_header_without_scanning_record_bytes();
    test_ordinary_field_cannot_claim_deletion_marker();
    test_nullflags_bitmap_width_and_record_bounds_fail_closed();
    test_mutations_reject_missing_or_short_nullflags_bitmap_before_writing();
    test_nullflags_duplicate_and_overlapping_descriptors_fail_closed();
    test_null_blanks_the_dbf_slot_for_every_field_type();
    test_assigning_a_value_after_null_clears_the_flag();
    test_null_memo_scrubs_the_superseded_block();
    test_overwriting_a_memo_scrubs_the_old_block();
    test_additive_memo_append_scrubs_the_superseded_block();
    test_a_shared_memo_block_is_not_scrubbed();
    test_memo_scrub_can_be_disabled_by_environment();
    test_null_blanks_inline_storage_for_every_inline_type();
    test_null_reclaims_the_fpt_block_of_general_picture_and_blob_fields();
    test_replacing_a_blob_pointer_reclaims_the_old_block();
    test_buffered_null_keeps_commit_and_revert_semantics();
    test_command_undo_backups_do_not_keep_the_superseded_value();
    test_transaction_backups_do_not_keep_the_superseded_value();
    test_secure_remove_tree_deletes_files_and_never_follows_symlinks();
    test_transaction_and_command_undo_retire_journal_on_hardlink_rejection();
    test_transaction_cleanup_failure_cannot_replay_wiped_preimage();
    test_transaction_rollback_cleanup_keeps_resolved_marker_authoritative();
    test_command_undo_cleanup_repairs_resolved_marker();
    test_transaction_retirement_failure_does_not_replay_resolved_journal();
    test_transaction_rollback_backup_failure_blocks_until_recovery_can_resume();
    test_malformed_resolved_marker_preserves_transaction_recovery_journal();
    test_transaction_writable_backup_from_read_only_companion();
    test_transaction_rollback_restores_read_only_companion_and_allows_later_writes();
    test_transaction_symlink_write_fails_closed_without_partial_changes();
    test_a_block_referenced_by_a_wide_pointer_is_not_scrubbed();
    test_an_inflated_fpt_block_length_does_not_reach_other_blocks();
    test_secure_clear_zero_fills_buffers();
    if (const int failures = test_failures(); failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    return 0;
}
