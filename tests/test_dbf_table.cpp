// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/localization/localization.h"
#include "copperfin/vfp/asset_inspector.h"
#include "copperfin/vfp/dbf_import.h"
#include "copperfin/vfp/dbf_table.h"
#include "copperfin/vfp/xbase_relation_inference.h"
#include "test_dbf_table_support.h"
#include "test_environment_support.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#if defined(_WIN32)
#include <process.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#define _getpid getpid
#endif
#include <locale>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace copperfin::test_dbf_table {

int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
        ++failures;
    }
}

}  // namespace copperfin::test_dbf_table

namespace {

using copperfin::test_support::ScopedEnvironmentValue;
using copperfin::test_dbf_table::expect;
using copperfin::test_dbf_table::failures;
using copperfin::test_dbf_table::read_be_u16;
using copperfin::test_dbf_table::read_binary_file;
using copperfin::test_dbf_table::replace_memo_block_payload;
using copperfin::test_dbf_table::write_ascii;
using copperfin::test_dbf_table::write_be_u16;
using copperfin::test_dbf_table::write_be_u32;
using copperfin::test_dbf_table::write_binary_file;
using copperfin::test_dbf_table::write_field_descriptor;
using copperfin::test_dbf_table::write_le_u16;
using copperfin::test_dbf_table::write_le_u32;

class comma_decimal_numpunct final : public std::numpunct<char> {
protected:
    char do_decimal_point() const override { return ','; }
    char do_thousands_sep() const override { return '.'; }
    std::string do_grouping() const override { return "\3"; }
};

class scoped_global_locale {
public:
    explicit scoped_global_locale(const std::locale& replacement)
        : previous_(std::locale::global(replacement)) {}

    ~scoped_global_locale() { std::locale::global(previous_); }

    scoped_global_locale(const scoped_global_locale&) = delete;
    scoped_global_locale& operator=(const scoped_global_locale&) = delete;

private:
    std::locale previous_;
};

std::size_t count_missing_locale_keys(
    const copperfin::localization::LocalizedCatalog& catalog,
    std::string_view locale,
    const std::vector<std::string_view>& keys) {
    const auto locale_entries = catalog.catalogs.find(std::string(locale));
    if (locale_entries == catalog.catalogs.end()) {
        return keys.size();
    }

    std::size_t missing = 0U;
    for (const auto key : keys) {
        if (locale_entries->second.find(std::string(key)) == locale_entries->second.end()) {
            ++missing;
        }
    }
    return missing;
}

void clear_dbf_last_update_date(const std::filesystem::path& path) {
    std::vector<std::uint8_t> bytes = read_binary_file(path);
    expect(bytes.size() >= 4U, "DBF date-stamping fixture should contain a complete header");
    if (bytes.size() >= 4U) {
        bytes[1U] = 0U;
        bytes[2U] = 0U;
        bytes[3U] = 0U;
        expect(write_binary_file(path, bytes), "DBF date-stamping fixture should be writable");
    }
}

std::filesystem::path legacy_dbase_fixture_path(const std::string& name) {
    return std::filesystem::path(__FILE__).parent_path() /
           "fixtures" / "legacy-dbase-infused" / name;
}

void test_parse_real_dbase_family_fixtures() {
    const auto dbase_iii = copperfin::vfp::parse_dbf_table_from_file(
        legacy_dbase_fixture_path("dbase_03.dbf").string(), 14U);
    expect(dbase_iii.ok, "dBASE III fixture should parse");
    expect(dbase_iii.table.header.format_family() == copperfin::vfp::DbfFormatFamily::dbase,
        "dBASE III fixture should retain dbase family classification");
    expect(dbase_iii.table.records.size() == 14U,
        "dBASE III fixture should expose every declared record");
    expect(dbase_iii.table.fields.size() == 31U,
        "dBASE III fixture should expose its complete descriptor array");
    expect(!dbase_iii.table.records.empty() &&
               dbase_iii.table.records.front().values.size() == dbase_iii.table.fields.size(),
        "dBASE III fields should use their packed physical record offsets");

    const auto dbase_iii_memo = copperfin::vfp::parse_dbf_table_from_file(
        legacy_dbase_fixture_path("dbase_83.dbf").string(), 1U);
    expect(dbase_iii_memo.ok, "dBASE III DBT fixture should parse");
    expect(!dbase_iii_memo.table.records.empty() &&
               dbase_iii_memo.table.records.front().values.size() == 15U,
        "dBASE III DBT fixture should expose every field");
    if (!dbase_iii_memo.table.records.empty() &&
        dbase_iii_memo.table.records.front().values.size() == 15U) {
        const auto& first = dbase_iii_memo.table.records.front().values;
        expect(first[6U].display_value == "Assorted Petits Fours",
            "dBASE III fixture should decode packed character fields");
        expect(first[11U].display_value.starts_with("Our Original assortment"),
            "dBASE III DBT memo should stop at its legacy terminator");
    }

    const auto dbase_iv_memo = copperfin::vfp::parse_dbf_table_from_file(
        legacy_dbase_fixture_path("dbase_8b.dbf").string(), 1U);
    expect(dbase_iv_memo.ok, "dBASE IV DBT fixture should parse");
    expect(!dbase_iv_memo.table.records.empty() &&
               dbase_iv_memo.table.records.front().values.size() == 6U,
        "dBASE IV fixture should expose every field");
    if (!dbase_iv_memo.table.records.empty() &&
        dbase_iv_memo.table.records.front().values.size() == 6U) {
        const auto& first = dbase_iv_memo.table.records.front().values;
        expect(first[0U].display_value == "One",
            "dBASE IV fixture should decode packed character fields");
        expect(first[5U].display_value.starts_with("First memo"),
            "dBASE IV DBT memo should use its little-endian payload length");
    }

    const auto dbase_level_7 = copperfin::vfp::parse_dbf_table_from_file(
        legacy_dbase_fixture_path("dbase_8c.dbf").string(), 10U);
    expect(dbase_level_7.ok, "dBASE Level 7 SQL-flag fixture should parse");
    expect(dbase_level_7.table.records.size() == 10U,
        "dBASE Level 7 fixture should expose every declared record");
    expect(dbase_level_7.table.header.has_memo_file() &&
               dbase_level_7.table.header.version_description() == "dBASE Level 7 with memo",
        "dBASE Level 7 memo-flag fixture should report its DBT-capable header precisely");
    expect(dbase_level_7.table.fields.size() == 6U,
        "dBASE Level 7 fixture should parse its 48-byte descriptors");
    if (dbase_level_7.table.fields.size() == 6U) {
        expect(dbase_level_7.table.fields.front().name == "ID" &&
                   dbase_level_7.table.fields.front().type == '+',
            "dBASE Level 7 fixture should retain its extended descriptor layout");
    }
    if (!dbase_level_7.table.records.empty() &&
        !dbase_level_7.table.records.front().values.empty()) {
        expect(dbase_level_7.table.records.front().values.front().display_value == "1",
            "dBASE Level 7 autoincrement fields should decode as signed integers");
    }
}

void test_clipper_default_dbf_dbt_format_reads_through_existing_dbase_iii_path() {
    // Clipper's default (non-DBFCDX) RDD writes DBF/DBT tables that are
    // byte-for-byte compatible with dBASE III PLUS's version 0x83
    // (has-memo) layout: same 32-byte field descriptors and packed
    // physical offsets, same 512-byte DBT blocks with a 4-byte
    // next-available-block header field, and the same 0x1A 0x1A memo
    // terminator convention (no length-prefixed blocks, unlike VFP's
    // FPT). This is corroborated by public Clipper/xBase format
    // documentation (manmrk.net's Xbase DBT reference, Alaska Software's
    // Xbase++ DBFDBE specification, which documents its own DBFDBE driver
    // as writing "the Clipper compatible memo file format (DBT)").
    // No new table/memo reader code is required for #5484's DBF/DBT
    // scope: the existing dBASE III-family reader (see #5482) already
    // covers it, so this fixture round-trip is the regression coverage
    // for that acceptance criterion.
    const auto clipper_compatible = copperfin::vfp::parse_dbf_table_from_file(
        legacy_dbase_fixture_path("dbase_83.dbf").string(), 1U);
    expect(clipper_compatible.ok, "Clipper-compatible dBASE III DBT fixture should parse");
    expect(
        clipper_compatible.table.header.format_family() == copperfin::vfp::DbfFormatFamily::dbase,
        "Clipper-compatible dBASE III fixture should retain dbase family classification");
    if (!clipper_compatible.table.records.empty() &&
        clipper_compatible.table.records.front().values.size() == 15U) {
        expect(
            clipper_compatible.table.records.front().values[11U].display_value.starts_with(
                "Our Original assortment"),
            "Clipper-compatible DBT memo should stop at its 0x1A 0x1A terminator");
    }
}

std::filesystem::path legacy_foxpro_fixture_path(const std::string& name) {
    return std::filesystem::path(__FILE__).parent_path() /
           "fixtures" / "legacy-foxpro-infused" / name;
}

void test_parse_real_foxbase_foxpro_family_fixtures() {
    const auto foxbase = copperfin::vfp::parse_dbf_table_from_file(
        legacy_foxpro_fixture_path("dbase_02.dbf").string(), 3U);
    expect(foxbase.ok, "FoxBASE fixture should parse");
    expect(foxbase.table.header.format_family() == copperfin::vfp::DbfFormatFamily::foxbase,
        "FoxBASE fixture should retain foxbase family classification");
    expect(!foxbase.table.header.has_memo_file(),
        "FoxBASE tables never carry a memo file");
    expect(foxbase.table.records.size() == 3U,
        "FoxBASE fixture should expose the requested records");
    expect(foxbase.table.fields.size() == 14U,
        "FoxBASE fixture should expose its complete descriptor array");
    if (foxbase.table.fields.size() == 14U) {
        expect(foxbase.table.fields[0U].decimal_count == 0U,
            "FoxBASE whole-valued numeric fields report zero decimals");
        expect(foxbase.table.fields[12U].name == "PAYRATE" &&
                   foxbase.table.fields[12U].decimal_count == 3U,
            "FoxBASE's on-disk decimal-count byte (descriptor offset 15) should be read, not assumed zero");
    }
    if (!foxbase.table.records.empty() && foxbase.table.records.front().values.size() == 14U) {
        const auto& first = foxbase.table.records.front().values;
        expect(first[0U].display_value == "2",
            "FoxBASE fixture should decode numeric fields");
        expect(first[1U].display_value == "Stegman",
            "FoxBASE fixture should decode packed character fields");
        expect(first[12U].display_value == "6.000",
            "FoxBASE fixture should use its sequential physical field offsets");
    }

    const auto foxpro_memo = copperfin::vfp::parse_dbf_table_from_file(
        legacy_foxpro_fixture_path("dbase_f5.dbf").string(), 2U);
    expect(foxpro_memo.ok, "FoxPro FPT fixture should parse");
    expect(foxpro_memo.table.header.format_family() == copperfin::vfp::DbfFormatFamily::foxpro,
        "FoxPro fixture should retain foxpro family classification");
    expect(foxpro_memo.table.records.size() == 2U,
        "FoxPro fixture should expose the requested records");
    if (foxpro_memo.table.records.size() == 2U &&
        foxpro_memo.table.records[1U].values.size() == 59U) {
        const auto& memo_value = foxpro_memo.table.records[1U].values[57U];
        expect(memo_value.field_name == "OBSE", "FoxPro memo field index should match the declared schema");
        expect(memo_value.memo_block_number == 8U,
            "FoxPro memo pointers are ASCII decimal text, not a little-endian binary block number");
        expect(memo_value.display_value.starts_with("El meu pare."),
            "FoxPro memo blocks should decode using VFP's length-prefixed block layout");
    }
}

void test_foxbase_header_date_bytes_and_0xfb_classification() {
    // #5518 review: FoxBASE's 8-byte header stores month/day/year (in that
    // order) at bytes 3-5, not reserved padding. The bundled dbase_02.dbf
    // fixture happens to have an all-zero (never-stamped) date, so verify
    // the byte mapping with a synthetic header instead.
    std::vector<std::uint8_t> foxbase_header(32U, 0U);
    foxbase_header[0] = 0x02U;
    write_le_u16(foxbase_header, 1U, 1U);
    foxbase_header[3] = 6U;
    foxbase_header[4] = 15U;
    foxbase_header[5] = 91U;
    write_le_u16(foxbase_header, 6U, 10U);
    const auto foxbase_result = copperfin::vfp::parse_dbf_header(foxbase_header);
    expect(foxbase_result.ok, "synthetic FoxBASE header should parse");
    expect(foxbase_result.header.last_update_iso8601() == "1991-06-15",
        "FoxBASE last-update bytes 3-5 should decode as month/day/year");
}

void test_foxbase_memo_block_size_probe_does_not_misread_descriptors() {
    // #5518 review: read_memo_field_block_size() scans descriptors using
    // the VFP-only 32-byte-starting-at-offset-32 layout. For a FoxBASE
    // table (8-byte header, 16-byte descriptors), that scan lands inside
    // unrelated descriptor bytes; it must bail out instead of
    // misinterpreting them as a memo field and probing a stray sidecar.
    const auto block_size = copperfin::vfp::read_memo_field_block_size(
        legacy_foxpro_fixture_path("dbase_02.dbf").string());
    expect(!block_size.has_value(),
        "FoxBASE tables should never report a memo block size");
}

void test_foxbase_foxpro_tables_reject_mutation_without_touching_source_bytes() {
    for (const char* fixture : {"dbase_02.dbf", "dbase_f5.dbf"}) {
        const std::filesystem::path table_path = legacy_foxpro_fixture_path(fixture);
        const std::vector<std::uint8_t> original_bytes = read_binary_file(table_path);
        expect(!original_bytes.empty(), "FoxBASE/FoxPro mutation safety fixture should be readable");

        const auto result = copperfin::vfp::replace_record_field_value(
            table_path.string(), 0U, "LAST", "must not be written");
        expect(!result.ok, "FoxBASE/FoxPro tables should reject VFP mutation requests");
        expect(!result.error.empty(),
            "FoxBASE/FoxPro mutation rejection should explain the read-only boundary");
        expect(read_binary_file(table_path) == original_bytes,
            "rejecting a FoxBASE/FoxPro mutation must preserve every source byte");
    }
}

void test_foxbase_foxpro_layouts_fail_closed_when_truncated() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_foxpro_truncation_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path malformed_foxbase_path = temp_dir / "foxbase_missing_terminator.dbf";
    std::vector<std::uint8_t> foxbase_bytes = read_binary_file(legacy_foxpro_fixture_path("dbase_02.dbf"));
    constexpr std::size_t foxbase_descriptor_size = 16U;
    constexpr std::size_t foxbase_field_count = 14U;
    constexpr std::size_t foxbase_terminator_offset = 8U + (foxbase_field_count * foxbase_descriptor_size);
    expect(foxbase_bytes.size() > foxbase_terminator_offset,
        "FoxBASE truncation fixture should contain its descriptor terminator");
    if (foxbase_bytes.size() > foxbase_terminator_offset) {
        foxbase_bytes[foxbase_terminator_offset] = 0U;
        expect(write_binary_file(malformed_foxbase_path, foxbase_bytes),
            "FoxBASE malformed table fixture should be writable");
        const auto malformed_foxbase = copperfin::vfp::parse_dbf_table_from_file(
            malformed_foxbase_path.string(), 1U);
        expect(!malformed_foxbase.ok,
            "FoxBASE reader should reject a missing descriptor terminator");
    }

    const fs::path malformed_foxpro_path = temp_dir / "foxpro_field_offset_exceeds_record.dbf";
    std::vector<std::uint8_t> foxpro_bytes = read_binary_file(legacy_foxpro_fixture_path("dbase_f5.dbf"));
    constexpr std::size_t first_field_descriptor_offset_field = 32U + 12U;
    expect(foxpro_bytes.size() > first_field_descriptor_offset_field + 4U,
        "FoxPro truncation fixture should contain its first field descriptor");
    if (foxpro_bytes.size() > first_field_descriptor_offset_field + 4U) {
        // FoxPro descriptors store their on-disk physical field offset the
        // same way VFP does; corrupting it past the record length must be
        // rejected rather than silently read out of bounds.
        write_le_u32(foxpro_bytes, first_field_descriptor_offset_field, 0xFFFFFFFFU);
        expect(write_binary_file(malformed_foxpro_path, foxpro_bytes),
            "FoxPro malformed table fixture should be writable");
        const auto malformed_foxpro = copperfin::vfp::parse_dbf_table_from_file(
            malformed_foxpro_path.string(), 1U);
        expect(!malformed_foxpro.ok,
            "FoxPro reader should reject a field offset that exceeds the declared record length");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_dbase_legacy_layouts_fail_closed_when_truncated() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_truncation_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path malformed_table_path = temp_dir / "missing_terminator.dbf";
    std::vector<std::uint8_t> table_bytes = read_binary_file(legacy_dbase_fixture_path("dbase_8c.dbf"));
    constexpr std::size_t level_7_descriptor_terminator_offset = 68U + (6U * 48U);
    expect(table_bytes.size() > level_7_descriptor_terminator_offset,
        "dBASE Level 7 truncation fixture should contain its descriptor terminator");
    if (table_bytes.size() > level_7_descriptor_terminator_offset) {
        table_bytes[level_7_descriptor_terminator_offset] = 0U;
        expect(write_binary_file(malformed_table_path, table_bytes),
            "dBASE Level 7 malformed table fixture should be writable");
        const auto malformed_table = copperfin::vfp::parse_dbf_table_from_file(
            malformed_table_path.string(), 1U);
        expect(!malformed_table.ok,
            "dBASE Level 7 reader should reject a missing descriptor terminator");
    }

    const fs::path malformed_memo_path = temp_dir / "memo_missing_terminator.dbt";
    std::vector<std::uint8_t> memo_bytes = read_binary_file(legacy_dbase_fixture_path("dbase_83.dbt"));
    constexpr std::array<std::uint8_t, 2U> dbase_iii_memo_terminator = {0x1AU, 0x1AU};
    const auto first_terminator = std::search(
        memo_bytes.begin(), memo_bytes.end(),
        dbase_iii_memo_terminator.begin(), dbase_iii_memo_terminator.end());
    // The reader must not consume a later memo block when the requested dBASE
    // III memo is missing its documented terminator.
    if (first_terminator != memo_bytes.end()) {
        std::fill(first_terminator, first_terminator + dbase_iii_memo_terminator.size(), 0U);
        expect(write_binary_file(malformed_memo_path, memo_bytes),
            "dBASE III malformed memo fixture should be writable");
        const auto malformed_memo = copperfin::vfp::parse_dbf_table_from_file(
            legacy_dbase_fixture_path("dbase_83.dbf").string(),
            2U,
            malformed_memo_path.string());
        expect(malformed_memo.ok && malformed_memo.table.records.size() >= 2U &&
                   malformed_memo.table.records.front().values.size() > 11U &&
                   malformed_memo.table.records.front().values[11U].display_value == "<memo block 1>",
            "dBASE III reader should fail closed to a memo-block placeholder when a later memo still has a terminator");
        expect(malformed_memo.ok && malformed_memo.table.records.size() >= 2U &&
                   malformed_memo.table.records[1U].values.size() > 11U &&
                   malformed_memo.table.records[1U].values[11U].display_value.starts_with("Gift wrap"),
            "dBASE III reader should keep later memo blocks readable after a prior unterminated memo");
    }

    const fs::path resized_memo_path = temp_dir / "memo_blocksize_1024.dbt";
    memo_bytes = read_binary_file(legacy_dbase_fixture_path("dbase_8b.dbt"));
    constexpr std::uint16_t nondefault_dbase_iv_block_size = 1024U;
    expect(memo_bytes.size() >= 512U, "dBASE IV block-size fixture should contain a complete header block");
    if (memo_bytes.size() >= 512U) {
        std::vector<std::uint8_t> resized_memo_bytes(nondefault_dbase_iv_block_size, 0U);
        std::copy_n(memo_bytes.begin(), 512U, resized_memo_bytes.begin());
        resized_memo_bytes.insert(resized_memo_bytes.end(), memo_bytes.begin() + 512, memo_bytes.end());
        write_le_u16(resized_memo_bytes, 20U, nondefault_dbase_iv_block_size);
        expect(write_binary_file(resized_memo_path, resized_memo_bytes),
            "dBASE IV non-default block-size fixture should be writable");
        const auto resized_memo = copperfin::vfp::parse_dbf_table_from_file(
            legacy_dbase_fixture_path("dbase_8b.dbf").string(),
            1U,
            resized_memo_path.string());
        expect(resized_memo.ok && !resized_memo.table.records.empty() &&
                   resized_memo.table.records.front().values.size() > 5U &&
                   resized_memo.table.records.front().values[5U].display_value.starts_with("First memo"),
            "dBASE IV reader should honor the DBT header block size");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_dbase_tables_reject_mutation_without_touching_source_bytes() {
    const std::filesystem::path table_path = legacy_dbase_fixture_path("dbase_03.dbf");
    const std::vector<std::uint8_t> original_bytes = read_binary_file(table_path);
    expect(!original_bytes.empty(), "dBASE mutation safety fixture should be readable");

    const auto result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "DESC", "must not be written");
    expect(!result.ok, "dBASE tables should reject VFP mutation requests");
    expect(!result.error.empty(), "dBASE mutation rejection should explain the read-only boundary");
    expect(read_binary_file(table_path) == original_bytes,
        "rejecting a dBASE mutation must preserve every source byte");
}

void expect_dbf_last_update_date(const std::filesystem::path& path, const std::string& label) {
    const auto result = copperfin::vfp::parse_dbf_header_from_file(path.string());
    expect(result.ok, label + " should leave a readable DBF header");
    if (result.ok) {
        expect(result.header.last_update_year != 0U &&
                   result.header.last_update_month >= 1U && result.header.last_update_month <= 12U &&
                   result.header.last_update_day >= 1U && result.header.last_update_day <= 31U,
               label + " should stamp a valid DBF last-update header date");
    }
}

void test_stamp_dbf_last_update_date_writes_real_dbase_two_digit_year_convention() {
    // #5527: the writer must stamp the genuine two-digit calendar year
    // (year % 100) -- the convention real dBASE-family products (e.g.
    // real FoxBASE+ 2.10) actually use on disk -- not the raw
    // years-since-1900 value this function wrote before #5527, which
    // would produce a byte (e.g. 126 for 2026) no real xBase-family
    // product would ever write for a post-1999 date. This is checked
    // against the real wall-clock date at test-run time (a legitimate
    // round-trip self-consistency check, not a hardcoded future-decaying
    // assertion): the resulting byte must always be < 100, and reading
    // it back through last_update_iso8601() must reproduce today's real
    // year exactly.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_last_update_convention_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);
    const fs::path table_path = temp_dir / "stamped.dbf";

    // #5527 review (Copilot): captured before creating the table, not
    // after, so a year rollover (midnight on Jan 1) landing between the
    // writer's own std::time() call and this test's expectation can never
    // make the two disagree -- both are now anchored to the same "no
    // later than table creation" instant.
    const std::time_t before_creation = std::time(nullptr);
    std::tm local_time{};
#if defined(_WIN32)
    localtime_s(&local_time, &before_creation);
#else
    localtime_r(&before_creation, &local_time);
#endif
    std::ostringstream expected_year;
    expected_year.imbue(std::locale::classic());
    expected_year << (local_time.tm_year + 1900);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "ID", .type = 'N', .length = 5U, .decimal_count = 0U},
    };
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        copperfin::test_support::path_to_utf8_string(table_path), fields, {{"1"}});
    expect(create_result.ok, "#5527: the last-update-convention test fixture should be created");

    const auto parse_result = copperfin::vfp::parse_dbf_header_from_file(
        copperfin::test_support::path_to_utf8_string(table_path));
    expect(parse_result.ok, "#5527: the stamped table's header should be readable");
    if (!parse_result.ok) {
        fs::remove_all(temp_dir, ignored);
        return;
    }

    expect(parse_result.header.last_update_year < 100U,
           "#5527: stamp_dbf_last_update_date() must write a genuine two-digit year (< 100), matching real dBASE-family output");
    expect(parse_result.header.last_update_iso8601().starts_with(expected_year.str() + "-"),
           "#5527: reading the freshly-stamped two-digit-year byte back should reproduce today's real calendar year");

    fs::remove_all(temp_dir, ignored);
}

