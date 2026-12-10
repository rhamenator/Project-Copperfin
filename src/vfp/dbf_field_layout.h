// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace copperfin::vfp::detail {

struct DbfFieldLayoutOverlap {
    std::size_t first_field_index = 0U;
    std::size_t second_field_index = 0U;
    std::uint64_t first_byte = 0U;
    std::uint64_t end_byte_exclusive = 0U;
};

enum class DbfFieldBoundsViolationKind {
    zero_width,
    outside_record
};

struct DbfFieldBoundsViolation {
    std::size_t field_index = 0U;
    std::uint64_t first_byte = 0U;
    std::uint64_t end_byte_exclusive = 0U;
    DbfFieldBoundsViolationKind kind = DbfFieldBoundsViolationKind::outside_record;
};

// Each physical record consists of the deletion marker and the bytes owned
// by its descriptors. Legacy families normalize their descriptor offsets
// before calling this helper; VFP descriptors already carry physical offsets.
// The separate bounds/overlap checks diagnose misplaced ranges.
template <typename FieldDescriptor>
std::uint64_t descriptor_derived_dbf_record_length(
    const std::vector<FieldDescriptor>& fields) {
    std::uint64_t length = 1U;
    for (const auto& field : fields) {
        length += field.length;
    }
    return length;
}

// A DBF descriptor must claim at least one byte and its complete range must
// fit inside the declared record. Widen before adding so malformed offsets
// cannot wrap around the descriptor's storage type.
template <typename FieldDescriptor>
std::vector<DbfFieldBoundsViolation> find_dbf_field_bounds_violations(
    const std::vector<FieldDescriptor>& fields,
    std::uint64_t record_length) {
    std::vector<DbfFieldBoundsViolation> violations;
    for (std::size_t index = 0U; index < fields.size(); ++index) {
        const std::uint64_t first_byte = fields[index].offset;
        const std::uint64_t length = fields[index].length;
        const std::uint64_t end_byte_exclusive = first_byte + length;
        if (length == 0U) {
            violations.push_back(DbfFieldBoundsViolation{
                .field_index = index,
                .first_byte = first_byte,
                .end_byte_exclusive = end_byte_exclusive,
                .kind = DbfFieldBoundsViolationKind::zero_width
            });
            continue;
        }
        if (first_byte > record_length || length > record_length - first_byte) {
            violations.push_back(DbfFieldBoundsViolation{
                .field_index = index,
                .first_byte = first_byte,
                .end_byte_exclusive = end_byte_exclusive,
                .kind = DbfFieldBoundsViolationKind::outside_record
            });
        }
    }
    return violations;
}

// A descriptor at offset zero claims the record's deletion marker. Keep this
// check beside the overlap calculation so parsing, inspection, and mutation
// admission can share the same structural rule.
template <typename FieldDescriptor>
std::vector<std::size_t> find_dbf_fields_claiming_deletion_marker(
    const std::vector<FieldDescriptor>& fields) {
    std::vector<std::size_t> conflicts;
    for (std::size_t index = 0U; index < fields.size(); ++index) {
        if (fields[index].offset == 0U) {
            conflicts.push_back(index);
        }
    }
    return conflicts;
}

// Return the first pair of non-empty descriptor ranges that claim the same
// record byte. Keep this small structural primitive shared by inspection,
// parsing, and mutation admission; callers own family-specific diagnostics
// and validation for bounds, deletion-byte ownership, and hidden fields.
template <typename FieldDescriptor>
std::optional<DbfFieldLayoutOverlap> find_dbf_field_layout_overlap(
    const std::vector<FieldDescriptor>& fields) {
    std::vector<std::size_t> order;
    order.reserve(fields.size());
    for (std::size_t index = 0U; index < fields.size(); ++index) {
        if (fields[index].length != 0U) {
            order.push_back(index);
        }
    }
    std::sort(order.begin(), order.end(), [&fields](std::size_t left, std::size_t right) {
        if (fields[left].offset != fields[right].offset) {
            return fields[left].offset < fields[right].offset;
        }
        return left < right;
    });

    for (std::size_t sorted_left = 0U; sorted_left < order.size(); ++sorted_left) {
        const std::size_t left_index = order[sorted_left];
        const std::uint64_t left_start = fields[left_index].offset;
        const std::uint64_t left_end = left_start + fields[left_index].length;
        for (std::size_t sorted_right = sorted_left + 1U; sorted_right < order.size(); ++sorted_right) {
            const std::size_t right_index = order[sorted_right];
            const std::uint64_t right_start = fields[right_index].offset;
            if (right_start >= left_end) {
                break;
            }
            const std::uint64_t right_end = right_start + fields[right_index].length;
            const std::uint64_t overlap_start = std::max(left_start, right_start);
            const std::uint64_t overlap_end = std::min(left_end, right_end);
            if (overlap_start < overlap_end) {
                return DbfFieldLayoutOverlap{
                    .first_field_index = left_index,
                    .second_field_index = right_index,
                    .first_byte = overlap_start,
                    .end_byte_exclusive = overlap_end
                };
            }
        }
    }
    return std::nullopt;
}

}  // namespace copperfin::vfp::detail