void test_parse_dbf_table_with_memo_sidecar() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "sample.scx";
    const fs::path memo_path = temp_dir / "sample.sct";

    std::vector<std::uint8_t> table_bytes(110U, 0U);
    table_bytes[0] = 0x30U;
    table_bytes[1] = 126U;
    table_bytes[2] = 4U;
    table_bytes[3] = 7U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 13U);
    table_bytes[28] = 0x00U;
    table_bytes[29] = 0x03U;

    write_field_descriptor(table_bytes, 32U, "OBJNAME", 'M', 1U, 4U);
    write_field_descriptor(table_bytes, 64U, "OBJTYPE", 'C', 5U, 8U);
    table_bytes[96] = 0x0DU;

    table_bytes[97] = 0x20U;
    write_le_u32(table_bytes, 98U, 1U);
    write_ascii(table_bytes, 102U, "Textbox ");

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()), static_cast<std::streamsize>(table_bytes.size()));
    }

    std::vector<std::uint8_t> memo_bytes(1024U, 0U);
    write_be_u32(memo_bytes, 0U, 2U);
    write_be_u16(memo_bytes, 6U, 512U);
    memo_bytes[512] = 0U;
    memo_bytes[513] = 0U;
    memo_bytes[514] = 0U;
    memo_bytes[515] = 1U;
    write_be_u32(memo_bytes, 516U, 9U);
    write_ascii(memo_bytes, 520U, "txtTitle1");

    {
        std::ofstream output(memo_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(memo_bytes.data()), static_cast<std::streamsize>(memo_bytes.size()));
    }

    const auto result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(result.ok, "parse_dbf_table_from_file should succeed for a synthetic SCX/SCT pair");
    expect(result.table.fields.size() == 2U, "field descriptors should be parsed");
    expect(result.table.records.size() == 1U, "one record should be parsed");
    if (result.table.records.size() == 1U && result.table.records[0].values.size() >= 2U) {
        expect(result.table.records[0].values[0].display_value == "txtTitle1", "memo values should be decoded from the sidecar");
        expect(result.table.records[0].values[0].memo_block_number == 1U,
               "#711: decoded memo values should retain the stored memo block number");
        expect(result.table.records[0].values[1].display_value == "Textbox", "character values should be trimmed");
        expect(result.table.records[0].values[1].memo_block_number == 0U,
               "#711: non-memo fields should expose memo block zero");
    }

    fs::remove(memo_path, ignored);
    const auto missing_sidecar_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(missing_sidecar_result.ok, "#711: DBF parsing should still succeed when a memo sidecar is missing");
    if (missing_sidecar_result.ok &&
        missing_sidecar_result.table.records.size() == 1U &&
        !missing_sidecar_result.table.records[0].values.empty()) {
        expect(missing_sidecar_result.table.records[0].values[0].display_value == "<memo block 1>",
               "#711: unresolved memo blocks should keep the existing placeholder display text");
        expect(missing_sidecar_result.table.records[0].values[0].memo_block_number == 1U,
               "#711: unresolved memo blocks should retain structured block provenance");
    }

    fs::remove(table_path, ignored);
    fs::remove(temp_dir, ignored);
}

void test_create_dbase_iii_table_file_round_trips_and_rejects_overwrite() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_iii_writer_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);
    const fs::path table_path = temp_dir / "customers.dbf";

    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 20U, .decimal_count = 0U},
        {.name = "BALANCE", .type = 'N', .length = 8U, .decimal_count = 2U},
        {.name = "ACTIVE", .type = 'L', .length = 1U, .decimal_count = 0U},
        {.name = "SIGNUP", .type = 'D', .length = 8U, .decimal_count = 0U},
    };
    const std::vector<std::vector<std::string>> records{
        {"Ada Lovelace", "1234.50", "T", "19850812"},
        {"Grace Hopper", "-9.75", "F", "19431201"},
    };

    const auto create_result = copperfin::vfp::create_dbase_iii_table_file(
        table_path.string(), fields, records);
    expect(create_result.ok, "dBASE III writer should accept a well-formed C/N/L/D schema");
    expect(create_result.record_count == 2U, "dBASE III writer should report the written record count");

    const std::vector<std::uint8_t> written_bytes = read_binary_file(table_path);
    expect(!written_bytes.empty() && written_bytes[0] == 0x03U,
        "dBASE III writer should stamp version 0x03, not a VFP version byte");

    const auto read_back = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 2U);
    expect(read_back.ok, "the dBASE-family reader should parse the table this writer produced");
    expect(read_back.table.header.format_family() == copperfin::vfp::DbfFormatFamily::dbase,
        "the written table should round-trip through the dbase family classification");
    expect(read_back.table.records.size() == 2U && read_back.table.fields.size() == 4U,
        "the written table should expose every record and field on read-back");
    if (read_back.table.records.size() == 2U && read_back.table.records[0].values.size() == 4U) {
        const auto& first = read_back.table.records[0].values;
        expect(first[0U].display_value == "Ada Lovelace", "written character values should round-trip");
        expect(first[1U].display_value == "1234.50", "written numeric values should round-trip with their decimals");
        expect(first[2U].display_value == "true", "written logical values should round-trip");
        expect(first[3U].display_value == "1985-08-12", "written date values should round-trip");
    }

    const auto overwrite_attempt = copperfin::vfp::create_dbase_iii_table_file(
        table_path.string(), fields, records);
    expect(!overwrite_attempt.ok, "the dBASE III writer should refuse to silently overwrite an existing file");
    expect(read_binary_file(table_path) == written_bytes,
        "a rejected overwrite must not modify the existing file's bytes");

    const std::vector<copperfin::vfp::DbfFieldDescriptor> unsupported_fields{
        {.name = "NOTES", .type = 'M', .length = 10U, .decimal_count = 0U},
    };
    const auto memo_attempt = copperfin::vfp::create_dbase_iii_table_file(
        (temp_dir / "unsupported.dbf").string(), unsupported_fields, {{"x"}});
    expect(!memo_attempt.ok,
        "the dBASE III writer should reject field types outside its first-slice C/N/L/D scope");
    expect(!fs::exists(temp_dir / "unsupported.dbf", ignored),
        "a rejected schema must not leave a partial file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_create_dbase_iii_table_file_rejects_unsafe_schemas() {
    // #5519 review: write_field_bytes()'s 'D' case always writes 8 bytes
    // regardless of the descriptor's declared length, so a shorter length
    // must be rejected before any file is created rather than risking an
    // out-of-bounds write into an adjacent field or past the record.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_iii_unsafe_schema_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> short_date_fields{
        {.name = "WHEN", .type = 'D', .length = 4U, .decimal_count = 0U},
    };
    const auto short_date_result = copperfin::vfp::create_dbase_iii_table_file(
        (temp_dir / "short_date.dbf").string(), short_date_fields, {{"20260101"}});
    expect(!short_date_result.ok,
        "a Date field declared narrower than 8 bytes should be rejected before writing");
    expect(!fs::exists(temp_dir / "short_date.dbf", ignored),
        "a rejected schema must not leave a partial file behind");

    // #5519 review: the on-disk header/record-length fields are 16-bit;
    // a combined field width past 65535 must be rejected rather than
    // silently wrapping into a too-small allocation that the descriptor/
    // record-writing loops then write past.
    std::vector<copperfin::vfp::DbfFieldDescriptor> wide_fields;
    std::vector<std::string> wide_row;
    for (int index = 0; index < 300; ++index) {
        std::string name = "F" + std::to_string(index);
        wide_fields.push_back({.name = name, .type = 'C', .length = 255U, .decimal_count = 0U});
        wide_row.push_back("x");
    }
    const auto wide_result = copperfin::vfp::create_dbase_iii_table_file(
        (temp_dir / "too_wide.dbf").string(), wide_fields, {wide_row});
    expect(!wide_result.ok,
        "a schema whose combined field width overflows a 16-bit record length should be rejected");
    expect(!fs::exists(temp_dir / "too_wide.dbf", ignored),
        "a rejected overflowing schema must not leave a partial file behind");

    // A field count alone (each field narrow) can also overflow the
    // 16-bit header length even when no single field's width is unusual.
    std::vector<copperfin::vfp::DbfFieldDescriptor> many_fields;
    std::vector<std::string> many_row;
    for (int index = 0; index < 2048; ++index) {
        std::string name = "N" + std::to_string(index);
        many_fields.push_back({.name = name, .type = 'C', .length = 1U, .decimal_count = 0U});
        many_row.push_back("x");
    }
    const auto many_result = copperfin::vfp::create_dbase_iii_table_file(
        (temp_dir / "too_many.dbf").string(), many_fields, {many_row});
    expect(!many_result.ok,
        "a field count whose descriptor table overflows a 16-bit header length should be rejected");
    expect(!fs::exists(temp_dir / "too_many.dbf", ignored),
        "a rejected too-many-fields schema must not leave a partial file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_import_dbase_table_to_vfp_native_round_trips() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        legacy_dbase_fixture_path("dbase_83.dbf").string(),
        destination.string());
    expect(import_result.ok, "importing the real dBASE III + memo fixture should succeed");
    expect(import_result.record_count == 67U, "the import result should report the imported record count");
    expect(import_result.field_mappings.size() == 15U, "the import result should report every field's mapping");

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 1U);
    expect(imported.ok, "the imported destination table should itself parse");
    expect(
        imported.table.header.format_family() == copperfin::vfp::DbfFormatFamily::visual_foxpro,
        "the imported destination table should be VFP-native, not dBASE-family");
    if (imported.ok && !imported.table.records.empty() &&
        imported.table.records.front().values.size() == 15U) {
        const auto& first = imported.table.records.front().values;
        expect(first[6U].display_value == "Assorted Petits Fours",
            "imported character field values should match the dBASE source");
        expect(first[11U].display_value.starts_with("Our Original assortment"),
            "imported memo field content should match the dBASE source");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_import_dbase_table_to_vfp_native_rejects_unsupported_field_type() {
    // A synthetic dBASE III header (version 0x03) with one field of type
    // 'B' -- dBASE's binary DBT-block-pointer type, which this first
    // import slice deliberately does not support (see
    // map_xbase_field_to_vfp_native in src/vfp/dbf_import.cpp).
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_unsupported_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    std::vector<std::uint8_t> bytes(32U + 32U + 1U + 11U + 1U, 0U);
    bytes[0] = 0x03U;
    write_le_u32(bytes, 4U, 1U);
    write_le_u16(bytes, 8U, 32U + 32U + 1U);
    write_le_u16(bytes, 10U, 11U);
    write_ascii(bytes, 32U, "PAYLOAD");
    bytes[32U + 11U] = static_cast<std::uint8_t>('B');
    bytes[32U + 16U] = 10U;
    bytes[64U] = 0x0DU;
    bytes.back() = 0x1AU;
    bytes[65U] = static_cast<std::uint8_t>(' ');
    write_ascii(bytes, 66U, "0000000001");

    const fs::path source = temp_dir / "unsupported_source.dbf";
    expect(write_binary_file(source, bytes), "the synthetic unsupported-field fixture should be writable");

    const fs::path destination = temp_dir / "should_not_exist.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        source.string(),
        destination.string());
    expect(!import_result.ok, "importing a source field type outside this slice's scope should fail closed");
    expect(!fs::exists(destination, ignored),
        "a rejected import must not leave a partial destination file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_import_dbase_table_to_vfp_native_rejects_existing_destination() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_existing_dest_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path destination = temp_dir / "already_here.dbf";
    expect(write_binary_file(destination, {0x00U}), "the pre-existing destination fixture should be writable");
    const std::vector<std::uint8_t> original_bytes = read_binary_file(destination);

    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        legacy_dbase_fixture_path("dbase_83.dbf").string(),
        destination.string());
    expect(!import_result.ok, "importing into an existing destination path should fail closed");
    expect(read_binary_file(destination) == original_bytes,
        "a rejected import must not touch an existing destination file's bytes");

    fs::remove_all(temp_dir, ignored);
}

std::vector<std::uint8_t> make_synthetic_dbase_iii_fixture(
    char field_type,
    std::uint8_t field_length,
    const std::string& field_value,
    std::uint8_t code_page_mark = 0U) {
    const std::size_t record_length = 1U + field_length;
    std::vector<std::uint8_t> bytes(32U + 32U + 1U + record_length + 1U, 0U);
    bytes[0] = 0x03U;
    write_le_u32(bytes, 4U, 1U);
    write_le_u16(bytes, 8U, static_cast<std::uint16_t>(32U + 32U + 1U));
    write_le_u16(bytes, 10U, static_cast<std::uint16_t>(record_length));
    bytes[29U] = code_page_mark;
    write_ascii(bytes, 32U, "FIELD1");
    bytes[32U + 11U] = static_cast<std::uint8_t>(field_type);
    bytes[32U + 16U] = field_length;
    bytes[64U] = 0x0DU;
    bytes.back() = 0x1AU;
    bytes[65U] = static_cast<std::uint8_t>(' ');
    // dBASE Character fields use ASCII-space padding.  Keep the synthetic
    // fixture faithful to that layout so its unused bytes are not mistaken
    // for embedded Character NUL data.
    std::fill(bytes.begin() + 66U, bytes.begin() + 66U + field_length, static_cast<std::uint8_t>(' '));
    write_ascii(bytes, 66U, field_value);
    return bytes;
}

void test_import_dbase_table_to_vfp_native_maps_float_to_numeric() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_float_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const auto bytes = make_synthetic_dbase_iii_fixture('F', 10U, "     42.5");
    const fs::path source = temp_dir / "float_source.dbf";
    expect(write_binary_file(source, bytes), "the synthetic Float-field fixture should be writable");

    const fs::path destination = temp_dir / "float_dest.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(import_result.ok, "importing a dBASE Float field should succeed");
    if (import_result.ok && import_result.field_mappings.size() == 1U) {
        expect(import_result.field_mappings.front().source_type == 'F',
            "the reported mapping should record the dBASE Float source type");
        expect(import_result.field_mappings.front().target_type == 'N',
            "dBASE Float should map to VFP Numeric, not stay as Float");
    }

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 1U);
    expect(imported.ok && !imported.table.fields.empty() && imported.table.fields.front().type == 'N',
        "the imported destination field should actually be typed Numeric on disk");

    fs::remove_all(temp_dir, ignored);
}

void test_import_dbase_table_to_vfp_native_rejects_non_default_code_page() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_code_page_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const auto bytes = make_synthetic_dbase_iii_fixture('C', 10U, "hello", /*code_page_mark=*/0x01U);
    const fs::path source = temp_dir / "cp_source.dbf";
    expect(write_binary_file(source, bytes), "the synthetic non-default-code-page fixture should be writable");

    const fs::path destination = temp_dir / "should_not_exist.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(!import_result.ok, "importing a non-default-code-page source should fail closed");
    expect(!fs::exists(destination, ignored), "a rejected import must not leave a partial destination file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_import_dbase_table_to_vfp_native_rejects_unresolved_memo_payload() {
    // A dBASE III + memo header (0x83) whose 'M' field points at a real,
    // nonzero memo block, but with no .dbt sidecar present at all -- the
    // reader can locate the pointer but not the payload, and exposes that
    // as the "<memo block N>" diagnostic placeholder rather than failing
    // the whole table parse.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_unresolved_memo_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    auto bytes = make_synthetic_dbase_iii_fixture('M', 10U, "0000000001");
    bytes[0] = 0x83U;
    const fs::path source = temp_dir / "unresolved_memo_source.dbf";
    expect(write_binary_file(source, bytes), "the synthetic unresolved-memo fixture should be writable");

    const fs::path destination = temp_dir / "should_not_exist.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(!import_result.ok, "importing a source with an unresolvable memo payload should fail closed");
    expect(!fs::exists(destination, ignored), "a rejected import must not leave a partial destination file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_import_dbase_table_to_vfp_native_rejects_existing_memo_sidecar_conflict() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbase_import_memo_conflict_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    // The destination .dbf does not exist, but a same-base .fpt does --
    // simulating an unrelated leftover file that must not be silently
    // overwritten when the target schema has a memo field.
    const fs::path destination = temp_dir / "conflict.dbf";
    const fs::path stray_memo = temp_dir / "conflict.fpt";
    expect(write_binary_file(stray_memo, {0xAAU, 0xBBU, 0xCCU}),
        "the stray pre-existing memo sidecar fixture should be writable");
    const std::vector<std::uint8_t> original_stray_bytes = read_binary_file(stray_memo);

    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        legacy_dbase_fixture_path("dbase_83.dbf").string(),
        destination.string());
    expect(!import_result.ok, "importing into a destination with a conflicting memo sidecar should fail closed");
    expect(!fs::exists(destination, ignored), "a rejected import must not leave a partial destination .dbf behind");
    expect(read_binary_file(stray_memo) == original_stray_bytes,
        "a rejected import must not touch an unrelated existing memo sidecar's bytes");

    fs::remove_all(temp_dir, ignored);
}

void test_import_xbase_table_to_vfp_native_round_trips_foxbase() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_foxbase_import_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        legacy_foxpro_fixture_path("dbase_02.dbf").string(),
        destination.string());
    expect(import_result.ok, "importing the real FoxBASE fixture should succeed");
    expect(import_result.record_count == 9U, "the import result should report the imported record count");
    expect(import_result.field_mappings.size() == 14U, "the import result should report every field's mapping");

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 1U);
    expect(imported.ok, "the imported destination table should itself parse");
    expect(
        imported.table.header.format_family() == copperfin::vfp::DbfFormatFamily::visual_foxpro,
        "the imported destination table should be VFP-native, not FoxBASE");
    if (imported.ok && !imported.table.records.empty() &&
        imported.table.records.front().values.size() == 14U) {
        const auto& first = imported.table.records.front().values;
        expect(first[0U].display_value == "2", "imported numeric field values should match the FoxBASE source");
        expect(first[1U].display_value == "Stegman", "imported character field values should match the FoxBASE source");
        expect(first[12U].display_value == "6.000", "imported decimal-count numeric values should match the FoxBASE source");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_reader_uses_dbase_iii_layout_for_0xfb() {
    // #5528: research (docs/70-foxbase-0xfb-investigation.md) found no
    // primary source ever confirmed a real 0xFB-signed file's physical
    // layout, and the original community table this value traces back to
    // marks it an outright unknown ("FoxPro ???"). Every source that
    // ventured an actual guess pointed toward the same lineage as the
    // already-verified 0x03 (dBASE III) byte, so dbf_read_layout() now
    // routes 0xFB there instead of the raw VFP-native default it
    // incidentally fell through to before. A real dBASE III fixture,
    // version-byte-patched to 0xFB, proves the read path.
    const auto bytes = read_binary_file(legacy_dbase_fixture_path("dbase_03.dbf"));
    expect(!bytes.empty(), "the dBASE III fixture should be readable for patching");
    std::filesystem::path temp_dir = std::filesystem::temp_directory_path() /
        ("copperfin_0xfb_read_layout_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    std::filesystem::remove_all(temp_dir, ignored);
    std::filesystem::create_directories(temp_dir);
    const std::filesystem::path source = temp_dir / "0xfb_via_dbase_iii.dbf";
    auto patched = bytes;
    if (!patched.empty()) {
        patched[0] = 0xFBU;
        expect(write_binary_file(source, patched), "the version-patched 0xFB fixture should be writable");
    }

    const auto original = copperfin::vfp::parse_dbf_table_from_file(
        legacy_dbase_fixture_path("dbase_03.dbf").string(), 14U);
    expect(original.ok, "the unpatched 0x03 baseline fixture should parse");
    const auto patched_result = copperfin::vfp::parse_dbf_table_from_file(source.string(), 14U);
    expect(patched_result.ok, "the 0xFB-patched dBASE III fixture should still parse");
    expect(
        patched_result.table.header.format_family() == copperfin::vfp::DbfFormatFamily::foxbase,
        "0xFB should classify as the foxbase family");
    expect(
        patched_result.table.fields.size() == original.table.fields.size() &&
            patched_result.table.records.size() == original.table.records.size(),
        "0xFB should read the same field/record counts as the unpatched 0x03 fixture");
    if (!patched_result.table.records.empty() && !original.table.records.empty() &&
        patched_result.table.records.front().values.size() == original.table.records.front().values.size()) {
        for (std::size_t i = 0U; i < patched_result.table.records.front().values.size(); ++i) {
            expect(
                patched_result.table.records.front().values[i].display_value ==
                    original.table.records.front().values[i].display_value,
                "0xFB should decode field values identically to the same bytes read as 0x03");
        }
    }

    std::filesystem::remove_all(temp_dir, ignored);
}

void test_import_xbase_table_to_vfp_native_round_trips_0xfb_foxbase() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_0xfb_import_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    auto bytes = make_synthetic_dbase_iii_fixture('C', 10U, "hi mom");
    bytes[0] = 0xFBU;
    const fs::path source = temp_dir / "0xfb_source.dbf";
    expect(write_binary_file(source, bytes), "the synthetic 0xFB fixture should be writable");

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(import_result.ok, "importing a 0xFB FoxBASE source should now succeed");

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 1U);
    expect(imported.ok, "the imported destination table should itself parse");
    expect(
        imported.table.header.format_family() == copperfin::vfp::DbfFormatFamily::visual_foxpro,
        "the imported destination table should be VFP-native, not FoxBASE");
    if (imported.ok && !imported.table.records.empty() && !imported.table.records.front().values.empty()) {
        expect(imported.table.records.front().values.front().display_value == "hi mom",
            "imported field values should match the synthetic 0xFB source");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_import_xbase_table_to_vfp_native_round_trips_clipper_compatible_source() {
    // #5530: Clipper's default (non-DBFCDX) RDD writes DBF/DBT tables
    // byte-compatible with dBASE III+ (0x83; has-memo) layout
    // (confirmed in #5484), so DbfFormatFamily has no distinct
    // "clipper" value -- Clipper-produced tables already classify as
    // DbfFormatFamily::dbase and were already accepted by this importer.
    // No new Clipper-specific code was needed; this proves that claim
    // with a regression test rather than leaving it undemonstrated,
    // reusing the same real dBASE III + memo fixture #5484 used for the
    // equivalent read-side claim.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_clipper_import_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        legacy_dbase_fixture_path("dbase_83.dbf").string(),
        destination.string());
    expect(import_result.ok, "importing a Clipper-compatible (dBASE III + memo) source should succeed");
    expect(import_result.record_count == 67U, "the import result should report the imported record count");

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 1U);
    expect(imported.ok, "the imported destination table should itself parse");
    expect(
        imported.table.header.format_family() == copperfin::vfp::DbfFormatFamily::visual_foxpro,
        "the imported destination table should be VFP-native");

    fs::remove_all(temp_dir, ignored);
}

void test_preview_xbase_table_import_reports_clean_source() {
    // #5532: dry-run mode against a source with no unmappable fields
    // should report ok=true with the full field-mapping list, matching
    // what a real import of this exact source would produce, without
    // ever writing anything (no destination_path is even accepted).
    const auto preview = copperfin::vfp::preview_xbase_table_import(
        legacy_dbase_fixture_path("dbase_83.dbf").string());
    expect(preview.ok, "previewing a fully-importable source should report ok");
    expect(preview.error.empty(), "a clean preview should not set a table-level error");
    expect(preview.field_issues.empty(), "a clean preview should report no field issues");
    expect(preview.record_count == 67U, "the preview should report the source's real record count");
    expect(preview.field_mappings.size() == 15U, "the preview should report every field's mapping");
}

void test_preview_xbase_table_import_reports_all_unmappable_fields() {
    // #5532: unlike the committing path (which fails closed on the first
    // unmappable field it finds), the dry-run preview should collect
    // *every* unmappable field so a caller can see the complete picture
    // before deciding whether to import at all. Synthetic two-field
    // dBASE III source: FIELD1 is 'B' (binary DBT payload), FIELD2 is
    // '@' (Julian-day timestamp) -- both unsupported, for two genuinely
    // different reasons.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_preview_multi_unmappable_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    std::vector<std::uint8_t> bytes(32U + 32U + 32U + 1U + 19U + 1U, 0U);
    bytes[0] = 0x03U;
    write_le_u32(bytes, 4U, 1U);
    write_le_u16(bytes, 8U, 32U + 32U + 32U + 1U);
    write_le_u16(bytes, 10U, 19U);
    write_ascii(bytes, 32U, "FIELD1");
    bytes[32U + 11U] = static_cast<std::uint8_t>('B');
    bytes[32U + 16U] = 10U;
    write_ascii(bytes, 64U, "FIELD2");
    bytes[64U + 11U] = static_cast<std::uint8_t>('@');
    bytes[64U + 16U] = 8U;
    bytes[96U] = 0x0DU;
    bytes.back() = 0x1AU;
    bytes[97U] = static_cast<std::uint8_t>(' ');

    const fs::path source = temp_dir / "multi_unmappable.dbf";
    expect(write_binary_file(source, bytes), "the synthetic multi-unmappable-field fixture should be writable");

    const auto preview = copperfin::vfp::preview_xbase_table_import(source.string());
    expect(!preview.ok, "previewing a source with unmappable fields should report not ok");
    expect(preview.error.empty(), "field-level issues should not set the table-level error");
    expect(preview.field_issues.size() == 2U, "the preview should report both unmappable fields, not just the first");
    if (preview.field_issues.size() == 2U) {
        expect(preview.field_issues[0U].field_name == "FIELD1" && preview.field_issues[0U].source_type == 'B',
            "the first reported issue should identify FIELD1's type");
        expect(preview.field_issues[1U].field_name == "FIELD2" && preview.field_issues[1U].source_type == '@',
            "the second reported issue should identify FIELD2's type");
    }
    std::size_t temp_dir_entry_count = 0U;
    for ([[maybe_unused]] const auto& entry : fs::directory_iterator(temp_dir, ignored)) {
        ++temp_dir_entry_count;
    }
    expect(temp_dir_entry_count == 1U,
        "a dry-run preview must never create any destination file (temp_dir should contain only the source fixture)");

    fs::remove_all(temp_dir, ignored);
}

void test_preview_xbase_table_import_reports_table_level_errors() {
    // #5532: a table-level failure (unsupported source family, unsupported
    // code page) should still be reported via `error`, distinct from
    // per-field issues, and should stop before any field enumeration.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_preview_table_level_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const auto bytes = make_synthetic_dbase_iii_fixture('C', 10U, "hello", /*code_page_mark=*/0x01U);
    const fs::path source = temp_dir / "non_default_code_page.dbf";
    expect(write_binary_file(source, bytes), "the synthetic non-default-code-page fixture should be writable");

    const auto preview = copperfin::vfp::preview_xbase_table_import(source.string());
    expect(!preview.ok, "previewing a non-default-code-page source should report not ok");
    expect(!preview.error.empty(), "a table-level failure should set the error field");
    expect(preview.field_issues.empty(), "a table-level failure should stop before enumerating fields");
    expect(preview.field_mappings.empty(), "a table-level failure should report no field mappings");

    fs::remove_all(temp_dir, ignored);
}

void test_preview_xbase_table_import_reports_unresolved_memo_payload() {
    // #5532 review (Copilot/Codex): the preview's upfront validation must
    // include the same unresolved-memo-payload check the committing path
    // performs -- issue #5532's own acceptance criteria lists it
    // explicitly -- not just format-family/code-page/field-type mapping.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_preview_unresolved_memo_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    auto bytes = make_synthetic_dbase_iii_fixture('M', 10U, "0000000001");
    bytes[0] = 0x83U;
    const fs::path source = temp_dir / "unresolved_memo_source.dbf";
    expect(write_binary_file(source, bytes), "the synthetic unresolved-memo fixture should be writable");

    const auto preview = copperfin::vfp::preview_xbase_table_import(source.string());
    expect(!preview.ok, "previewing a source with an unresolvable memo payload should report not ok");
    expect(!preview.error.empty(), "an unresolved memo payload should set the table-level error");

    fs::remove_all(temp_dir, ignored);
}

void test_preview_xbase_table_import_reports_record_value_too_wide() {
    // #5532 review (Codex): a source whose declared code page is 0 but
    // whose actual bytes are not valid UTF-8 can map every field
    // successfully while still failing once the committing path tries to
    // actually write a record -- see
    // test_import_xbase_table_to_vfp_native_rejects_foxpro_field_with_non_utf8_bytes.
    // The preview must catch this too, rather than reporting ok=true for
    // a source that cannot really be imported.
    const auto preview = copperfin::vfp::preview_xbase_table_import(
        legacy_foxpro_fixture_path("dbase_f5.dbf").string());
    expect(!preview.ok, "previewing this real FoxPro fixture should report not ok due to its non-UTF-8-safe COMN field");
    expect(!preview.error.empty(), "a record value that would not fit should set the table-level error");
}

void test_import_xbase_table_to_vfp_native_rejects_foxpro_general_field() {
    // #5526 review: classic FoxPro (0xF5) tables can legitimately contain
    // 'G' (General) and 'P' (Picture) fields, which this slice explicitly
    // does not support (they'd need the raw-bytes write_memo_field_bytes()
    // path, not 'M''s encoded-text path). Prove the rejection is real and
    // fails closed rather than silently mismapping the field.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_foxpro_general_field_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U, .decimal_count = 0U},
        {.name = "PHOTO", .type = 'G', .length = 4U, .decimal_count = 0U},
    };
    const fs::path source = temp_dir / "synthetic_foxpro_general.dbf";
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        source.string(), fields, {{"Item", ""}});
    expect(create_result.ok, "creating the base VFP-native fixture with a General field should succeed");

    auto bytes = read_binary_file(source);
    expect(!bytes.empty(), "the base fixture should be readable back for patching");
    if (!bytes.empty()) {
        bytes[0] = 0xF5U;
        expect(write_binary_file(source, bytes), "the version-patched FoxPro fixture should be writable");
    }

    const fs::path destination = temp_dir / "should_not_exist.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(!import_result.ok, "importing a FoxPro source with a General field should fail closed, not silently mismap it");
    expect(!fs::exists(destination, ignored), "a rejected import must not leave a partial destination file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_import_xbase_table_to_vfp_native_rejects_foxpro_field_with_non_utf8_bytes() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_foxpro_import_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(
        legacy_foxpro_fixture_path("dbase_f5.dbf").string(),
        destination.string());
    // The real dbase_f5.dbf fixture is genuine historical Catalan-language
    // data whose COMN field contains at least one byte sequence (record 1)
    // that is not valid UTF-8, despite the source header's code_page_mark
    // being 0. This slice's code-page-0 safety assumption (see
    // import_xbase_table_to_vfp_native's UnsupportedCodePage check) relies
    // on code-page-0 source bytes actually *being* UTF-8 already -- which
    // held for every field in #5523's dBASE fixture, but does not hold
    // universally for real legacy data. create_dbf_table_file() itself
    // correctly detects the resulting width mismatch and rejects the
    // write, so the import fails closed rather than truncating or
    // corrupting the field -- exactly the safety property this slice
    // promises, just triggered by real rather than synthetic data.
    expect(!import_result.ok,
        "importing this real FoxPro fixture should fail closed on its non-UTF-8-safe COMN field content "
        "rather than truncate or corrupt it");
    expect(!fs::exists(destination, ignored), "a rejected import must not leave a partial destination file behind");

    fs::remove_all(temp_dir, ignored);
}

void test_import_xbase_table_to_vfp_native_round_trips_synthetic_foxpro() {
    // FoxPro (0xF5) descriptors already store the correct on-disk physical
    // field offset the same way VFP does (see dbf_read_layout()), so a
    // clean VFP-native table's bytes are already FoxPro-shaped -- build
    // one via the existing, already-tested writer and just patch the
    // version byte, rather than hand-deriving descriptor offsets.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_synthetic_foxpro_import_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 20U, .decimal_count = 0U},
        {.name = "QTY", .type = 'N', .length = 5U, .decimal_count = 0U},
    };
    const fs::path source = temp_dir / "synthetic_foxpro.dbf";
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        source.string(), fields, {{"Widget", "42"}, {"Gadget", "7"}});
    expect(create_result.ok, "creating the base VFP-native fixture to reshape as FoxPro should succeed");

    auto bytes = read_binary_file(source);
    expect(!bytes.empty(), "the base fixture should be readable back for patching");
    if (!bytes.empty()) {
        bytes[0] = 0xF5U;
        expect(write_binary_file(source, bytes), "the version-patched FoxPro fixture should be writable");
    }

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(import_result.ok, "importing a clean synthetic FoxPro source should succeed");

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 2U);
    expect(imported.ok, "the imported destination table should itself parse");
    if (imported.ok && imported.table.records.size() == 2U &&
        imported.table.records.front().values.size() == 2U) {
        expect(imported.table.records.front().values[0U].display_value == "Widget",
            "imported character field values should match the synthetic FoxPro source");
        expect(imported.table.records[1U].values[1U].display_value == "7",
            "imported numeric field values should match the synthetic FoxPro source");
    }

    fs::remove_all(temp_dir, ignored);
}

// #5567: import_xbase_table_to_vfp_native() copied every parsed source
// record's field values but never transferred DbfRecord::deleted, so a
// deleted source row (a deleted customer, transaction, or otherwise
// obsolete record) silently became live data in the destination.
void test_import_xbase_table_to_vfp_native_preserves_deleted_record_flag() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_import_deleted_flag_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "QTY", .type = 'N', .length = 5U, .decimal_count = 0U},
    };
    const fs::path source = temp_dir / "source_dbase3.dbf";
    const auto create_result = copperfin::vfp::create_dbase_iii_table_file(
        source.string(), fields, {{"1"}, {"2"}});
    expect(create_result.ok, "#5567: creating the dBASE III source fixture should succeed");

    // set_record_deleted_flag() deliberately refuses to mutate a legacy
    // dBASE-family file (dbase_read_only_mutation_error()), so a genuine
    // dBASE III fixture must have its deletion marker patched directly at
    // the byte level, exactly matching #5567's own reported reproduction
    // (setting the row's first byte to 0x2A at the parsed header/record
    // layout) rather than through that guarded public API.
    const auto header_check = copperfin::vfp::parse_dbf_table_from_file(source.string(), 0U);
    expect(header_check.ok, "#5567: the source fixture's header should parse before byte-level patching");
    auto source_bytes = read_binary_file(source);
    expect(!source_bytes.empty(), "#5567: the source fixture should be readable back for patching");
    if (header_check.ok && !source_bytes.empty()) {
        const std::size_t record_offset = header_check.table.header.header_length;
        expect(record_offset < source_bytes.size(), "#5567: the computed record offset should be in range");
        if (record_offset < source_bytes.size()) {
            source_bytes[record_offset] = 0x2AU;
            expect(write_binary_file(source, source_bytes), "#5567: the deletion-marker patch should be writable");
        }
    }

    const auto source_check = copperfin::vfp::parse_dbf_table_from_file(source.string(), 2U);
    expect(source_check.ok && source_check.table.records.size() == 2U &&
               source_check.table.records[0U].deleted && !source_check.table.records[1U].deleted,
           "#5567: the source fixture should report exactly its first record as deleted before import");

    const fs::path destination = temp_dir / "imported.dbf";
    const auto import_result = copperfin::vfp::import_xbase_table_to_vfp_native(source.string(), destination.string());
    expect(import_result.ok, "#5567: importing a source with a deleted record should succeed: " + import_result.error);
    expect(import_result.record_count == 2U, "#5567: the import result should still report both source records");

    const auto imported = copperfin::vfp::parse_dbf_table_from_file(destination.string(), 2U);
    expect(imported.ok, "#5567: the imported destination table should itself parse");
    if (imported.ok && imported.table.records.size() == 2U) {
        expect(imported.table.records[0U].deleted,
               "#5567: the imported destination's first record must be deleted, matching the source, not "
               "silently reactivated");
        expect(!imported.table.records[1U].deleted,
               "#5567: the imported destination's second (never-deleted) record must remain active");
        if (imported.table.records[0U].values.size() == 1U) {
            expect(imported.table.records[0U].values[0U].display_value == "1",
                   "#5567: a deleted record's own field values must still be preserved, only its own deletion "
                   "flag changes meaning, got '" + imported.table.records[0U].values[0U].display_value + "'");
        }
    }

    fs::remove_all(temp_dir, ignored);
}

// #5534 / #5620: a structurally encoded two-tag compact-leaf CDX. The first
// tag's plain-column expression is used by relation inference; the second
// functional expression is a control that must not be treated as a column.
std::vector<std::uint8_t> make_two_tag_cdx_bytes(
    const std::string& first_tag_name, const std::string& first_key_expression,
    const std::string& second_tag_name, const std::string& second_key_expression) {
    constexpr std::size_t page_size = 512U;
    constexpr std::size_t directory_offset = 2U * page_size;
    constexpr std::size_t directory_key_length = 10U;
    constexpr std::size_t directory_entry_size = 3U;
    const std::array<std::string, 2U> tag_names{first_tag_name, second_tag_name};
    const std::array<std::string, 2U> expressions{first_key_expression, second_key_expression};
    const std::array<std::uint32_t, 2U> header_offsets{
        static_cast<std::uint32_t>(3U * page_size), static_cast<std::uint32_t>(5U * page_size)};
    const std::array<std::uint32_t, 2U> root_offsets{
        static_cast<std::uint32_t>(11U * page_size), static_cast<std::uint32_t>(12U * page_size)};

    std::vector<std::uint8_t> bytes(16U * 512U, 0U);
    write_le_u32(bytes, 0U, static_cast<std::uint32_t>(directory_offset));
    write_le_u32(bytes, 4U, 0xFFFFFFFFU);
    write_le_u16(bytes, 12U, static_cast<std::uint16_t>(directory_key_length));
    bytes[14] = 0xE0U;
    bytes[15] = 0x01U;
    write_le_u16(bytes, directory_offset, 0x0003U);
    write_le_u16(bytes, directory_offset + 2U, 2U);
    write_le_u32(bytes, directory_offset + 4U, 0xFFFFFFFFU);
    write_le_u32(bytes, directory_offset + 8U, 0xFFFFFFFFU);

    std::size_t key_cursor = page_size;
    for (std::size_t index = 0U; index < tag_names.size(); ++index) {
        const std::size_t entry_offset = directory_offset + 24U + (index * directory_entry_size);
        const std::size_t trailing_count = directory_key_length - tag_names[index].size();
        const std::uint32_t packed_pointer = header_offsets[index] |
            (static_cast<std::uint32_t>(trailing_count) << 20U);
        bytes[entry_offset] = static_cast<std::uint8_t>(packed_pointer & 0xFFU);
        bytes[entry_offset + 1U] = static_cast<std::uint8_t>((packed_pointer >> 8U) & 0xFFU);
        bytes[entry_offset + 2U] = static_cast<std::uint8_t>((packed_pointer >> 16U) & 0xFFU);
        key_cursor -= tag_names[index].size();
        write_ascii(bytes, directory_offset + key_cursor, tag_names[index]);

        const std::size_t header_offset = header_offsets[index];
        write_le_u32(bytes, header_offset, root_offsets[index]);
        write_le_u16(bytes, header_offset + 502U, 0U);
        write_le_u16(bytes, header_offset + 506U, 0U);
        write_le_u16(bytes, header_offset + 510U, static_cast<std::uint16_t>(expressions[index].size() + 1U));
        write_ascii(bytes, header_offset + page_size, expressions[index]);
        write_le_u16(bytes, root_offsets[index], index == 0U ? 0x0001U : 0x0003U);
        write_le_u16(bytes, root_offsets[index] + 2U, 1U);
    }

    const std::size_t entry_data_end = 24U + (tag_names.size() * directory_entry_size);
    write_le_u16(bytes, directory_offset + 12U, static_cast<std::uint16_t>(
        page_size - entry_data_end - (page_size - key_cursor)));
    write_le_u32(bytes, directory_offset + 14U, 0x0000FFFFU);
    bytes[directory_offset + 18U] = 0x0FU;
    bytes[directory_offset + 19U] = 0x0FU;
    bytes[directory_offset + 20U] = 16U;
    bytes[directory_offset + 21U] = 4U;
    bytes[directory_offset + 22U] = 4U;
    bytes[directory_offset + 23U] = static_cast<std::uint8_t>(directory_entry_size);
    return bytes;
}

void test_infer_xbase_index_relations_finds_shared_indexed_column() {
    // Two tables that each index a column of the same name ("CUST_ID")
    // should produce one candidate relation between them; a third table
    // indexing an unrelated column (via a composite/non-plain expression)
    // should contribute nothing. Column/key-expression/tag-name strings
    // here are deliberately >= 4 characters and, for a plain-column key
    // expression specifically, contain an underscore -- src/vfp/cdx_header.cpp's
    // real-fixture-tuned candidate heuristics
    // (looks_like_tag_name_candidate(): 4-10 uppercase chars;
    // looks_like_expression_candidate(): >= 4 chars, and a lowercase
    // plain identifier is only recognized as a candidate when it also
    // has an underscore, parens, or a comparison operator) silently
    // discard anything shorter or plainer than that -- confirmed by
    // hand-tracing a shorter "ID"/"id" fixture through
    // parse_index_probe_from_file() directly, which found zero tags.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_xbase_relation_inference_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> customers_fields{
        {.name = "CUST_ID", .type = 'N', .length = 6U, .decimal_count = 0U},
        {.name = "NAME", .type = 'C', .length = 20U, .decimal_count = 0U},
    };
    const fs::path customers_path = temp_dir / "customers.dbf";
    expect(copperfin::vfp::create_dbf_table_file(customers_path.string(), customers_fields, {{"1", "Acme"}}).ok,
           "relation-inference test: customers fixture should be created");
    {
        // One tag is a plain reference to the shared CUST_ID column, one a
        // composite expression on NAME that must not be treated as a
        // plain-column reference.
        const auto cdx_bytes = make_two_tag_cdx_bytes("CUST_ID", "cust_id", "NAME_TAG", "UPPER(name)");
        expect(write_binary_file(temp_dir / "customers.cdx", cdx_bytes),
               "relation-inference test: customers CDX should be writable");
    }

    const std::vector<copperfin::vfp::DbfFieldDescriptor> orders_fields{
        {.name = "CUST_ID", .type = 'N', .length = 6U, .decimal_count = 0U},
        {.name = "NOTES", .type = 'C', .length = 30U, .decimal_count = 0U},
    };
    const fs::path orders_path = temp_dir / "orders.dbf";
    expect(copperfin::vfp::create_dbf_table_file(orders_path.string(), orders_fields, {{"1", "First order"}}).ok,
           "relation-inference test: orders fixture should be created");
    {
        // One tag is a plain reference to the shared CUST_ID column, one a
        // composite expression on NOTES that must not be treated as a
        // plain-column reference.
        const auto cdx_bytes = make_two_tag_cdx_bytes("CUST_ID", "cust_id", "NOTE_TAG", "UPPER(notes)");
        expect(write_binary_file(temp_dir / "orders.cdx", cdx_bytes),
               "relation-inference test: orders CDX should be writable");
    }

    const std::vector<copperfin::vfp::DbfFieldDescriptor> logs_fields{
        {.name = "MESSAGE", .type = 'C', .length = 40U, .decimal_count = 0U},
    };
    const fs::path logs_path = temp_dir / "logs.dbf";
    expect(copperfin::vfp::create_dbf_table_file(logs_path.string(), logs_fields, {{"hello"}}).ok,
           "relation-inference test: logs fixture (no companion index) should be created");

    const std::vector<copperfin::vfp::XbaseImportedTable> imported{
        {.name = "customers", .dbf_path = customers_path.string()},
        {.name = "orders", .dbf_path = orders_path.string()},
        {.name = "logs", .dbf_path = logs_path.string()},
    };
    const auto relations = copperfin::vfp::infer_xbase_index_relations(imported);

    bool found_customers_orders_id = false;
    for (const auto& relation : relations) {
        const bool matches_pair =
            (relation.table_a == "customers" && relation.table_b == "orders") ||
            (relation.table_a == "orders" && relation.table_b == "customers");
        if (matches_pair && relation.column == "CUST_ID") {
            found_customers_orders_id = true;
        }
        expect(relation.column != "NOTES" && relation.column != "NAME",
               "infer_xbase_index_relations must not report a relation for a composite-expression key");
        expect(relation.table_a != "logs" && relation.table_b != "logs",
               "infer_xbase_index_relations must not involve a table with no companion index");
    }
    expect(found_customers_orders_id,
           "infer_xbase_index_relations should report a candidate relation for two tables sharing an indexed CUST_ID column");
    expect(relations.size() == 1U,
           "infer_xbase_index_relations should report exactly one candidate relation for this fixture");

    fs::remove_all(temp_dir, ignored);
}

void test_infer_xbase_index_relations_ignores_unreadable_table() {
    // A table whose .dbf cannot be read at all must not abort the whole
    // scan -- it simply contributes no candidate relations, matching the
    // rest of this codebase's skip-and-continue precedent for best-effort
    // multi-item scans.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_xbase_relation_inference_unreadable_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::XbaseImportedTable> imported{
        {.name = "missing", .dbf_path = (temp_dir / "does_not_exist.dbf").string()},
    };
    const auto relations = copperfin::vfp::infer_xbase_index_relations(imported);
    expect(relations.empty(), "infer_xbase_index_relations should return no relations, not fail, for an unreadable table");

    fs::remove_all(temp_dir, ignored);
}

void test_double_field_round_trips_full_ieee754_precision() {
    // #5523 review: dbf_table.cpp's double-formatting precision was fixed
    // from a fixed 15 digits to max_digits10 (17) so a value needing full
    // IEEE-754 precision to round-trip exactly (like 1.0000000000000002)
    // does not silently become a different value. Exercised here directly
    // through the public VFP-native 'B' (double) write/read path, which
    // shares the exact formatting code the dBASE 'O' import mapping also
    // depends on.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_double_precision_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "VALUE", .type = 'B', .length = 8U, .decimal_count = 0U},
    };
    const std::string precise_value = "1.0000000000000002";
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        (temp_dir / "precise.dbf").string(), fields, {{precise_value}});
    expect(create_result.ok, "creating a table with a full-precision double value should succeed");

    const auto parsed = copperfin::vfp::parse_dbf_table_from_file((temp_dir / "precise.dbf").string(), 1U);
    expect(parsed.ok && !parsed.table.records.empty() && !parsed.table.records.front().values.empty(),
        "the precise-double fixture should parse back");
    if (parsed.ok && !parsed.table.records.empty() && !parsed.table.records.front().values.empty()) {
        const double round_tripped = std::stod(parsed.table.records.front().values.front().display_value);
        expect(round_tripped == std::stod(precise_value),
            "a double requiring full IEEE-754 precision should round-trip to the exact same value, not a shorter approximation");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_mutate_and_append_dbf_table() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_write_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "people.dbf";
    std::vector<std::uint8_t> table_bytes(97U + (2U * 14U) + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 2U);
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 14U);

    write_field_descriptor(table_bytes, 32U, "NAME", 'C', 1U, 10U);
    write_field_descriptor(table_bytes, 64U, "AGE", 'N', 11U, 3U);
    table_bytes[96U] = 0x0DU;

    table_bytes[97U] = 0x20U;
    write_ascii(table_bytes, 98U, "ALPHA     ");
    write_ascii(table_bytes, 108U, " 10");

    table_bytes[111U] = 0x20U;
    write_ascii(table_bytes, 112U, "BRAVO     ");
    write_ascii(table_bytes, 122U, " 20");
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()), static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto replace_name = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "NAME", "BRAVOX");
    expect(replace_name.ok, "replace_record_field_value should update character fields");

    const auto replace_age = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "AGE", "21");
    expect(replace_age.ok, "replace_record_field_value should update numeric fields");

    const auto append = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(append.ok, "append_blank_record_to_file should append a new row");
    expect(append.record_count == 3U, "append_blank_record_to_file should grow the record count");

    const auto delete_result = copperfin::vfp::set_record_deleted_flag(table_path.string(), 2U, true);
    expect(delete_result.ok, "set_record_deleted_flag should tombstone records");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "the mutated DBF should remain readable");
    expect(parse_result.table.records.size() == 3U, "mutated DBF should expose the appended record");
    if (parse_result.table.records.size() == 3U) {
        expect(parse_result.table.records[1].values[0].display_value == "BRAVOX", "character updates should persist");
        expect(parse_result.table.records[1].values[1].display_value == "21", "numeric updates should persist");
        expect(parse_result.table.records[2].deleted, "deleted-flag updates should persist");
        expect(parse_result.table.records[2].values[0].display_value.empty(), "blank appended character fields should start empty");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_create_dbf_table_file_round_trips() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_create_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "totals.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "REGION", .type = 'C', .length = 10U},
        {.name = "AMOUNT", .type = 'N', .length = 6U},
        {.name = "QTY", .type = 'N', .length = 3U}
    };
    const std::vector<std::vector<std::string>> records{
        {"EAST", "25", "3"},
        {"WEST", "8", "4"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "create_dbf_table_file should write a new DBF table");
    expect(create_result.record_count == 2U, "create_dbf_table_file should report the written record count");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "created DBF tables should round-trip through the parser");
    expect(parse_result.ok && parse_result.table.header.last_update_year != 0U &&
               parse_result.table.header.last_update_month >= 1U &&
               parse_result.table.header.last_update_month <= 12U &&
               parse_result.table.header.last_update_day >= 1U &&
               parse_result.table.header.last_update_day <= 31U,
           "created DBF tables should stamp a valid last-update header date");
    expect(parse_result.table.fields.size() == 3U, "created DBF tables should persist field descriptors");
    expect(parse_result.table.records.size() == 2U, "created DBF tables should persist record rows");
    if (parse_result.table.records.size() == 2U) {
        expect(parse_result.table.records[0].values[0].display_value == "EAST", "created character fields should persist");
        expect(parse_result.table.records[0].values[1].display_value == "25", "created numeric totals should persist");
        expect(parse_result.table.records[1].values[0].display_value == "WEST", "later created rows should persist");
        expect(parse_result.table.records[1].values[2].display_value == "4", "created numeric fields should round-trip");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_mutations_stamp_last_update_date() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_update_date_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "updates.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U}
    };
    expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, {{"ALPHA"}, {"BRAVO"}}).ok,
           "DBF date-stamping fixture should be created");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "NAME", "OMEGA").ok,
           "record replacement should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "record replacement");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::append_blank_record_to_file(table_path.string()).ok,
           "append should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "record append");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::set_record_deleted_flag(table_path.string(), 1U, true).ok,
           "delete flag update should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "delete flag update");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::truncate_dbf_table_file(table_path.string(), 2U).ok,
           "truncate should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "truncate");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::pack_dbf_table_file(table_path.string()).ok,
           "pack should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "pack");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::add_dbf_table_field(
               table_path.string(), {.name = "STATUS", .type = 'C', .length = 1U}).ok,
           "schema rewrite should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "schema rewrite");

    clear_dbf_last_update_date(table_path);
    expect(copperfin::vfp::zap_dbf_table_file(table_path.string()).ok,
           "zap should succeed for DBF date-stamping coverage");
    expect_dbf_last_update_date(table_path, "zap");

    fs::remove_all(temp_dir, ignored);
}

// #5534 (index-rebuild half): mark_dbf_table_has_production_index() sets
// table_flags bit 0x01 (DbfHeader::has_production_index()) -- real VFP9
// was found to require this bit set before it will resolve
// `SET ORDER TO TAG ... OF <cdx>` against a table, even when the CDX
// file is named explicitly (see docs/77). This codebase's own DBF
// writers otherwise always leave table_flags at 0.
void test_mark_dbf_table_has_production_index_sets_header_bit() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_production_index_flag_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "indexed.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U}
    };
    expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, {{"ALPHA"}, {"BRAVO"}}).ok,
           "production-index-flag fixture should be created");

    const auto before = copperfin::vfp::parse_dbf_header_from_file(table_path.string());
    expect(before.ok, "the DBF fixture should parse before setting the flag: " + before.error);
    expect(!before.header.has_production_index(), "a freshly created table should not already have the production-index flag set");

    const auto mark_result = copperfin::vfp::mark_dbf_table_has_production_index(table_path.string());
    expect(mark_result.ok, "mark_dbf_table_has_production_index should succeed: " + mark_result.error);

    const auto after = copperfin::vfp::parse_dbf_header_from_file(table_path.string());
    expect(after.ok, "the DBF fixture should still parse after setting the flag: " + after.error);
    expect(after.header.has_production_index(), "mark_dbf_table_has_production_index should set the has_production_index flag");
    expect(after.header.record_count == before.header.record_count, "setting the production-index flag should not change the record count");

    fs::remove_all(temp_dir, ignored);
}

void test_character_and_varchar_fields_preserve_leading_whitespace_on_write() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_leading_space_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "leading_space.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "CVAL", .type = 'C', .length = 8U},
        {.name = "VVAL", .type = 'V', .length = 9U}
    };
    const std::vector<std::vector<std::string>> records{
        {" ALPHA", " V-ONE"},
        {" BRAVO", " V-TWO"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "#3676: create_dbf_table_file should preserve leading whitespace in C/V fields");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "#3676: DBF with leading-space C/V values should remain readable after creation");
    if (parse_result.ok && parse_result.table.records.size() == 2U && parse_result.table.records[0].values.size() >= 2U) {
        expect(parse_result.table.records[0].values[0].display_value == " ALPHA",
               "#3676: created C fields should preserve leading whitespace");
        expect(parse_result.table.records[0].values[1].display_value == " V-ONE",
               "#3676: created V fields should preserve leading whitespace");
    }

    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "CVAL", " CHARLIE").ok,
           "#3676: replace_record_field_value should preserve leading whitespace in C fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "VVAL", " V-THREE").ok,
           "#3676: replace_record_field_value should preserve leading whitespace in V fields");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "#3676: DBF with leading-space mutations should remain readable");
    if (parse_result.ok && parse_result.table.records.size() == 2U && parse_result.table.records[1].values.size() >= 2U) {
        expect(parse_result.table.records[1].values[0].display_value == " CHARLIE",
               "#3676: replaced C fields should preserve leading whitespace");
        expect(parse_result.table.records[1].values[1].display_value == " V-THREE",
               "#3676: replaced V fields should preserve leading whitespace");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_string_fields_store_literal_null_text() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_literal_null_text_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "literal_null_text.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "CVAL", .type = 'C', .length = 8U},
        {.name = "VVAL", .type = 'V', .length = 8U},
        {.name = "QVAL", .type = 'Q', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{
        {"null", "NULL", " null "}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "#3675: create_dbf_table_file should store literal null text in string-bearing fields");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "#3675: DBF with literal null text should remain readable after creation");
    if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 3U) {
        expect(parse_result.table.records[0].values[0].display_value == "null",
               "#3675: C fields should keep literal null text");
        expect(parse_result.table.records[0].values[1].display_value == "NULL",
               "#3675: V fields should keep literal null text");
        expect(parse_result.table.records[0].values[2].display_value == " null ",
               "#3675: Q fields should keep literal null text");
    }

    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "CVAL", "NULL").ok,
           "#3675: replace_record_field_value should preserve literal NULL in C fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "VVAL", "null").ok,
           "#3675: replace_record_field_value should preserve literal null in V fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "QVAL", "NULL").ok,
           "#3675: replace_record_field_value should preserve literal NULL in Q fields");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "#3675: DBF with literal null text should remain readable after replacement");
    if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 3U) {
        expect(parse_result.table.records[0].values[0].display_value == "NULL",
               "#3675: replaced C fields should keep literal NULL text");
        expect(parse_result.table.records[0].values[1].display_value == "null",
               "#3675: replaced V fields should keep literal null text");
        expect(parse_result.table.records[0].values[2].display_value == "NULL",
               "#3675: replaced Q fields should keep literal NULL text");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_character_fields_preserve_embedded_nuls() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_nul_padding_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "nul_padding.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 12U}
    };
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        table_path.string(),
        fields,
        {{" path.scx"}});
    expect(create_result.ok, "setup should create a Character field for embedded-NUL coverage");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "embedded-NUL Character table should initially be readable");
    if (!parse_result.ok || parse_result.table.records.empty() || parse_result.table.fields.empty()) {
        fs::remove_all(temp_dir, ignored);
        return;
    }

    const auto field = std::find_if(
        parse_result.table.fields.begin(),
        parse_result.table.fields.end(),
        [](const copperfin::vfp::DbfFieldDescriptor& candidate) {
            return candidate.name == "NAME";
        });
    expect(field != parse_result.table.fields.end(), "embedded-NUL fixture should expose the NAME field");
    if (field == parse_result.table.fields.end()) {
        fs::remove_all(temp_dir, ignored);
        return;
    }

    auto bytes = read_binary_file(table_path);
    const std::size_t field_offset =
        parse_result.table.header.header_length + field->offset;
    expect(field_offset + field->length <= bytes.size(), "embedded-NUL fixture should contain the complete NAME field");
    if (field_offset + field->length <= bytes.size()) {
        std::fill(
            bytes.begin() + static_cast<std::ptrdiff_t>(field_offset + 9U),
            bytes.begin() + static_cast<std::ptrdiff_t>(field_offset + field->length),
            static_cast<std::uint8_t>(0U));
        expect(write_binary_file(table_path, bytes), "embedded-NUL fixture should be writable");
    }

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "embedded-NUL Character table should remain readable");
    if (parse_result.ok && !parse_result.table.records.empty() && !parse_result.table.records[0].values.empty()) {
        expect(parse_result.table.records[0].values[0].display_value == std::string{" path.scx\0\0\0", 12U},
               "Character decoding should preserve embedded NUL bytes while removing only ASCII-space padding");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_create_dbf_table_file_rejects_duplicate_field_names() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_duplicate_field_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "duplicate_fields.dbf";
    const auto catalog_root = copperfin::localization::resolve_catalog_root();
    const auto english_catalog = copperfin::localization::load_catalogs(catalog_root, "en-US");
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U},
        {.name = " name ", .type = 'N', .length = 3U}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, {});
    expect(!create_result.ok, "#3678: create_dbf_table_file should reject duplicate field names");
    expect(
        create_result.error == english_catalog.translate("Vfp.DbfTable.Error.TargetFieldExists"),
        "#3678: duplicate create_dbf_table_file field names should reuse the standard TargetFieldExists error");
    expect(!fs::exists(table_path), "#3678: duplicate field-name rejection should not leave a partial DBF on disk");

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_schema_writes_enforce_field_name_boundaries() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_serialized_field_collision_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const auto catalog_root = copperfin::localization::resolve_catalog_root();
    const auto english_catalog = copperfin::localization::load_catalogs(catalog_root, "en-US");
    const std::string duplicate_error =
        english_catalog.translate("Vfp.DbfTable.Error.TargetFieldExists");
    const auto too_long_error = [&](const std::string& field_name) {
        return english_catalog.translate(
            "Vfp.DbfTable.Error.FreeTableFieldNameTooLong",
            {{"fieldName", field_name}, {"maxBytes", "10"}});
    };

    const fs::path boundary_path = temp_dir / "vfp_boundary_fields.dbf";
    const auto boundary_result = copperfin::vfp::create_dbf_table_file(
        boundary_path.string(),
        {
            {.name = "ABCDEFGHIJ", .type = 'C', .length = 1U},
            {.name = "KLMNOPQRST", .type = 'C', .length = 1U},
        },
        {});
    expect(boundary_result.ok, "#4028: distinct 10-byte VFP9 field names should remain valid");
    const auto boundary_parse = copperfin::vfp::parse_dbf_table_from_file(boundary_path.string(), 0U);
    expect(boundary_parse.ok && boundary_parse.table.fields.size() == 2U &&
               boundary_parse.table.fields[0U].name == "ABCDEFGHIJ" &&
               boundary_parse.table.fields[1U].name == "KLMNOPQRST",
           "#4028: VFP9 boundary-length DBF field names should round trip exactly");

    const std::string code_page_boundary_name =
        std::string("ABCDEFGHI") + static_cast<char>(0xD1);
    const fs::path code_page_boundary_path = temp_dir / "code_page_boundary_field.dbf";
    const auto code_page_boundary_result = copperfin::vfp::create_dbf_table_file(
        code_page_boundary_path.string(),
        {{.name = code_page_boundary_name, .type = 'C', .length = 1U}},
        {});
    expect(code_page_boundary_result.ok,
           "#4034: a free-table field name containing exactly 10 code-page bytes should remain valid");
    const auto code_page_boundary_parse =
        copperfin::vfp::parse_dbf_table_from_file(code_page_boundary_path.string(), 0U);
    expect(code_page_boundary_parse.ok && code_page_boundary_parse.table.fields.size() == 1U &&
               code_page_boundary_parse.table.fields[0U].name == code_page_boundary_name,
           "#4034: the writer should preserve all 10 code-page bytes in a boundary-length name");

    const fs::path overlong_path = temp_dir / "overlong_fields.dbf";
    const auto overlong_result = copperfin::vfp::create_dbf_table_file(
        overlong_path.string(),
        {
            {.name = "ABCDEFGHIJK", .type = 'M', .length = 4U},
            {.name = "OTHER", .type = 'C', .length = 1U},
        },
        {});
    expect(!overlong_result.ok,
           "#4034: create_dbf_table_file should reject names beyond the VFP9 10-byte limit");
    expect(overlong_result.error == too_long_error("ABCDEFGHIJK"),
           "#4034: over-limit field names should use the localized byte-limit error");
    expect(!fs::exists(overlong_path) && !fs::exists(overlong_path.parent_path() / "overlong_fields.fpt"),
           "#4034: over-limit memo schemas should not create DBF or FPT output");
    expect(!fs::exists(overlong_path.string() + ".cptmp") &&
               !fs::exists(overlong_path.string() + ".cpbak"),
           "#4034: direct over-limit rejection should leave no staged DBF artifacts");

    const fs::path add_path = temp_dir / "add_collision.dbf";
    const auto add_fixture = copperfin::vfp::create_dbf_table_file(
        add_path.string(),
        {
            {.name = "ABCDEFGHIJ", .type = 'C', .length = 2U},
            {.name = "OTHER", .type = 'C', .length = 2U},
        },
        {{"A", "B"}});
    expect(add_fixture.ok, "#4028: ADD collision fixture should be created");
    const std::vector<std::uint8_t> add_bytes_before = read_binary_file(add_path);
    const auto add_result = copperfin::vfp::add_dbf_table_field(
        add_path.string(),
        {.name = "abcdefghij", .type = 'C', .length = 1U});
    expect(!add_result.ok && add_result.error == duplicate_error,
           "#4028: ADD should reject a field name that collides after serialization");
    const auto overlong_add_result = copperfin::vfp::add_dbf_table_field(
        add_path.string(),
        {.name = "ABCDEFGHIJK", .type = 'C', .length = 1U});
    expect(!overlong_add_result.ok &&
               overlong_add_result.error == too_long_error("ABCDEFGHIJK"),
           "#4034: ADD should reject an over-limit field before rewriting the table");
    expect(read_binary_file(add_path) == add_bytes_before,
           "#4028/#4034: rejected ADD names should preserve the original DBF bytes");
    expect(!fs::exists(add_path.string() + ".cptmp") &&
               !fs::exists(add_path.string() + ".cpbak"),
           "#4028: rejected ADD collisions should leave no staged write artifacts");

    fs::remove_all(temp_dir, ignored);
}

void test_record_field_updates_match_descriptor_names_case_insensitively() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_field_case_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "mixed_case.dbf";
    const fs::path memo_path = temp_dir / "mixed_case.fpt";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "CuStOmEr", .type = 'C', .length = 10U},
        {.name = "NoTeS", .type = 'M', .length = 4U}
    };
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        table_path.string(), fields, {{"ALPHA", "First"}});
    expect(create_result.ok, "#3984: mixed-case descriptor fixture should be created");

    const std::vector<std::uint8_t> original_table_bytes = read_binary_file(table_path);
    expect(copperfin::vfp::replace_record_field_value(
               table_path.string(), 0U, "customer", "BRAVO").ok,
           "#3984: lowercase API field names should match mixed-case descriptors");
    expect(copperfin::vfp::replace_record_field_value(
               table_path.string(), 0U, "CUSTOMER", "CHARLIE").ok,
           "#3984: uppercase API field names should match mixed-case descriptors");
    expect(copperfin::vfp::replace_record_field_value(
               table_path.string(), 0U, "cUsToMeR", "DELTA").ok,
           "#3984: mixed-case API field names should match differently cased descriptors");
    expect(copperfin::vfp::replace_record_field_value_additive(
               table_path.string(), 0U, "nOtEs", "-second").ok,
           "#3984: additive memo updates should match descriptor names case-insensitively");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
    expect(parse_result.ok && parse_result.table.fields.size() == 2U &&
               parse_result.table.records.size() == 1U,
           "#3984: case-insensitively updated table should remain readable");
    if (parse_result.ok && parse_result.table.fields.size() == 2U &&
        parse_result.table.records.size() == 1U) {
        expect(parse_result.table.fields[0U].name == "CuStOmEr" &&
                   parse_result.table.fields[1U].name == "NoTeS",
               "#3984: updates should preserve on-disk descriptor spelling");
        expect(parse_result.table.records[0U].values[0U].display_value == "DELTA" &&
                   parse_result.table.records[0U].values[1U].display_value == "First-second",
               "#3984: case-insensitive ordinary and additive updates should persist values");
    }

    const std::vector<std::uint8_t> updated_table_bytes = read_binary_file(table_path);
    const std::size_t descriptor_begin = 32U;
    const std::size_t descriptor_end = descriptor_begin + (fields.size() * 32U);
    expect(original_table_bytes.size() >= descriptor_end && updated_table_bytes.size() >= descriptor_end &&
               std::equal(
                   original_table_bytes.begin() + static_cast<std::ptrdiff_t>(descriptor_begin),
                   original_table_bytes.begin() + static_cast<std::ptrdiff_t>(descriptor_end),
                   updated_table_bytes.begin() + static_cast<std::ptrdiff_t>(descriptor_begin)),
           "#3984: field updates should leave descriptor bytes unchanged");

    const std::vector<std::uint8_t> table_before_unknown = read_binary_file(table_path);
    const std::vector<std::uint8_t> memo_before_unknown = read_binary_file(memo_path);
    const auto unknown_result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "missing", "DELTA");
    const auto active_catalog = copperfin::localization::load_catalogs(
        copperfin::localization::resolve_catalog_root(),
        copperfin::localization::select_locale());
    expect(!unknown_result.ok &&
               unknown_result.error == active_catalog.translate(
                   "Vfp.DbfTable.Error.TargetFieldNotFoundInTable"),
           "#3984: unknown fields should retain the localized diagnostic contract");
    expect(read_binary_file(table_path) == table_before_unknown &&
               read_binary_file(memo_path) == memo_before_unknown,
           "#3984: unknown-field rejection should leave DBF/FPT bytes unchanged");

    const fs::path ambiguous_path = temp_dir / "ambiguous.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> ambiguous_fields{
        {.name = "NAME", .type = 'C', .length = 10U},
        {.name = "OTHER", .type = 'C', .length = 10U}
    };
    expect(copperfin::vfp::create_dbf_table_file(
               ambiguous_path.string(), ambiguous_fields, {{"ALPHA", "BRAVO"}}).ok,
           "#3984: ambiguous-descriptor fixture should start as a valid DBF");
    std::vector<std::uint8_t> ambiguous_bytes = read_binary_file(ambiguous_path);
    expect(ambiguous_bytes.size() >= 75U,
           "#3984: ambiguous-descriptor fixture should contain two complete descriptors");
    if (ambiguous_bytes.size() >= 75U) {
        std::fill(
            ambiguous_bytes.begin() + 64,
            ambiguous_bytes.begin() + 75,
            static_cast<std::uint8_t>(0U));
        write_ascii(ambiguous_bytes, 64U, "name");
        expect(write_binary_file(ambiguous_path, ambiguous_bytes),
               "#3984: fixture should install a case-fold-ambiguous descriptor name");
    }
    const std::vector<std::uint8_t> ambiguous_before_write = read_binary_file(ambiguous_path);
    const auto ambiguous_result = copperfin::vfp::replace_record_field_value(
        ambiguous_path.string(), 0U, "NaMe", "DELTA");
    expect(!ambiguous_result.ok,
           "#3984: writes should fail closed when multiple descriptors case-fold to the target");
    expect(read_binary_file(ambiguous_path) == ambiguous_before_write,
           "#3984: ambiguous descriptor rejection should preserve every DBF byte");

    fs::remove_all(temp_dir, ignored);
}

void test_missing_field_diagnostic_uses_active_locale() {
    namespace fs = std::filesystem;
    expect(copperfin::localization::select_locale() == "qps-ploc",
           "#3984: isolated diagnostic probe should start in the pseudo-locale");

    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_active_locale_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "localized_missing_field.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U}
    };
    expect(copperfin::vfp::create_dbf_table_file(
               table_path.string(), fields, {{"ALPHA"}}).ok,
           "#3984: isolated diagnostic probe should create its DBF fixture");

    const auto result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "missing", "BRAVO");
    const auto pseudo_catalog = copperfin::localization::load_catalogs(
        copperfin::localization::resolve_catalog_root(), "qps-ploc");
    const auto english_catalog = copperfin::localization::load_catalogs(
        copperfin::localization::resolve_catalog_root(), "en-US");
    expect(!result.ok &&
               result.error == pseudo_catalog.translate(
                   "Vfp.DbfTable.Error.TargetFieldNotFoundInTable"),
           "#3984: missing-field writes should use the active pseudo-locale catalog");
    expect(result.error != english_catalog.translate(
               "Vfp.DbfTable.Error.TargetFieldNotFoundInTable"),
           "#3984: pseudo-locale diagnostic probe should not fall back to English");

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_table_default_catalog_refreshes_when_locale_changes() {
    namespace fs = std::filesystem;
    ScopedEnvironmentValue locale_override("COPPERFIN_LOCALE");
    locale_override.set("en-US");

    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_locale_refresh_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "localized_refresh.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U}
    };
    expect(copperfin::vfp::create_dbf_table_file(
               table_path.string(), fields, {{"ALPHA"}}).ok,
           "#4360: locale-refresh fixture should create its DBF table");

    const auto english_result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "missing", "BRAVO");
    locale_override.set("es-419");
    const auto spanish_result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "missing", "BRAVO");
    locale_override.set("qps-ploc");
    const auto pseudo_result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "missing", "BRAVO");

    const auto catalog_root = copperfin::localization::resolve_catalog_root();
    const auto english_catalog = copperfin::localization::load_catalogs(catalog_root, "en-US");
    const auto spanish_catalog = copperfin::localization::load_catalogs(catalog_root, "es-419");
    const auto pseudo_catalog = copperfin::localization::load_catalogs(catalog_root, "qps-ploc");
    constexpr std::string_view key = "Vfp.DbfTable.Error.TargetFieldNotFoundInTable";
    expect(!english_result.ok && english_result.error == english_catalog.translate(key),
           "#4360: default DBF-table diagnostics should begin in en-US");
    expect(!spanish_result.ok && spanish_result.error == spanish_catalog.translate(key),
           "#4360: default DBF-table diagnostics should refresh to es-419");
    expect(!pseudo_result.ok && pseudo_result.error == pseudo_catalog.translate(key),
           "#4360: default DBF-table diagnostics should refresh to qps-ploc");
    expect(english_result.error != spanish_result.error &&
               spanish_result.error != pseudo_result.error,
           "#4360: locale refresh should not reuse the prior DBF-table diagnostic text");

    fs::remove_all(temp_dir, ignored);
}

void test_schema_rewrites_preserve_code_page_marks() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_schema_code_page_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "marked.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 24U},
        {.name = "NOTES", .type = 'M', .length = 4U}
    };
    const auto create_result = copperfin::vfp::create_dbf_table_file(
        table_path.string(), fields, {{"", ""}});
    expect(create_result.ok, "marked schema fixture should be created");

    {
        std::fstream output(table_path, std::ios::binary | std::ios::in | std::ios::out);
        output.seekp(29U);
        output.put(static_cast<char>(0x03U));
    }
    const auto name_result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "NAME", "caf\xC3\xA9");
    const auto notes_result = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "NOTES", "na\xC3\xAFve");
    expect(name_result.ok && notes_result.ok, "marked schema fixture text should be writable");

    const auto expect_marked_text = [&](const std::string& stage) {
        const auto header = copperfin::vfp::parse_dbf_header_from_file(table_path.string());
        const auto table = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
        expect(header.ok && header.header.code_page_mark == 0x03U,
               stage + " should preserve the CP1252 header mark");
        expect(table.ok && table.table.records.size() == 1U,
               stage + " should remain readable");
        if (table.ok && !table.table.records.empty()) {
            const auto field_value = [&](const std::string& field_name) {
                const auto value = std::find_if(
                    table.table.records.front().values.begin(),
                    table.table.records.front().values.end(),
                    [&](const copperfin::vfp::DbfRecordValue& candidate) {
                        return candidate.field_name == field_name;
                    });
                return value == table.table.records.front().values.end() ? nullptr : &*value;
            };
            const auto* name = field_value("NAME");
            const auto* notes = field_value("NOTES");
            expect(name != nullptr && name->display_value == "caf\xC3\xA9",
                   stage + " should preserve decoded character text");
            expect(notes != nullptr && notes->display_value == "na\xC3\xAFve",
                   stage + " should preserve decoded memo text");
        }
    };

    expect(copperfin::vfp::add_dbf_table_field(
               table_path.string(), {.name = "EXTRA", .type = 'C', .length = 8U}).ok,
           "ADD COLUMN should succeed on a marked table");
    expect_marked_text("ADD COLUMN");
    expect(copperfin::vfp::drop_dbf_table_field(table_path.string(), "EXTRA").ok,
           "DROP COLUMN should succeed on a marked table");
    expect_marked_text("DROP COLUMN");
    expect(copperfin::vfp::alter_dbf_table_field(
               table_path.string(), {.name = "NAME", .type = 'C', .length = 32U}).ok,
           "ALTER COLUMN should succeed on a marked table");
    expect_marked_text("ALTER COLUMN");

    fs::remove_all(temp_dir, ignored);
}

void test_indexed_table_mutations_succeed_with_production_flags_and_companions() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_index_guard_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const auto write_people_table = [](const fs::path& path, std::uint8_t table_flags) {
        std::vector<std::uint8_t> table_bytes(97U + (2U * 14U) + 1U, 0U);
        table_bytes[0] = 0x30U;
        write_le_u32(table_bytes, 4U, 2U);
        write_le_u16(table_bytes, 8U, 97U);
        write_le_u16(table_bytes, 10U, 14U);
        table_bytes[28U] = table_flags;

        write_field_descriptor(table_bytes, 32U, "NAME", 'C', 1U, 10U);
        write_field_descriptor(table_bytes, 64U, "AGE", 'N', 11U, 3U);
        table_bytes[96U] = 0x0DU;

        table_bytes[97U] = 0x20U;
        write_ascii(table_bytes, 98U, "ALPHA     ");
        write_ascii(table_bytes, 108U, " 10");

        table_bytes[111U] = 0x20U;
        write_ascii(table_bytes, 112U, "BRAVO     ");
        write_ascii(table_bytes, 122U, " 20");
        table_bytes.back() = 0x1AU;

        std::ofstream output(path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()), static_cast<std::streamsize>(table_bytes.size()));
    };

    const fs::path flagged_table_path = temp_dir / "flagged.dbf";
    write_people_table(flagged_table_path, 0x01U);
    const auto flagged_replace = copperfin::vfp::replace_record_field_value(flagged_table_path.string(), 0U, "NAME", "OMEGA");
    expect(flagged_replace.ok, "replace_record_field_value should support DBFs marked with production indexes");

    const auto flagged_append = copperfin::vfp::append_blank_record_to_file(flagged_table_path.string());
    expect(flagged_append.ok, "append_blank_record_to_file should support DBFs marked with production indexes");
    expect(flagged_append.record_count == 3U, "indexed append should update the record count");

    const auto flagged_delete = copperfin::vfp::set_record_deleted_flag(flagged_table_path.string(), 0U, true);
    expect(flagged_delete.ok, "set_record_deleted_flag should support DELETE-style writes on production-index DBFs");

    const auto flagged_recall = copperfin::vfp::set_record_deleted_flag(flagged_table_path.string(), 0U, false);
    expect(flagged_recall.ok, "set_record_deleted_flag should support RECALL-style writes on production-index DBFs");

    const auto flagged_parse = copperfin::vfp::parse_dbf_table_from_file(flagged_table_path.string(), 5U);
    expect(flagged_parse.ok, "production-flagged DBFs should remain readable after mutation writes");
    expect(flagged_parse.table.records.size() == 3U, "production-flagged DBFs should expose appended records after mutation writes");
    if (flagged_parse.table.records.size() == 3U) {
        expect(flagged_parse.table.records[0].values[0].display_value == "OMEGA", "indexed mutation should persist REPLACE writes");
        expect(!flagged_parse.table.records[0].deleted, "RECALL should clear indexed-table tombstones");
    }

    const fs::path companion_table_path = temp_dir / "companion.dbf";
    const fs::path companion_cdx_path = temp_dir / "companion.cdx";
    write_people_table(companion_table_path, 0x00U);
    {
        std::ofstream output(companion_cdx_path, std::ios::binary);
        output << "synthetic companion index";
    }
    const auto companion_append = copperfin::vfp::append_blank_record_to_file(companion_table_path.string());
    expect(companion_append.ok, "append_blank_record_to_file should support DBFs with a same-base companion CDX");
    expect(companion_append.record_count == 3U, "companion-CDX append should update the record count");

    const auto companion_replace = copperfin::vfp::replace_record_field_value(companion_table_path.string(), 1U, "NAME", "CHARLIE");
    expect(companion_replace.ok, "replace_record_field_value should support DBFs with a same-base companion CDX");

    const auto companion_parse = copperfin::vfp::parse_dbf_table_from_file(companion_table_path.string(), 5U);
    expect(companion_parse.ok, "companion-CDX DBFs should remain readable after mutation writes");
    expect(companion_parse.table.records.size() == 3U, "companion-CDX DBFs should expose appended records after mutation writes");
    if (companion_parse.table.records.size() >= 2U) {
        expect(companion_parse.table.records[1].values[0].display_value == "CHARLIE", "companion-CDX mutation should persist REPLACE writes");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_integer_field_create_replace_and_append_round_trip() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_integer_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "numbers.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U},
        {.name = "COUNT", .type = 'I', .length = 4U}
    };
    const std::vector<std::vector<std::string>> records{
        {"ALPHA", "10"},
        {"BRAVO", "-20"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "create_dbf_table_file should support Integer (I) fields");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "Integer-backed DBFs should remain readable after creation");
    expect(parse_result.table.records.size() == 2U, "Integer-backed DBFs should expose created rows");
    if (parse_result.table.records.size() == 2U) {
        expect(parse_result.table.records[0].values[1].display_value == "10", "created Integer fields should round-trip positive values");
        expect(parse_result.table.records[1].values[1].display_value == "-20", "created Integer fields should round-trip negative values");
    }

    const auto replace_result = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "COUNT", "21");
    expect(replace_result.ok, "replace_record_field_value should support Integer (I) fields");

    const auto append_result = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(append_result.ok, "append_blank_record_to_file should support Integer (I) fields");
    expect(append_result.record_count == 3U, "Integer-backed append_blank_record_to_file should grow the record count");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "Integer-backed DBFs should remain readable after mutation");
    expect(parse_result.table.records.size() == 3U, "Integer-backed DBFs should expose appended rows");
    if (parse_result.table.records.size() == 3U) {
        expect(parse_result.table.records[1].values[1].display_value == "21", "Integer field replacements should persist");
        expect(parse_result.table.records[2].values[0].display_value.empty(), "blank appended character fields beside Integer fields should start empty");
        expect(parse_result.table.records[2].values[1].display_value == "0", "blank appended Integer fields should initialize to zero");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_currency_and_datetime_field_round_trip() {
    const std::locale grouping_locale(std::locale::classic(), new comma_decimal_numpunct());
    scoped_global_locale locale_guard(grouping_locale);
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_currency_datetime_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "ledger.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U},
        {.name = "BALANCE", .type = 'Y', .length = 8U},
        {.name = "STAMP", .type = 'T', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{
        {"ALPHA", "123.4500", "julian:2460401 millis:12345"},
        {"BRAVO", "-2.5000", "julian:2460402 millis:67890"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "create_dbf_table_file should support Currency (Y) and DateTime (T) fields");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "Currency/DateTime-backed DBFs should remain readable after creation");
    expect(parse_result.table.records.size() == 2U, "Currency/DateTime-backed DBFs should expose created rows");
    if (parse_result.table.records.size() == 2U) {
        expect(parse_result.table.records[0].values[1].display_value == "123.4500", "created Currency fields should preserve four-decimal formatting");
        expect(parse_result.table.records[0].values[2].display_value == "julian:2460401 millis:12345", "created DateTime fields should round-trip through the shared storage contract");
        expect(parse_result.table.records[1].values[1].display_value == "-2.5000", "negative Currency fields should round-trip");
    }

    const auto replace_currency = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "BALANCE", "42.0001");
    expect(replace_currency.ok, "replace_record_field_value should support Currency (Y) fields");

    const auto replace_datetime = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "STAMP", "julian:2460403 millis:222");
    expect(replace_datetime.ok, "replace_record_field_value should support DateTime (T) fields");

    const auto append_result = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(append_result.ok, "append_blank_record_to_file should support Currency/DateTime-backed tables");
    expect(append_result.record_count == 3U, "Currency/DateTime append_blank_record_to_file should grow the record count");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "Currency/DateTime-backed DBFs should remain readable after mutation");
    expect(parse_result.table.records.size() == 3U, "Currency/DateTime-backed DBFs should expose appended rows");
    if (parse_result.table.records.size() == 3U) {
        expect(parse_result.table.records[1].values[1].display_value == "42.0001", "Currency field replacements should persist");
        expect(parse_result.table.records[1].values[2].display_value == "julian:2460403 millis:222", "DateTime field replacements should persist");
        expect(parse_result.table.records[2].values[1].display_value == "0.0000", "blank appended Currency fields should initialize to zero");
        expect(parse_result.table.records[2].values[2].display_value == "julian:0 millis:0", "blank appended DateTime fields should initialize to zero storage");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_currency_display_ignores_grouping_locale() {
    const std::locale grouping_locale(std::locale::classic(), new comma_decimal_numpunct());
    scoped_global_locale locale_guard(grouping_locale);
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_currency_locale_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "currency_locale.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "POSITIVE", .type = 'Y', .length = 8U},
        {.name = "NEGATIVE", .type = 'Y', .length = 8U},
        {.name = "ZERO", .type = 'Y', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{
        {"12345.6789", "-23456.5000", "0.0000"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "#4839: currency locale fixture should be created");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "#4839: currency locale fixture should remain readable");
    if (parse_result.ok && parse_result.table.records.size() == 1U) {
        const auto& values = parse_result.table.records[0].values;
        expect(values[0].display_value == "12345.6789", "#4839: DBF positive currency display should not group digits");
        expect(values[1].display_value == "-23456.5000", "#4839: DBF negative currency display should remain period-decimal");
        expect(values[2].display_value == "0.0000", "#4839: DBF zero currency display should preserve four fractional digits");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_double_field_create_replace_and_append_round_trip() {
    const std::locale comma_locale(std::locale::classic(), new comma_decimal_numpunct());
    scoped_global_locale locale_guard(comma_locale);
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_double_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "metrics.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NAME", .type = 'C', .length = 10U},
        {.name = "SCORE", .type = 'B', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{
        {"ALPHA", "10.5"},
        {"BRAVO", "-2.25"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "create_dbf_table_file should support Double (B) fields");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "Double-backed DBFs should remain readable after creation");
    expect(parse_result.table.records.size() == 2U, "Double-backed DBFs should expose created rows");
    if (parse_result.table.records.size() == 2U) {
        expect(parse_result.table.records[0].values[1].display_value == "10.5", "created Double fields should round-trip positive values");
        expect(parse_result.table.records[1].values[1].display_value == "-2.25", "created Double fields should round-trip negative values");
    }

    const auto replace_result = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "SCORE", "21.125");
    expect(replace_result.ok, "replace_record_field_value should support Double (B) fields");

    const auto append_result = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(append_result.ok, "append_blank_record_to_file should support Double (B) fields");
    expect(append_result.record_count == 3U, "Double-backed append_blank_record_to_file should grow the record count");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "Double-backed DBFs should remain readable after mutation");
    expect(parse_result.table.records.size() == 3U, "Double-backed DBFs should expose appended rows");
    if (parse_result.table.records.size() == 3U) {
        expect(parse_result.table.records[1].values[1].display_value == "21.125", "Double field replacements should persist");
        expect(parse_result.table.records[2].values[1].display_value == "0", "blank appended Double fields should initialize to zero");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_append_blank_supports_opaque_field_layouts() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_append_guard_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "unsupported.dbf";
    std::vector<std::uint8_t> table_bytes(97U + 9U + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 65U);
    write_le_u16(table_bytes, 10U, 9U);

    write_field_descriptor(table_bytes, 32U, "VALUE", 'W', 1U, 8U);
    table_bytes[64U] = 0x0DU;
    table_bytes[65U] = 0x20U;
    write_ascii(table_bytes, 66U, "12345678");
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()), static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto append_result = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(append_result.ok, "append_blank_record_to_file should support opaque binary field layouts");
    expect(append_result.record_count == 2U, "opaque-layout append_blank_record_to_file should grow the record count");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "opaque-layout DBFs should remain readable after APPEND BLANK");
    expect(parse_result.table.records.size() == 2U, "opaque-layout DBFs should expose the appended row");
    if (parse_result.ok && parse_result.table.records.size() == 2U && !parse_result.table.records[1U].values.empty()) {
        expect(parse_result.table.records[1U].values[0U].display_value == "0x0000000000000000",
            "blank appended opaque fields should initialize to zero bytes");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_replace_opaque_field_round_trips_hex_payloads() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_opaque_replace_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "opaque.dbf";
    std::vector<std::uint8_t> table_bytes(65U + 9U + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 65U);
    write_le_u16(table_bytes, 10U, 9U);
    write_field_descriptor(table_bytes, 32U, "VALUE", 'W', 1U, 8U);
    table_bytes[64U] = 0x0DU;
    table_bytes[65U] = 0x20U;
    write_ascii(table_bytes, 66U, "12345678");
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()), static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto replace_result = copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "VALUE", "0x4142434445464748");
    expect(replace_result.ok, "replace_record_field_value should support opaque field hex payloads");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "opaque field replacement should leave the DBF readable");
    expect(parse_result.table.records.size() == 1U, "opaque field replacement should preserve record count");
    if (parse_result.ok && parse_result.table.records.size() == 1U && !parse_result.table.records[0U].values.empty()) {
        expect(parse_result.table.records[0U].values[0U].display_value == "0x4142434445464748",
            "opaque field replacement should persist the written hex payload");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_parse_dbf_table_rejects_truncated_visual_asset() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_asset_validation_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "broken.scx";
    std::vector<std::uint8_t> table_bytes(32U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 13U);

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()), static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
    expect(!parse_result.ok, "parse_dbf_table_from_file should reject truncated visual assets");
    expect(parse_result.error == "Table file is shorter than its header length.", "truncated visual assets should report a header-length validation error");

    fs::remove_all(temp_dir, ignored);
}

void test_visual_asset_memo_sidecar_repair_round_trip() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_asset_repair_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "designer.scx";
    const fs::path memo_path = temp_dir / "designer.sct";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "OBJNAME", .type = 'C', .length = 12U},
        {.name = "PROPERTIES", .type = 'M', .length = 4U}
    };
    const std::vector<std::vector<std::string>> records{
        {"txtTitle", "Left = 10\r\nTop = 20\r\n"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "create_dbf_table_file should support SCX/SCT-style memo assets");
    expect(fs::exists(memo_path), "SCX-backed table creation should emit the SCT sidecar");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
    expect(parse_result.ok, "synthetic SCX/SCT assets should parse before repair");
    if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 2U) {
        expect(parse_result.table.records[0].values[1].display_value.find("Left = 10") != std::string::npos,
               "synthetic SCX/SCT assets should round-trip the initial memo payload");
    }

    {
        std::vector<std::uint8_t> broken_memo(8U, 0U);
        std::ofstream output(memo_path, std::ios::binary | std::ios::trunc);
        output.write(reinterpret_cast<const char*>(broken_memo.data()), static_cast<std::streamsize>(broken_memo.size()));
    }

    const auto replace_result = copperfin::vfp::replace_record_field_value(
        table_path.string(),
        0U,
        "PROPERTIES",
        "Left = 25\r\nTop = 20\r\nWidth = 40\r\n");
    expect(replace_result.ok, "replace_record_field_value should repair an invalid SCT sidecar while updating memo-backed asset fields");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
    expect(parse_result.ok, "synthetic SCX/SCT assets should parse after memo-sidecar repair");
    if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 2U) {
        expect(parse_result.table.records[0].values[1].display_value.find("Left = 25") != std::string::npos,
               "memo-sidecar repair should preserve the updated asset memo payload");
        expect(parse_result.table.records[0].values[1].display_value.find("Width = 40") != std::string::npos,
               "memo-sidecar repair should keep the rewritten multi-line asset memo content readable");
    }

    const auto repaired_memo_bytes = read_binary_file(memo_path);
    expect(repaired_memo_bytes.size() >= 1024U, "memo-sidecar repair should rebuild a valid SCT allocation block");

    fs::remove_all(temp_dir, ignored);
}

void test_memo_replace_recovers_directory_sidecar_path() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_memo_rollback_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "rollback.dbf";
    const fs::path memo_path = temp_dir / "rollback.fpt";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "TITLE", .type = 'C', .length = 12U},
        {.name = "BODY", .type = 'M', .length = 4U}
    };
    const std::vector<std::vector<std::string>> records{
        {"FIRST", "Initial memo payload"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "setup should create a memo-backed table for rollback validation");
    fs::remove(memo_path, ignored);
    fs::create_directories(memo_path, ignored);

    const auto replace_result = copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "BODY", "Updated payload should rollback");
    expect(replace_result.ok, "memo replacement should recover when the sidecar path is an unexpected directory");
    expect(fs::is_regular_file(memo_path), "memo replacement should restore a regular memo sidecar file");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "table should remain readable after recovering the memo sidecar path");
    if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 2U) {
        expect(parse_result.table.records[0].values[1].display_value == "Updated payload should rollback", "memo replacement should persist the updated payload after recovery");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_replace_field_value_accepts_null_token_for_nonstring_types() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_null_token_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "nullable.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "NVAL", .type = 'N', .length = 6U},
        {.name = "LVAL", .type = 'L', .length = 1U},
        {.name = "DVAL", .type = 'D', .length = 8U},
        {.name = "BVAL", .type = 'B', .length = 8U},
        {.name = "IVAL", .type = 'I', .length = 4U},
        {.name = "YVAL", .type = 'Y', .length = 8U},
        {.name = "TVAL", .type = 'T', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{
        {"123", "true", "2026-04-12", "3.5", "7", "8.1250", "julian:2460412 millis:777"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "setup should create a non-string table for NULL-token mutation tests");

    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "NVAL", "NULL").ok, "NULL token should be accepted for N fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "LVAL", "NULL").ok, "NULL token should be accepted for L fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "DVAL", "NULL").ok, "NULL token should be accepted for D fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "BVAL", "NULL").ok, "NULL token should be accepted for B fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "IVAL", "NULL").ok, "NULL token should be accepted for I fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "YVAL", "NULL").ok, "NULL token should be accepted for Y fields");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "TVAL", "NULL").ok, "NULL token should be accepted for T fields");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "NULL-token mutated table should remain readable");
    if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 7U) {
        expect(parse_result.table.records[0].values[0].display_value.empty(), "N NULL token should clear numeric storage");
        expect(parse_result.table.records[0].values[1].display_value == "?", "L NULL token should set unknown logical marker");
        expect(parse_result.table.records[0].values[2].display_value.empty(), "D NULL token should clear date storage");
        expect(parse_result.table.records[0].values[3].display_value == "0", "B NULL token should zero double storage");
        expect(parse_result.table.records[0].values[4].display_value == "0", "I NULL token should zero integer storage");
        expect(parse_result.table.records[0].values[5].display_value == "0.0000", "Y NULL token should zero currency storage");
        expect(parse_result.table.records[0].values[6].display_value == "julian:0 millis:0", "T NULL token should zero datetime storage");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_varchar_and_varbinary_field_round_trip() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_vq_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "vq.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "TITLE", .type = 'C', .length = 10U},
        {.name = "VCOL", .type = 'V', .length = 9U},
        {.name = "QCOL", .type = 'Q', .length = 9U}
    };
    const std::vector<std::vector<std::string>> records{
        {"ALPHA", "  A  ", "Q_ONE"},
        {"BRAVO", "V-TWO", "Q_TWO"}
    };

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "create_dbf_table_file should support V/Q fields");

    auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "V/Q-backed DBFs should remain readable after creation");
    if (parse_result.ok && parse_result.table.records.size() == 2U && parse_result.table.records[0].values.size() >= 3U) {
        expect(parse_result.table.records[0].values[1].display_value == "  A  ",
               "#6650: created V fields should preserve significant leading and trailing spaces");
        expect(parse_result.table.records[1].values[2].display_value == "Q_TWO", "created Q fields should round-trip");
        expect(parse_result.table.records[0].values[0].raw_value.empty() &&
                   parse_result.table.records[0].values[1].raw_value.empty(),
               "#6651: parsing should not retain duplicate raw bytes for non-Varbinary fields");
        expect(parse_result.table.records[0].values[2].raw_value.size() == fields[2].length,
               "#6651: parsing should retain the complete physical Varbinary field bytes");
    }

    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "VCOL", " B  ").ok,
           "#6650: replace_record_field_value should preserve Varchar trailing spaces");
    expect(copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "QCOL", "Q_THREE").ok, "replace_record_field_value should support Q fields");

    const auto append_result = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(append_result.ok, "append_blank_record_to_file should support V/Q-backed tables");
    expect(append_result.record_count == 3U, "V/Q-backed append_blank_record_to_file should grow the record count");

    parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "V/Q-backed DBFs should remain readable after mutation");
    expect(parse_result.table.records.size() == 3U, "V/Q-backed DBFs should expose appended rows");
    if (parse_result.table.records.size() == 3U && parse_result.table.records[1].values.size() >= 3U) {
        expect(parse_result.table.records[1].values[1].display_value == " B  ",
               "#6650: V field replacements should preserve significant trailing spaces");
        expect(parse_result.table.records[1].values[2].display_value == "Q_THREE", "Q field replacements should persist");
        expect(parse_result.table.records[2].values[1].display_value.empty(), "blank appended V fields should initialize empty");
        expect(parse_result.table.records[2].values[2].display_value.empty(), "blank appended Q fields should initialize empty");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_varchar_write_uses_dbf_code_page() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_varchar_code_page_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "cp1252-varchar.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "VCOL", .type = 'V', .length = 3U}
    };
    expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, {{"A"}}).ok,
           "#6650: CP1252 Varchar fixture should be created");

    const auto header = copperfin::vfp::parse_dbf_header_from_file(table_path.string());
    expect(header.ok, "#6650: CP1252 Varchar fixture header should be readable");
    if (header.ok) {
        std::fstream table(table_path, std::ios::binary | std::ios::in | std::ios::out);
        table.seekp(29, std::ios::beg);
        table.put(static_cast<char>(0x03));
        table.flush();
        expect(table.good(), "#6650: CP1252 code-page mark should be writable");

        expect(copperfin::vfp::replace_record_field_value(
                   table_path.string(), 0U, "VCOL", "\xC3\xA9 ").ok,
               "#6650: Varchar replacement should encode text using the DBF code page");

        const std::vector<std::uint8_t> bytes = read_binary_file(table_path);
        const std::size_t value_offset = header.header.header_length + 1U;
        expect(bytes.size() > value_offset + 2U &&
                   bytes[value_offset] == 0xE9U &&
                   bytes[value_offset + 1U] == static_cast<std::uint8_t>(' ') &&
                   bytes[value_offset + 2U] == 2U,
               "#6650: CP1252 Varchar storage should contain E9, the trailing space, and length 2");

        const auto parsed = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
        expect(parsed.ok && !parsed.table.records.empty() &&
                   parsed.table.records[0U].values[0U].display_value == "\xC3\xA9 ",
               "#6650: CP1252 Varchar should decode with its significant trailing space intact");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_header_record_count_exceeds_file_size_is_rejected() {
    // GAP-02: a DBF file whose header claims more records than the file
    // can physically contain must be rejected or clamped — not cause an
    // out-of-bounds read or host crash.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_header_overflow_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "overflow_header.dbf";

    // Build a valid minimal 2-record DBF and then overwrite the record-count
    // field (bytes 4-7, LE u32) with 1000 — far beyond what the file can hold.
    // Header = 97 bytes, each record = 14 bytes, so the file holds at most 2.
    std::vector<std::uint8_t> table_bytes(97U + (2U * 14U) + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1000U);   // inflated record count
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 14U);
    write_field_descriptor(table_bytes, 32U, "NAME", 'C', 1U, 10U);
    write_field_descriptor(table_bytes, 64U, "AGE",  'N', 11U, 3U);
    table_bytes[96U] = 0x0DU;
    table_bytes[97U] = 0x20U;
    write_ascii(table_bytes, 98U,  "ALPHA     ");
    write_ascii(table_bytes, 108U, " 10");
    table_bytes[111U] = 0x20U;
    write_ascii(table_bytes, 112U, "BRAVO     ");
    write_ascii(table_bytes, 122U, " 20");
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()),
                     static_cast<std::streamsize>(table_bytes.size()));
    }

    // Parser must not crash. It may return ok=false (rejection) or ok=true
    // with the record count clamped to what is physically present (≤2).
    const auto result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1100U);
    if (result.ok) {
        expect(result.table.records.size() <= 2U,
               "GAP-02: parser must clamp record count to physically available records");
    }
    // If !result.ok that is an acceptable safe rejection — the host is still alive.

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_append_rejects_record_count_at_uint32_max() {
    // #6086: appending to a DBF whose 32-bit record count is already
    // UINT32_MAX must be rejected before any write -- incrementing it
    // would silently wrap to zero, making every existing record
    // disappear from the header's point of view while leaving their
    // bytes physically present. Mirrors the exact structurally-minimal
    // sparse-file construction used to confirm the original bug
    // (retained probe: ~/temp/copperfin-dbf-record-count-wrap/):
    // header_length=33 (no field descriptors), record_length=1
    // (deletion marker only), sparse logical file size covering the
    // declared record region, so the boundary can be exercised without
    // gigabytes of real disk I/O.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_record_count_wrap_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const auto make_sparse_table = [&](const fs::path& table_path, std::uint32_t record_count) {
        constexpr std::uint16_t header_length = 33U;
        constexpr std::uint16_t record_length = 1U;
        std::vector<std::uint8_t> header_bytes(header_length, 0U);
        header_bytes[0] = 0x30U;
        write_le_u32(header_bytes, 4U, record_count);
        write_le_u16(header_bytes, 8U, header_length);
        write_le_u16(header_bytes, 10U, record_length);
        header_bytes[32] = 0x0DU;
        {
            std::ofstream output(table_path, std::ios::binary);
            output.write(reinterpret_cast<const char*>(header_bytes.data()),
                         static_cast<std::streamsize>(header_bytes.size()));
        }
        const std::uintmax_t insert_offset =
            static_cast<std::uintmax_t>(header_length) +
            static_cast<std::uintmax_t>(record_count) * record_length;
        std::error_code resize_error;
        fs::resize_file(table_path, insert_offset + 1U, resize_error);
        expect(!resize_error, "sparse DBF fixture should resize without error");
        std::fstream io(table_path, std::ios::binary | std::ios::in | std::ios::out);
        io.seekp(static_cast<std::streamoff>(insert_offset));
        const char eof_marker = static_cast<char>(0x1A);
        io.write(&eof_marker, 1);
    };

    // Content fingerprint for the byte-identical check below: the header
    // bytes plus the file's very last byte (the EOF marker at the
    // declared logical end). A size-only comparison would miss a
    // same-length mutation to the header, timestamp, or terminator, so
    // review round (copilot-pull-request-reviewer) asked for an actual
    // content check here, not just size.
    const auto fingerprint = [&](const fs::path& table_path, std::uint16_t header_length) {
        std::ifstream input(table_path, std::ios::binary);
        std::vector<char> header_bytes(header_length, 0);
        input.read(header_bytes.data(), header_length);
        input.seekg(-1, std::ios::end);
        char last_byte = 0;
        input.read(&last_byte, 1);
        header_bytes.push_back(last_byte);
        return header_bytes;
    };

    // Boundary: record_count already at UINT32_MAX -- must be rejected,
    // and the file must be left byte-identical (size and content).
    const fs::path max_path = temp_dir / "max.dbf";
    make_sparse_table(max_path, std::numeric_limits<std::uint32_t>::max());
    std::error_code before_size_error;
    const std::uintmax_t before_size = fs::file_size(max_path, before_size_error);
    const std::vector<char> before_fingerprint = fingerprint(max_path, 33U);
    const auto max_result = copperfin::vfp::append_blank_record_to_file(max_path.string());
    expect(!max_result.ok,
           "#6086: appending to a table at UINT32_MAX records must be rejected, not wrap to zero");
    expect(max_result.record_count == std::numeric_limits<std::uint32_t>::max(),
           "#6086: a rejected append must report the original record count, not a wrapped one");
    std::error_code after_size_error;
    const std::uintmax_t after_size = fs::file_size(max_path, after_size_error);
    expect(before_size == after_size,
           "#6086: a rejected append must leave the DBF's logical size unchanged");
    expect(before_fingerprint == fingerprint(max_path, 33U),
           "#6086: a rejected append must leave the DBF's header and EOF marker byte-identical");

    // One below the boundary: record_count at UINT32_MAX - 1 -- must
    // still succeed and reach exactly UINT32_MAX, proving the guard
    // doesn't reject a legitimate near-boundary append.
    const fs::path near_max_path = temp_dir / "near_max.dbf";
    make_sparse_table(near_max_path, std::numeric_limits<std::uint32_t>::max() - 1U);
    const auto near_max_result = copperfin::vfp::append_blank_record_to_file(near_max_path.string());
    expect(near_max_result.ok,
           "#6086: appending one record below the limit should still succeed");
    expect(near_max_result.record_count == std::numeric_limits<std::uint32_t>::max(),
           "#6086: the one-below-limit append should reach exactly UINT32_MAX, not wrap");

    // Review round (chatgpt-codex-connector, P2): the public
    // append_blank_record_to_file_full_rewrite() API -- reached by the
    // buffered TABLEUPDATE() path -- must reject at UINT32_MAX records
    // using only a lightweight header read, *before* loading the whole
    // table into memory. This tiny header-only fixture (no real
    // multi-GB file behind it) proves the *functional* correctness of
    // that rejection (right result, right error, right reported count)
    // -- exercising a full-rewrite call site this test suite previously
    // never reached at all. It does NOT, by itself, prove the early
    // check runs *before* the full-file read rather than after: because
    // the fixture is only 33 bytes on disk, reading "the whole file" is
    // just as cheap as the lightweight header read, so
    // append_blank_record_bytes()'s own inner guard (unchanged by this
    // review round, and already covered above) would independently
    // produce the same pass/fail result here even if the early guard
    // were removed (verified: reverting just the early guard leaves
    // this fixture passing). The memory-avoidance ordering itself -- the
    // actual point of this review finding -- is a code-level property
    // (the check is textually placed before the full-read block),
    // deliberately not re-verified via a real multi-gigabyte fixture in
    // this test for the same reason the review comment asked to avoid
    // one.
    const fs::path full_rewrite_max_path = temp_dir / "full_rewrite_max.dbf";
    {
        constexpr std::uint16_t header_length = 33U;
        std::vector<std::uint8_t> header_bytes(header_length, 0U);
        header_bytes[0] = 0x30U;
        write_le_u32(header_bytes, 4U, std::numeric_limits<std::uint32_t>::max());
        write_le_u16(header_bytes, 8U, header_length);
        write_le_u16(header_bytes, 10U, 1U);
        header_bytes[32] = 0x0DU;
        std::ofstream output(full_rewrite_max_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(header_bytes.data()),
                     static_cast<std::streamsize>(header_bytes.size()));
    }
    const auto full_rewrite_result =
        copperfin::vfp::append_blank_record_to_file_full_rewrite(full_rewrite_max_path.string());
    expect(!full_rewrite_result.ok,
           "#6086: append_blank_record_to_file_full_rewrite() must reject at UINT32_MAX records "
           "via a lightweight header check, without loading the whole table");
    expect(full_rewrite_result.record_count == std::numeric_limits<std::uint32_t>::max(),
           "#6086: the full-rewrite rejection must report the original record count");

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_field_descriptor_count_exceeds_header_size_is_rejected() {
    // GAP-02: descriptor parsing must honor header_length and not consume
    // descriptor-shaped bytes beyond the declared header boundary.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_descriptor_header_bounds_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "descriptor_bounds.dbf";

    // Header claims exactly one descriptor slot (32 + 32 + 1 = 65), but file
    // physically contains two descriptor blocks.
    std::vector<std::uint8_t> table_bytes(97U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 0U);
    write_le_u16(table_bytes, 8U, 65U);
    write_le_u16(table_bytes, 10U, 11U);
    write_field_descriptor(table_bytes, 32U, "NAME", 'C', 1U, 10U);
    write_field_descriptor(table_bytes, 64U, "AGE", 'N', 11U, 3U);
    table_bytes[96U] = 0x0DU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()),
                     static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(result.ok, "GAP-02: parser should safely parse adversarial descriptor/header mismatch input");
    expect(result.table.fields.size() <= 1U,
           "GAP-02: parser must not consume descriptor bytes beyond the declared header length");

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_record_width_mismatch_field_sum_is_rejected() {
    // GAP-02: table mutation paths must reject schemas whose declared
    // record width is smaller than the field layout requires.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_record_width_mismatch_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "record_width_mismatch.dbf";

    std::vector<std::uint8_t> table_bytes(97U + 5U + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 5U);  // invalid: too short for NAME C(10) at offset 1
    write_field_descriptor(table_bytes, 32U, "NAME", 'C', 1U, 10U);
    write_field_descriptor(table_bytes, 64U, "AGE", 'N', 11U, 3U);
    table_bytes[96U] = 0x0DU;
    table_bytes[97U] = 0x20U;
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()),
                     static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto append_result = copperfin::vfp::append_blank_record_to_file(table_path.string());
    expect(!append_result.ok,
           "GAP-02: append should reject mismatched record-width/field-layout tables");
    expect(append_result.error.find("NAME") != std::string::npos &&
               append_result.error.find("1..10") != std::string::npos,
           "GAP-02: mismatch rejection should identify the out-of-record field and byte range");

    // #7387/#232: a too-large declared record used to pass the individual
    // bounds checks. That leaves unowned bytes in each record and makes the
    // header disagree with its descriptor-derived width.
    const fs::path padded_path = temp_dir / "record_width_unowned_padding.dbf";
    std::vector<std::uint8_t> padded(97U + 6U + 1U, 0U);
    padded[0] = 0x30U;
    write_le_u32(padded, 4U, 1U);
    write_le_u16(padded, 8U, 97U);
    write_le_u16(padded, 10U, 6U);
    write_field_descriptor(padded, 32U, "NAME", 'C', 1U, 3U);
    padded[64U] = 0x0DU;
    padded[97U] = 0x20U;
    padded[98U] = 'A';
    padded[99U] = 'B';
    padded[100U] = 'C';
    padded[101U] = 'X';
    padded[102U] = 'Y';
    padded.back() = 0x1AU;
    write_binary_file(padded_path, padded);

    const auto padded_table = copperfin::vfp::parse_dbf_table_from_file(padded_path.string());
    const auto padded_fields = copperfin::vfp::parse_dbf_fields_from_file(padded_path.string());
    expect(!padded_table.ok && padded_table.table.records.empty(),
           "#7387: full parser must reject excess declared record width before publishing rows");
    expect(!padded_fields.ok && padded_fields.fields.empty(),
           "#7387: fields-only parser must reject excess declared record width before publishing descriptors");
    const auto inspection = copperfin::vfp::inspect_asset(padded_path.string());
    const auto mismatch = std::find_if(
        inspection.validation_issues.begin(), inspection.validation_issues.end(), [](const auto& issue) {
            return issue.code == "dbf.record_length_mismatch";
        });
    expect(mismatch != inspection.validation_issues.end() &&
               mismatch->severity == copperfin::vfp::AssetValidationSeverity::error,
           "#7387: inspector must classify descriptor/header record width disagreement as an error");

    const auto expected_error = copperfin::localization::load_catalogs(
        copperfin::localization::resolve_catalog_root(), copperfin::localization::select_locale())
                                    .translate("Vfp.AssetInspector.Validation.DbfRecordLengthMismatch");
    expect(padded_table.error == expected_error && padded_fields.error == expected_error,
           "#7387: both parsers must return the same localized structural diagnosis");
    const std::vector<std::pair<std::string, std::function<copperfin::vfp::DbfWriteResult()>>> mutations = {
        {"targeted_replace", [&] { return copperfin::vfp::replace_record_field_value(
            padded_path.string(), 0U, "NAME", "NEW"); }},
        {"full_replace", [&] { return copperfin::vfp::replace_record_field_value_full_rewrite(
            padded_path.string(), 0U, "NAME", "NEW"); }},
        {"targeted_append", [&] { return copperfin::vfp::append_blank_record_to_file(padded_path.string()); }},
        {"full_append", [&] { return copperfin::vfp::append_blank_record_to_file_full_rewrite(
            padded_path.string()); }}
    };
    for (const auto& [name, mutate] : mutations) {
        const auto result = mutate();
        expect(!result.ok && result.error == expected_error,
               "#7387: " + name + " must return the record-width diagnosis");
        expect(read_binary_file(padded_path) == padded,
               "#7387: " + name + " must preserve every DBF byte on rejection");
    }

    const fs::path valid_path = temp_dir / "record_width_exact.dbf";
    auto valid = padded;
    write_le_u16(valid, 10U, 6U);
    write_field_descriptor(valid, 32U, "NAME", 'C', 1U, 5U);
    write_binary_file(valid_path, valid);
    expect(copperfin::vfp::parse_dbf_table_from_file(valid_path.string()).ok,
           "#7387: exact-width VFP layout must remain readable");
    expect(copperfin::vfp::replace_record_field_value(valid_path.string(), 0U, "NAME", "NEW").ok,
           "#7387: exact-width VFP layout must remain writable");

    const fs::path legacy_path = legacy_dbase_fixture_path("dbase_03.dbf");
    expect(copperfin::vfp::parse_dbf_table_from_file(legacy_path.string(), 1U).ok,
           "#7387: normalized dBASE III layout must remain readable");

    const fs::path dbase7_source = legacy_dbase_fixture_path("dbase_8c.dbf");
    const auto dbase7_bytes = read_binary_file(dbase7_source);
    expect(copperfin::vfp::parse_dbf_table_from_file(dbase7_source.string(), 1U).ok,
           "#7387: normalized dBASE 7 layout must remain readable");
    if (!dbase7_bytes.empty()) {
        auto invalid_dbase7 = dbase7_bytes;
        write_le_u16(invalid_dbase7, 10U, 116U);  // real fixture declares 115
        const fs::path invalid_dbase7_path = temp_dir / "dbase7_record_width_mismatch.dbf";
        write_binary_file(invalid_dbase7_path, invalid_dbase7);
        expect(!copperfin::vfp::parse_dbf_table_from_file(invalid_dbase7_path.string(), 1U).ok &&
                   !copperfin::vfp::parse_dbf_fields_from_file(invalid_dbase7_path.string()).ok,
               "#7387: normalized dBASE 7 parser paths must reject excess declared width");
        const auto legacy_inspection = copperfin::vfp::inspect_asset(invalid_dbase7_path.string());
        expect(std::any_of(legacy_inspection.validation_issues.begin(),
                           legacy_inspection.validation_issues.end(), [](const auto& issue) {
                               return issue.code == "dbf.record_length_mismatch" &&
                                   issue.severity == copperfin::vfp::AssetValidationSeverity::error;
                           }),
               "#7387: dBASE 7 inspection must report the same structural width error");
    }

    fs::remove_all(temp_dir, ignored);
}

#include "test_dbf_table_validation_localization.inl"

void test_memo_sidecar_version_mismatch_is_diagnosed() {
    // GAP-02: malformed memo sidecar headers must not crash parsing.
    // If payload decoding fails, the reader should surface a stable placeholder.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_memo_version_mismatch_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "memo_mismatch.scx";
    const fs::path memo_path = temp_dir / "memo_mismatch.sct";

    std::vector<std::uint8_t> table_bytes(97U + 6U + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 6U);
    write_field_descriptor(table_bytes, 32U, "OBJNAME", 'M', 1U, 4U);
    write_field_descriptor(table_bytes, 64U, "OBJTYPE", 'C', 5U, 1U);
    table_bytes[96U] = 0x0DU;
    table_bytes[97U] = 0x20U;
    write_le_u32(table_bytes, 98U, 1U);
    table_bytes[102U] = static_cast<std::uint8_t>('X');
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()),
                     static_cast<std::streamsize>(table_bytes.size()));
    }

    // Create a deliberately malformed sidecar: valid size but unusable block metadata.
    std::vector<std::uint8_t> memo_bytes(512U, 0U);
    write_be_u16(memo_bytes, 6U, 1U);  // pathological block size
    write_be_u32(memo_bytes, 5U, 0x00FFFFFFU);  // exaggerated payload length for block 1
    {
        std::ofstream output(memo_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(memo_bytes.data()),
                     static_cast<std::streamsize>(memo_bytes.size()));
    }

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok,
           "GAP-02: malformed memo sidecar metadata should not crash DBF parsing");
    if (parse_result.ok && !parse_result.table.records.empty() && !parse_result.table.records[0].values.empty()) {
        expect(parse_result.table.records[0].values[0].display_value.find("<memo block 1>") != std::string::npos,
               "GAP-02: unreadable memo payload should surface a stable placeholder diagnostic");
        expect(parse_result.table.records[0].values[0].memo_block_number == 1U,
               "#711: malformed memo payloads should retain structured block provenance");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_memo_sidecar_zero_block_size_fails_closed() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_zero_block_size_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "memo_zero_block_size.scx";
    const fs::path memo_path = temp_dir / "memo_zero_block_size.sct";

    std::vector<std::uint8_t> table_bytes(97U + 6U + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 97U);
    write_le_u16(table_bytes, 10U, 6U);
    write_field_descriptor(table_bytes, 32U, "OBJNAME", 'M', 1U, 4U);
    write_field_descriptor(table_bytes, 64U, "OBJTYPE", 'C', 5U, 1U);
    table_bytes[96U] = 0x0DU;
    table_bytes[97U] = 0x20U;
    write_le_u32(table_bytes, 98U, 1U);
    table_bytes[102U] = static_cast<std::uint8_t>('X');
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()),
                     static_cast<std::streamsize>(table_bytes.size()));
    }

    std::vector<std::uint8_t> memo_bytes(512U, 0U);
    write_be_u32(memo_bytes, 0U, 2U);
    write_be_u16(memo_bytes, 6U, 0U);
    {
        std::ofstream output(memo_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(memo_bytes.data()),
                     static_cast<std::streamsize>(memo_bytes.size()));
    }

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok,
           "#3687: zero-block-size memo sidecars should fail closed without crashing DBF parsing");
    if (parse_result.ok && !parse_result.table.records.empty() && !parse_result.table.records[0].values.empty()) {
        expect(parse_result.table.records[0].values[0].display_value.find("<memo block 1>") != std::string::npos,
               "#3687: zero-block-size memo sidecars should surface the stable unresolved memo placeholder");
        expect(parse_result.table.records[0].values[0].memo_block_number == 1U,
               "#3687: zero-block-size memo sidecars should retain structured memo provenance");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_dbf_table_locale_catalog_parity() {
    const auto catalog_root = copperfin::localization::resolve_catalog_root();
    const auto spanish_catalog = copperfin::localization::load_catalogs(catalog_root, "es-419");
    const auto portuguese_catalog = copperfin::localization::load_catalogs(catalog_root, "pt-BR");
    const auto pseudo_catalog = copperfin::localization::load_catalogs(catalog_root, "qps-ploc");
    const std::vector<std::string_view> keys{
        "Vfp.DbfTable.Error.CharacterValueTooLarge",
        "Vfp.DbfTable.Error.CreateFieldRequired",
        "Vfp.DbfTable.Error.CreateUnsupportedFieldType",
        "Vfp.DbfTable.Error.CurrencyValueInvalid",
        "Vfp.DbfTable.Error.DateTimeValueInvalid",
        "Vfp.DbfTable.Error.DateValueInvalid",
        "Vfp.DbfTable.Error.DoubleFieldWidthInvalid",
        "Vfp.DbfTable.Error.DoubleValueInvalid",
        "Vfp.DbfTable.Error.DropLastField",
        "Vfp.DbfTable.Error.EightByteFieldWidthInvalid",
        "Vfp.DbfTable.Error.FieldLengthRequired",
        "Vfp.DbfTable.Error.FieldNameRequired",
        "Vfp.DbfTable.Error.FieldOutsideRecord",
        "Vfp.DbfTable.Error.FieldWidthZero",
        "Vfp.DbfTable.Error.FreeTableFieldNameTooLong",
        "Vfp.DbfTable.Error.HeaderLengthExceedsFile",
        "Vfp.DbfTable.Error.IntegerFieldWidthInvalid",
        "Vfp.DbfTable.Error.IntegerValueInvalid",
        "Vfp.DbfTable.Error.IntegerValueTooLarge",
        "Vfp.DbfTable.Error.LogicalValueInvalid",
        "Vfp.DbfTable.Error.MemoSidecarPathMissing",
        "Vfp.DbfTable.Error.MemoFieldWidthTooSmall",
        "Vfp.DbfTable.Error.MemoAllocationExceedsLimit",
        "Vfp.DbfTable.Error.ReadMemoPayloadFailed",
        "Vfp.DbfTable.Error.NullFlagsBitmapCapacityExceeded",
        "Vfp.DbfTable.Error.NumericValueTooLarge",
        "Vfp.DbfTable.Error.OpaqueValueInvalid",
        "Vfp.DbfTable.Error.OpenTableFailed",
        "Vfp.DbfTable.Error.RecordCountLimitReached",
        "Vfp.DbfTable.Error.RecordDataTruncated",
        "Vfp.DbfTable.Error.RecordFieldCountMismatch",
        "Vfp.DbfTable.Error.RecordIndexOutOfRange",
        "Vfp.DbfTable.Error.RecordLayoutExceedsSize",
        "Vfp.DbfTable.Error.RequestedRecordCountTooLarge",
        "Vfp.DbfTable.Error.TableDataTruncated",
        "Vfp.DbfTable.Error.TableHeaderTruncated",
        "Vfp.DbfTable.Error.TargetFieldExists",
        "Vfp.DbfTable.Error.TargetFieldNotFound",
        "Vfp.DbfTable.Error.TargetFieldNotFoundInTable",
        "Vfp.DbfTable.Error.VqFieldWidthTooSmall",
        "Vfp.DbfTable.Error.VqValueTooLarge",
        "Vfp.DbfTable.Error.WriteMemoSidecarFailed",
        "Vfp.DbfTable.Error.WriteTableFailed"};

    expect(
        count_missing_locale_keys(spanish_catalog, "es-419", keys) == 0U,
        "#2602: es-419 should define every remaining Vfp.DbfTable localization key");
    expect(
        count_missing_locale_keys(portuguese_catalog, "pt-BR", keys) == 0U,
        "#2602: pt-BR should define every remaining Vfp.DbfTable localization key");
    expect(
        count_missing_locale_keys(pseudo_catalog, "qps-ploc", keys) == 0U,
        "#2602: qps-ploc should define every remaining Vfp.DbfTable localization key");
}

void test_dbf_field_name_without_null_terminator_is_tolerated() {
    // GAP-02: DBF descriptors with full 11-byte field names and no null
    // terminator should parse without crashing or truncating record access.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_field_name_11byte_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "field_name_11.dbf";

    std::vector<std::uint8_t> table_bytes(65U + 11U + 1U, 0U);
    table_bytes[0] = 0x30U;
    write_le_u32(table_bytes, 4U, 1U);
    write_le_u16(table_bytes, 8U, 65U);
    write_le_u16(table_bytes, 10U, 11U);
    write_field_descriptor(table_bytes, 32U, "ELEVENCHARS", 'C', 1U, 10U);
    table_bytes[64U] = 0x0DU;
    table_bytes[65U] = 0x20U;
    write_ascii(table_bytes, 66U, "ALPHA     ");
    table_bytes.back() = 0x1AU;

    {
        std::ofstream output(table_path, std::ios::binary);
        output.write(reinterpret_cast<const char*>(table_bytes.data()),
                     static_cast<std::streamsize>(table_bytes.size()));
    }

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok,
           "GAP-02: full-width field names without null terminator should parse safely");
    expect(parse_result.table.fields.size() == 1U,
           "GAP-02: parser should preserve the descriptor when no null terminator exists");
    if (parse_result.ok && parse_result.table.fields.size() == 1U) {
        expect(!parse_result.table.fields[0].name.empty(),
               "GAP-02: parsed field name should remain non-empty");
    }
    if (parse_result.ok && parse_result.table.records.size() == 1U && !parse_result.table.records[0].values.empty()) {
        expect(parse_result.table.records[0].values[0].display_value == "ALPHA",
               "GAP-02: record values should remain readable with full-width field names");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_currency_field_boundary_values() {
    // GAP-01: currency fields should accept and round-trip near int64
    // scaled bounds used by Visual FoxPro storage.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_currency_boundary_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "currency_bounds.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "ID", .type = 'N', .length = 3U},
        {.name = "BALANCE", .type = 'Y', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{{"1", "0"}, {"2", "0"}};

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "GAP-01: setup should create a currency-backed table");

    const auto replace_max = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "BALANCE", "922337203685477.5807");
    expect(replace_max.ok,
           "GAP-01: max positive currency boundary should be accepted");

    const auto replace_min = copperfin::vfp::replace_record_field_value(
        table_path.string(), 1U, "BALANCE", "-922337203685477.5808");
    expect(replace_min.ok,
           "#4866: minimum negative currency boundary should be accepted");

    const auto boundary_bytes = read_binary_file(table_path);
    const auto reject_positive_overflow = copperfin::vfp::replace_record_field_value(
        table_path.string(), 0U, "BALANCE", "922337203685477.5808");
    expect(!reject_positive_overflow.ok,
           "#4866: one scaled unit above the positive currency boundary should be rejected");
    expect(read_binary_file(table_path) == boundary_bytes,
           "#4866: rejected positive currency overflow should leave the DBF byte-for-byte unchanged");

    const auto reject_negative_overflow = copperfin::vfp::replace_record_field_value(
        table_path.string(), 1U, "BALANCE", "-922337203685477.5809");
    expect(!reject_negative_overflow.ok,
           "#4866: one scaled unit below the negative currency boundary should be rejected");
    expect(read_binary_file(table_path) == boundary_bytes,
           "#4866: rejected negative currency overflow should leave the DBF byte-for-byte unchanged");

    const fs::path rejected_positive_create_path = temp_dir / "rejected_positive.dbf";
    const auto reject_positive_create = copperfin::vfp::create_dbf_table_file(
        rejected_positive_create_path.string(), fields, {{"1", "922337203685477.5808"}});
    expect(!reject_positive_create.ok && !fs::exists(rejected_positive_create_path),
           "#4866: positive currency overflow should not materialize a new DBF");

    const fs::path rejected_negative_create_path = temp_dir / "rejected_negative.dbf";
    const auto reject_negative_create = copperfin::vfp::create_dbf_table_file(
        rejected_negative_create_path.string(), fields, {{"1", "-922337203685477.5809"}});
    expect(!reject_negative_create.ok && !fs::exists(rejected_negative_create_path),
           "#4866: negative currency overflow should not materialize a new DBF");

    const std::locale comma_locale(std::locale::classic(), new comma_decimal_numpunct());
    scoped_global_locale locale_guard(comma_locale);
    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok, "GAP-01: currency boundary table should remain readable");
    if (parse_result.ok && parse_result.table.records.size() == 2U &&
        parse_result.table.records[0].values.size() >= 2U &&
        parse_result.table.records[1].values.size() >= 2U) {
        expect(parse_result.table.records[0].values[1].display_value == "922337203685477.5807",
               "#4839: positive currency boundary should ignore host digit grouping");
        expect(parse_result.table.records[1].values[1].display_value == "-922337203685477.5808",
               "#4866: exact negative currency minimum should ignore host digit grouping");
    }

    fs::remove_all(temp_dir, ignored);
}

void test_nan_inf_in_double_field_round_trip_behavior() {
    // GAP-01: double-field special values should never crash the parser
    // and should produce deterministic display output after write/read.
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_double_nan_inf_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "double_specials.dbf";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "ID", .type = 'N', .length = 3U},
        {.name = "VALUE", .type = 'B', .length = 8U}
    };
    const std::vector<std::vector<std::string>> records{{"1", "0"}, {"2", "0"}, {"3", "0"}};

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "GAP-01: setup should create a double-backed table");

    const auto write_nan = copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "VALUE", "nan");
    const auto write_pos_inf = copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "VALUE", "inf");
    const auto write_neg_inf = copperfin::vfp::replace_record_field_value(table_path.string(), 2U, "VALUE", "-inf");
    expect(write_nan.ok, "GAP-01: writing NaN into a double field should be accepted");
    expect(write_pos_inf.ok, "GAP-01: writing +INF into a double field should be accepted");
    expect(write_neg_inf.ok, "GAP-01: writing -INF into a double field should be accepted");

    const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
    expect(parse_result.ok,
           "GAP-01: table with NaN/INF double payloads should parse without crashing");
    if (parse_result.ok && parse_result.table.records.size() == 3U &&
        parse_result.table.records[0].values.size() >= 2U &&
        parse_result.table.records[1].values.size() >= 2U &&
        parse_result.table.records[2].values.size() >= 2U) {
        expect(!parse_result.table.records[0].values[1].display_value.empty(),
               "GAP-01: NaN display output should be non-empty");
        expect(!parse_result.table.records[1].values[1].display_value.empty(),
               "GAP-01: +INF display output should be non-empty");
        expect(!parse_result.table.records[2].values[1].display_value.empty(),
               "GAP-01: -INF display output should be non-empty");
    }

    fs::remove_all(temp_dir, ignored);
}

    void test_replace_write_failure_leaves_original_dbf_intact() {
        // GAP-03: staged DBF write failures must preserve the original table bytes.
        //
        // A non-memo field REPLACE now goes through a targeted-I/O fast path
        // (see #5509) that writes only the target record's bytes via a
        // direct seek, not through write_binary_file()'s staged
        // temp-file-then-rename mechanism -- so it never observes this
        // test's injected failure hook at all, and the fast path's own,
        // narrower failure characteristics are covered separately by
        // test_replace_fast_path_rejected_write_leaves_dbf_untouched below.
        // A memo field write still goes through the full-rewrite path
        // unconditionally (it needs that path's memo-sidecar rollback
        // logic), and that path still writes the .dbf file itself via
        // write_binary_file() first, so using a memo field here keeps this
        // test exercising the exact "before-promote fails while writing the
        // .dbf file" scenario it always has.
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_replace_write_failure_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "replace_fail.dbf";
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
         {.name = "NAME", .type = 'C', .length = 10U},
         {.name = "BODY", .type = 'M', .length = 4U}
        };
        const std::vector<std::vector<std::string>> records{{"ALPHA", "Original payload"}};
        expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records).ok,
            "GAP-03: setup should create a DBF table for staged-write rollback validation");

        const auto original_bytes = read_binary_file(table_path);

        const auto replace_result = [&]() {
            ScopedEnvironmentValue fail_path("COPPERFIN_TEST_FAIL_WRITE_PATH_CONTAINS", ".dbf");
            ScopedEnvironmentValue fail_stage("COPPERFIN_TEST_FAIL_WRITE_STAGE", "before-promote");
            return copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "BODY", "Updated payload");
        }();

        expect(!replace_result.ok,
            "GAP-03: injected DBF write failure should surface as a failed replace operation");
        expect(replace_result.error == "Unable to write table file.",
            "GAP-03: injected DBF write failure should report the table write error");

        const auto final_bytes = read_binary_file(table_path);
        expect(final_bytes == original_bytes,
            "GAP-03: table bytes should be preserved when staged DBF promote fails");
        expect(!fs::exists(table_path.string() + ".cptmp"),
            "GAP-03: staged failure should not leak DBF temp files");
        expect(!fs::exists(table_path.string() + ".cpbak"),
            "GAP-03: staged failure should not leak DBF backup files");

        fs::remove_all(temp_dir, ignored);
    }

    void test_memo_sidecar_write_failure_leaves_dbf_header_consistent() {
        // GAP-03: if memo sidecar write fails after DBF write, rollback must restore
        // both table content and sidecar consistency.
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_memo_write_failure_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "memo_fail.dbf";
        const fs::path memo_path = temp_dir / "memo_fail.fpt";
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
         {.name = "TITLE", .type = 'C', .length = 10U},
         {.name = "BODY", .type = 'M', .length = 4U}
        };
        const std::vector<std::vector<std::string>> records{{"ONE", "Original payload"}};
        expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records).ok,
            "GAP-03: setup should create memo-backed DBF for rollback validation");

        const auto replace_result = [&]() {
            ScopedEnvironmentValue fail_path("COPPERFIN_TEST_FAIL_WRITE_PATH_CONTAINS", ".fpt");
            ScopedEnvironmentValue fail_stage("COPPERFIN_TEST_FAIL_WRITE_STAGE", "temp-open");
            return copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "BODY", "Updated payload");
        }();

        expect(!replace_result.ok,
            "GAP-03: injected memo write failure should surface as a failed replace operation");
        expect(replace_result.error == "Unable to write memo sidecar.",
            "GAP-03: injected memo write failure should report the memo-sidecar write error");

        const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 5U);
        expect(parse_result.ok,
            "GAP-03: table should remain readable after memo sidecar write rollback");
        if (parse_result.ok && parse_result.table.records.size() == 1U && parse_result.table.records[0].values.size() >= 2U) {
         expect(parse_result.table.records[0].values[1].display_value == "Original payload",
             "GAP-03: memo rollback should preserve original payload content");
        }
        expect(!fs::exists(memo_path.string() + ".cptmp"),
            "GAP-03: failed memo write should not leak memo temp files");
        expect(!fs::exists(memo_path.string() + ".cpbak"),
            "GAP-03: failed memo write should not leak memo backup files");

        fs::remove_all(temp_dir, ignored);
    }

    void test_staged_write_rollback_removes_temp_and_preserves_original() {
        // GAP-03: staged-write rollback should preserve original on-disk state and
        // clean temp/backup artifacts.
        //
        // As in test_replace_write_failure_leaves_original_dbf_intact above,
        // a memo field forces this write through the full-rewrite path so
        // it still exercises write_binary_file()'s staged temp-then-rename
        // rollback -- a non-memo field would now take the targeted-I/O fast
        // path (#5509) and never reach this injected hook at all.
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_staged_rollback_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "rollback.dbf";
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
         {.name = "NAME", .type = 'C', .length = 10U},
         {.name = "BODY", .type = 'M', .length = 4U}
        };
        const std::vector<std::vector<std::string>> records{{"ALPHA", "First payload"}, {"BRAVO", "Second payload"}};
        expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records).ok,
            "GAP-03: setup should create table for staged-write rollback checks");

        const auto before = read_binary_file(table_path);
        const auto result = [&]() {
            ScopedEnvironmentValue fail_path("COPPERFIN_TEST_FAIL_WRITE_PATH_CONTAINS", "rollback.dbf");
            ScopedEnvironmentValue fail_stage("COPPERFIN_TEST_FAIL_WRITE_STAGE", "before-promote");
            return copperfin::vfp::replace_record_field_value(table_path.string(), 1U, "BODY", "Updated second payload");
        }();

        expect(!result.ok,
            "GAP-03: injected staged promote failure should return a failed write result");

        const auto after = read_binary_file(table_path);
        expect(after == before,
            "GAP-03: staged rollback should preserve original table bytes exactly");
        expect(!fs::exists(table_path.string() + ".cptmp"),
            "GAP-03: staged rollback should remove DBF temp artifacts");
        expect(!fs::exists(table_path.string() + ".cpbak"),
            "GAP-03: staged rollback should remove DBF backup artifacts");

        fs::remove_all(temp_dir, ignored);
    }

#if !defined(_WIN32)
    // #5614: write_binary_file() previously removed a *fixed* ".cptmp"
    // sibling name and reopened it by that same name via a plain
    // std::ofstream -- two separate pathname operations, and ofstream
    // follows a symlink. A process able to write the table's own directory
    // could recreate ".cptmp" as a symlink to an arbitrary victim file in
    // the narrow window between the remove() and the open(), and Copperfin
    // would then truncate and overwrite that victim with the generated DBF
    // bytes -- reproduced during triage with a background thread
    // continuously reinstalling that exact symlink while writes ran.
    // Because that window is real but narrow, a single-shot pre-plant
    // before a single write call is not a reliable reproduction (the old
    // code's own remove() step, run once before the open with no
    // concurrent racer, simply deletes a pre-existing symlink outright
    // before ever reaching the open -- proving nothing about the actual
    // race). This test instead races a background thread that continuously
    // reinstalls the legacy fixed name as a symlink to a victim file
    // against many repeated create_dbf_table_file() calls, matching the
    // issue's own reproduction methodology. Proving the fix (an
    // unguessable sibling name created via write_new_durable_file()'s own
    // O_EXCL|O_NOFOLLOW semantics, with no remove-then-open step against
    // any name an attacker could have pre-populated) means the outcome no
    // longer depends on timing at all: the victim must stay byte-identical
    // across every attempt, not just probably.
    void test_create_dbf_table_file_does_not_follow_racing_cptmp_symlink() {
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_cptmp_symlink_race_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path victim_path = temp_dir / "victim.txt";
        const std::string victim_original_content = "DO NOT MODIFY";
        {
            std::ofstream victim(victim_path, std::ios::binary);
            victim << victim_original_content;
        }

        const fs::path table_path = temp_dir / "race.dbf";
        const fs::path legacy_temp_path = temp_dir / "race.dbf.cptmp";

        std::atomic<bool> stop_racing{false};
        std::thread racer([&]() {
            while (!stop_racing.load(std::memory_order_relaxed)) {
                std::error_code race_ec;
                fs::remove(legacy_temp_path, race_ec);
                fs::create_symlink(victim_path, legacy_temp_path, race_ec);
            }
        });

        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
            {.name = "NAME", .type = 'C', .length = 10U}
        };
        bool any_create_failed = false;
        constexpr int attempt_count = 200;
        for (int attempt = 0; attempt < attempt_count; ++attempt) {
            std::error_code remove_ec;
            fs::remove(table_path, remove_ec);
            const auto create_result = copperfin::vfp::create_dbf_table_file(
                table_path.string(), fields, {{"ALPHA"}});
            if (!create_result.ok) {
                any_create_failed = true;
            }
        }

        stop_racing.store(true, std::memory_order_relaxed);
        racer.join();
        fs::remove(legacy_temp_path, ignored);

        expect(!any_create_failed,
            "#5614: create_dbf_table_file should succeed on every attempt even while something races to reinstall .cptmp as a symlink");

        std::ifstream victim_after(victim_path, std::ios::binary);
        const std::string victim_after_content{
            std::istreambuf_iterator<char>(victim_after), std::istreambuf_iterator<char>()};
        expect(victim_after_content == victim_original_content,
            "#5614: the victim file a racing .cptmp symlink points to must remain byte-identical across every attempt -- write_binary_file() must never write through a name it did not itself create, no matter how the race lands");

        fs::remove_all(temp_dir, ignored);
    }

    // #5665 PR review (chatgpt-codex-connector, P1): write_new_durable_file()
    // (the primitive #5614's own fix above uses to create the staged temp
    // file) hard-codes POSIX mode 0600, and rename() carries that mode into
    // the promoted file. write_binary_file() is used for a full rewrite of
    // an *existing* table, not just fresh creation -- without a fix, this
    // would silently downgrade a table's own real permissions (e.g. 0640,
    // intentionally group-readable for shared multi-user access) to
    // owner-only on every single rewrite. Proves the destination's own
    // existing mode is preserved across a full-rewrite REPLACE.
    void test_write_binary_file_preserves_existing_file_permissions_on_rewrite() {
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_permission_preservation_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "shared.dbf";
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
            {.name = "NAME", .type = 'C', .length = 10U}
        };
        expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, {{"ALPHA"}}).ok,
            "permission preservation test: setup should create the table");

        constexpr mode_t distinctive_mode = 0640U;
        expect(::chmod(table_path.c_str(), distinctive_mode) == 0,
            "permission preservation test: setup should be able to chmod the table to a distinctive mode");

        const auto rewrite_result = copperfin::vfp::replace_record_field_value_full_rewrite(
            table_path.string(), 0U, "NAME", "BRAVO");
        expect(rewrite_result.ok,
            "permission preservation test: full-rewrite REPLACE should succeed: " + rewrite_result.error);

        struct stat after_stat {};
        expect(::stat(table_path.c_str(), &after_stat) == 0,
            "permission preservation test: stat should succeed after the rewrite");
        expect((after_stat.st_mode & 07777U) == distinctive_mode,
            "permission preservation test: the table's own pre-existing mode must survive a full-rewrite REPLACE, not be silently downgraded to write_new_durable_file()'s own restrictive 0600 default");

        fs::remove_all(temp_dir, ignored);
    }
#endif

    // #5509: the targeted-I/O fast path for non-memo REPLACE writes trades
    // write_binary_file()'s whole-file atomic rewrite for a direct seek to
    // just the target record -- but it still only ever writes to the real
    // file *after* write_field_bytes() has validated the value fits (or the
    // caller opted into truncation). A rejected write -- field not found,
    // record out of range, or an overflowing value with truncation not
    // enabled -- must therefore leave the file completely untouched, byte
    // for byte, exactly like the full-rewrite path's own rollback
    // guarantees, just by never reaching the write at all rather than by
    // undoing it.
    void test_replace_fast_path_rejected_write_leaves_dbf_untouched() {
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_fast_path_rejected_write_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "fast_path_rejected.dbf";
        const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
         {.name = "NAME", .type = 'C', .length = 10U},
         {.name = "AGE", .type = 'N', .length = 3U}
        };
        const std::vector<std::vector<std::string>> records{{"ALPHA", "10"}};
        expect(copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records).ok,
            "setup should create a DBF table for fast-path rejection checks");

        const auto original_bytes = read_binary_file(table_path);

        const auto missing_field_result =
            copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "NOPE", "X");
        expect(!missing_field_result.ok, "fast path should reject a nonexistent field name");
        expect(read_binary_file(table_path) == original_bytes,
            "a rejected fast-path write for a nonexistent field must not touch the file at all");

        const auto out_of_range_result =
            copperfin::vfp::replace_record_field_value(table_path.string(), 5U, "NAME", "X");
        expect(!out_of_range_result.ok, "fast path should reject an out-of-range record index");
        expect(read_binary_file(table_path) == original_bytes,
            "a rejected fast-path write for an out-of-range record must not touch the file at all");

        const auto overflow_result =
            copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "NAME", "WAY TOO LONG TO FIT", false);
        expect(!overflow_result.ok, "fast path should reject an overflowing value when truncation is not allowed");
        expect(read_binary_file(table_path) == original_bytes,
            "a rejected fast-path write for an overflowing value must not touch the file at all");

        const auto successful_result =
            copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "NAME", "BRAVO");
        expect(successful_result.ok, "a valid fast-path write should still succeed after prior rejections");
        const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
        expect(parse_result.ok && parse_result.table.records.size() == 1U &&
                   parse_result.table.records[0].values[0U].display_value == "BRAVO",
               "the eventual successful write should still take effect correctly");

        fs::remove_all(temp_dir, ignored);
    }

    void test_dbf_with_zero_record_length_is_rejected() {
        // DBF header validation: record_length==0 must be rejected.
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_zero_record_length_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "zero_record_len.dbf";
        std::vector<std::uint8_t> bytes(32U, 0U);
        bytes[0] = 0x30U;
        write_le_u16(bytes, 8U, 32U);
        write_le_u16(bytes, 10U, 0U);
        {
         std::ofstream output(table_path, std::ios::binary);
         output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        }

        const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
        expect(!parse_result.ok,
            "DBF header validation should reject zero record length");

        fs::remove_all(temp_dir, ignored);
    }

    void test_dbf_with_header_shorter_than_minimum_is_rejected() {
        // DBF header validation: header_length<32 must fail DBF-family header validation.
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_short_header_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "short_header.dbf";
        std::vector<std::uint8_t> bytes(32U, 0U);
        bytes[0] = 0x30U;
        write_le_u16(bytes, 8U, 31U);
        write_le_u16(bytes, 10U, 1U);
        {
         std::ofstream output(table_path, std::ios::binary);
         output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        }

        const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
        expect(!parse_result.ok,
            "DBF header validation should reject header length below 32 bytes");

        fs::remove_all(temp_dir, ignored);
    }

    void test_dbf_header_claim_beyond_file_size_is_rejected() {
        // DBF header validation: header_length claims beyond physical file bytes must be rejected.
        namespace fs = std::filesystem;
        const fs::path temp_dir = fs::temp_directory_path() /
         ("copperfin_dbf_header_claim_beyond_file_tests_" + std::to_string(_getpid()));
        std::error_code ignored;
        fs::remove_all(temp_dir, ignored);
        fs::create_directories(temp_dir);

        const fs::path table_path = temp_dir / "header_claim_beyond_file.dbf";
        std::vector<std::uint8_t> bytes(64U, 0U);
        bytes[0] = 0x30U;
        write_le_u16(bytes, 8U, 97U);
        write_le_u16(bytes, 10U, 14U);
        {
         std::ofstream output(table_path, std::ios::binary);
         output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        }

        const auto parse_result = copperfin::vfp::parse_dbf_table_from_file(table_path.string(), 1U);
        expect(!parse_result.ok,
            "DBF header validation should reject header claims beyond file size");
        expect(parse_result.error == "Table file is shorter than its header length.",
            "DBF header validation should report header-length truncation errors");

        fs::remove_all(temp_dir, ignored);
    }

void test_staged_write_temp_artifacts_are_cleaned_up() {
    namespace fs = std::filesystem;
    const fs::path temp_dir = fs::temp_directory_path() /
        ("copperfin_dbf_table_staged_write_cleanup_tests_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_dir, ignored);
    fs::create_directories(temp_dir);

    const fs::path table_path = temp_dir / "cleanup.dbf";
    const fs::path memo_path = temp_dir / "cleanup.fpt";
    const std::vector<copperfin::vfp::DbfFieldDescriptor> fields{
        {.name = "TITLE", .type = 'C', .length = 12U},
        {.name = "BODY", .type = 'M', .length = 4U}
    };
    const std::vector<std::vector<std::string>> records{{"FIRST", "Payload"}};

    const auto create_result = copperfin::vfp::create_dbf_table_file(table_path.string(), fields, records);
    expect(create_result.ok, "setup should create memo-backed table for staged-write cleanup tests");

    const auto replace_result = copperfin::vfp::replace_record_field_value(table_path.string(), 0U, "BODY", "Payload after staged write");
    expect(replace_result.ok, "memo replacement should succeed under staged-write path");

    expect(!fs::exists(table_path.string() + ".cptmp"), "staged DBF write should remove temporary files");
    expect(!fs::exists(table_path.string() + ".cpbak"), "staged DBF write should remove backup files");
    expect(!fs::exists(memo_path.string() + ".cptmp"), "staged memo write should remove temporary files");
    expect(!fs::exists(memo_path.string() + ".cpbak"), "staged memo write should remove backup files");

    fs::remove_all(temp_dir, ignored);
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--active-locale-missing-field") {
        test_missing_field_diagnostic_uses_active_locale();
        if (failures != 0) {
            std::cerr << failures << " test(s) failed.\n";
            return EXIT_FAILURE;
        }
        std::cout << "All tests passed.\n";
        return EXIT_SUCCESS;
    }

    test_parse_dbf_table_with_memo_sidecar();
    test_parse_real_dbase_family_fixtures();
    test_clipper_default_dbf_dbt_format_reads_through_existing_dbase_iii_path();
    test_dbase_legacy_layouts_fail_closed_when_truncated();
    test_dbase_tables_reject_mutation_without_touching_source_bytes();
    test_parse_real_foxbase_foxpro_family_fixtures();
    test_foxbase_header_date_bytes_and_0xfb_classification();
    test_foxbase_foxpro_layouts_fail_closed_when_truncated();
    test_foxbase_memo_block_size_probe_does_not_misread_descriptors();
    test_foxbase_foxpro_tables_reject_mutation_without_touching_source_bytes();
    test_mutate_and_append_dbf_table();
    test_create_dbf_table_file_round_trips();
    test_create_dbase_iii_table_file_round_trips_and_rejects_overwrite();
    test_create_dbase_iii_table_file_rejects_unsafe_schemas();
    test_import_dbase_table_to_vfp_native_round_trips();
    test_import_dbase_table_to_vfp_native_rejects_unsupported_field_type();
    test_import_dbase_table_to_vfp_native_rejects_existing_destination();
    test_import_dbase_table_to_vfp_native_maps_float_to_numeric();
    test_import_dbase_table_to_vfp_native_rejects_non_default_code_page();
    test_import_dbase_table_to_vfp_native_rejects_unresolved_memo_payload();
    test_import_dbase_table_to_vfp_native_rejects_existing_memo_sidecar_conflict();
    test_import_xbase_table_to_vfp_native_round_trips_foxbase();
    test_dbf_reader_uses_dbase_iii_layout_for_0xfb();
    test_import_xbase_table_to_vfp_native_round_trips_0xfb_foxbase();
    test_import_xbase_table_to_vfp_native_round_trips_clipper_compatible_source();
    test_preview_xbase_table_import_reports_clean_source();
    test_preview_xbase_table_import_reports_all_unmappable_fields();
    test_preview_xbase_table_import_reports_table_level_errors();
    test_preview_xbase_table_import_reports_unresolved_memo_payload();
    test_preview_xbase_table_import_reports_record_value_too_wide();
    test_import_xbase_table_to_vfp_native_rejects_foxpro_general_field();
    test_import_xbase_table_to_vfp_native_rejects_foxpro_field_with_non_utf8_bytes();
    test_import_xbase_table_to_vfp_native_round_trips_synthetic_foxpro();
    test_import_xbase_table_to_vfp_native_preserves_deleted_record_flag();
    test_infer_xbase_index_relations_finds_shared_indexed_column();
    test_infer_xbase_index_relations_ignores_unreadable_table();
    test_double_field_round_trips_full_ieee754_precision();
    test_dbf_mutations_stamp_last_update_date();
    test_mark_dbf_table_has_production_index_sets_header_bit();
    test_stamp_dbf_last_update_date_writes_real_dbase_two_digit_year_convention();
    test_character_and_varchar_fields_preserve_leading_whitespace_on_write();
    test_string_fields_store_literal_null_text();
    test_character_fields_preserve_embedded_nuls();
    test_create_dbf_table_file_rejects_duplicate_field_names();
    test_dbf_schema_writes_enforce_field_name_boundaries();
    test_record_field_updates_match_descriptor_names_case_insensitively();
    copperfin::test_dbf_table::test_memo_field_create_replace_and_append_round_trip();
    copperfin::test_dbf_table::test_general_and_picture_memo_fields_round_trip();
    copperfin::test_dbf_table::test_memo_payload_that_decodes_empty_stays_empty();
    copperfin::test_dbf_table::test_pack_memo_preserves_payloads_that_decode_empty();
    copperfin::test_dbf_table::test_pack_memo_preserves_binary_picture_payloads();
    copperfin::test_dbf_table::test_pack_memo_fails_when_referenced_payload_cannot_be_recovered();
    copperfin::test_dbf_table::test_additive_memo_replace_preserves_raw_payload_and_fails_closed();
    copperfin::test_dbf_table::test_memo_write_rejects_hostile_fpt_allocation_header();
    copperfin::test_dbf_table::test_schema_rewrites_preserve_raw_memo_and_unaffected_field_bytes();
    test_schema_rewrites_preserve_code_page_marks();
    test_indexed_table_mutations_succeed_with_production_flags_and_companions();
    test_integer_field_create_replace_and_append_round_trip();
    test_currency_and_datetime_field_round_trip();
    test_currency_display_ignores_grouping_locale();
    test_double_field_create_replace_and_append_round_trip();
    test_append_blank_supports_opaque_field_layouts();
    test_replace_opaque_field_round_trips_hex_payloads();
    test_parse_dbf_table_rejects_truncated_visual_asset();
    test_visual_asset_memo_sidecar_repair_round_trip();
    test_memo_replace_recovers_directory_sidecar_path();
    test_replace_field_value_accepts_null_token_for_nonstring_types();
    test_varchar_and_varbinary_field_round_trip();
    test_varchar_write_uses_dbf_code_page();
    test_dbf_header_record_count_exceeds_file_size_is_rejected();
    test_dbf_append_rejects_record_count_at_uint32_max();
    test_dbf_field_descriptor_count_exceeds_header_size_is_rejected();
    test_dbf_record_width_mismatch_field_sum_is_rejected();
    test_dbf_table_record_value_errors_resolve_through_localization_catalog();
    test_dbf_table_default_catalog_refreshes_when_locale_changes();
    test_dbf_table_creation_errors_resolve_through_localization_catalog();
    test_dbf_table_schema_mutation_errors_resolve_through_localization_catalog();
    test_dbf_table_record_replacement_errors_resolve_through_localization_catalog();
    test_dbf_table_row_header_errors_resolve_through_localization_catalog();
    test_memo_sidecar_version_mismatch_is_diagnosed();
    test_memo_sidecar_zero_block_size_fails_closed();
    test_dbf_table_locale_catalog_parity();
    test_dbf_field_name_without_null_terminator_is_tolerated();
    test_currency_field_boundary_values();
    test_nan_inf_in_double_field_round_trip_behavior();
    test_replace_write_failure_leaves_original_dbf_intact();
    test_memo_sidecar_write_failure_leaves_dbf_header_consistent();
    test_staged_write_rollback_removes_temp_and_preserves_original();
#if !defined(_WIN32)
    test_create_dbf_table_file_does_not_follow_racing_cptmp_symlink();
    test_write_binary_file_preserves_existing_file_permissions_on_rewrite();
#endif
    test_replace_fast_path_rejected_write_leaves_dbf_untouched();
    test_dbf_with_zero_record_length_is_rejected();
    test_dbf_with_header_shorter_than_minimum_is_rejected();
    test_dbf_header_claim_beyond_file_size_is_rejected();
    test_staged_write_temp_artifacts_are_cleaned_up();

    if (failures != 0) {
        std::cerr << failures << " test(s) failed.\n";
        return EXIT_FAILURE;
    }

    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}
