// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/runtime/prg_engine.h"
#include "copperfin/platform/invariant_numeric.h"
#include "copperfin/localization/localization.h"
#include "../src/runtime/prg_engine_helpers.h"
#include "../src/runtime/prg_compatibility_error.h"
#include "../src/runtime/prg_engine_string_functions.h"
#include "../src/runtime/prg_engine_string_function_test_hooks.h"
#include "prg_engine_test_support.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <chrono>
#include <condition_variable>
#include <csignal>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <limits>
#include <locale>
#include <functional>
#include <mutex>
#include <system_error>
#include <thread>

#if defined(__linux__)
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define COPPERFIN_TRIM_TEST_ASAN 1
#endif
#endif
#if defined(__SANITIZE_ADDRESS__)
#define COPPERFIN_TRIM_TEST_ASAN 1
#endif

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif

namespace
{

    using namespace copperfin::test_support;

    std::atomic<bool> wildcard_match_poll_entered{false};
    std::atomic<bool> release_wildcard_match_poll{false};
    std::atomic<bool> resource_bound_scan_poll_entered{false};
    std::atomic<bool> release_resource_bound_scan_poll{false};

    void pause_at_wildcard_match_poll()
    {
        wildcard_match_poll_entered.store(true, std::memory_order_release);
        while (!release_wildcard_match_poll.load(std::memory_order_acquire)) {
            std::this_thread::yield();
        }
    }

    void pause_at_resource_bound_scan_poll()
    {
        resource_bound_scan_poll_entered.store(true, std::memory_order_release);
        while (!release_resource_bound_scan_poll.load(std::memory_order_acquire)) {
            std::this_thread::yield();
        }
    }

    class comma_decimal_numpunct final : public std::numpunct<char>
    {
    protected:
        char do_decimal_point() const override { return ','; }
        char do_thousands_sep() const override { return '.'; }
        std::string do_grouping() const override { return "\3"; }
    };

    class global_locale_guard final
    {
    public:
        explicit global_locale_guard(const std::locale &replacement)
            : previous_(std::locale::global(replacement))
        {
        }

        ~global_locale_guard()
        {
            std::locale::global(previous_);
        }

        global_locale_guard(const global_locale_guard &) = delete;
        global_locale_guard &operator=(const global_locale_guard &) = delete;

    private:
        std::locale previous_;
    };

    void test_numeric_formatting_ignores_host_global_locale()
    {
        const std::locale comma_locale(std::locale::classic(), new comma_decimal_numpunct());
        global_locale_guard locale_guard(comma_locale);

        const auto set_callback = [](const std::string &name) {
            if (name == "DECIMALS") {
                return std::string{"2"};
            }
            if (name == "FIXED") {
                return std::string{"OFF"};
            }
            if (name == "POINT") {
                return std::string{"."};
            }
            if (name == "SEPARATOR") {
                return std::string{","};
            }
            return std::string{};
        };

        expect(
            copperfin::runtime::value_as_string(copperfin::runtime::make_number_value(1234.5)) == "1234.5",
            "#4832: ordinary numeric-to-string conversion should use invariant punctuation");
        expect(
            copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(12345678)) == "1234.5678" &&
                copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(-12345678)) == "-1234.5678" &&
                copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(0)) == "0.0000" &&
                copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(1)) == "0.0001",
            "#4839: currency stringification should ignore host digit grouping and preserve scaled values");

        const std::string display = copperfin::runtime::format_value_for_display(
            copperfin::runtime::make_number_value(1234.5),
            set_callback);
        expect(
            display == "1,234.5",
            "#4832: display formatting should apply VFP separators after invariant conversion, got " + display);

        const auto comma_point_callback = [](const std::string &name) {
            if (name == "POINT") {
                return std::string{","};
            }
            if (name == "SEPARATOR") {
                return std::string{"."};
            }
            return std::string{};
        };
        const std::string currency_display = copperfin::runtime::format_value_for_display(
            copperfin::runtime::make_currency_value(12345678),
            comma_point_callback);
        expect(
            currency_display == "1.234,5678",
            "#4914: Currency display should apply SET POINT/SEPARATOR without changing exact scaled digits, got " +
                currency_display);
        const std::string minimum_currency_display = copperfin::runtime::format_value_for_display(
            copperfin::runtime::make_currency_value(std::numeric_limits<std::int64_t>::min()),
            comma_point_callback);
        expect(
            minimum_currency_display == "-922.337.203.685.477,5808",
            "#4914: Currency display should preserve the exact scaled INT64_MIN magnitude, got " +
                minimum_currency_display);
        expect(
            copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(12345678)) == "1234.5678",
            "#4914: display punctuation must not change invariant Currency stringification");

        const auto str = copperfin::runtime::evaluate_string_function(
            "str",
            {copperfin::runtime::make_number_value(1234.5),
             copperfin::runtime::make_number_value(10.0),
             copperfin::runtime::make_number_value(2.0)},
            false,
            80U,
            set_callback);
        expect(
            str.has_value() && copperfin::runtime::value_as_string(*str) == "   1234.50",
            "#4832: STR() should not inherit a host comma decimal separator");

        const auto transform = copperfin::runtime::evaluate_string_function(
            "transform",
            {copperfin::runtime::make_number_value(1234.5),
             copperfin::runtime::make_string_value("999,999.99")},
            false,
            80U,
            set_callback);
        expect(
            transform.has_value() && copperfin::runtime::value_as_string(*transform) == "1,234.50",
            "#4832: numeric TRANSFORM() pictures should parse invariant intermediate text");

        const auto digit_picture = copperfin::runtime::evaluate_string_function(
            "transform",
            {copperfin::runtime::make_number_value(1234.6),
             copperfin::runtime::make_string_value("999999")},
            false,
            80U,
            set_callback);
        expect(
            digit_picture.has_value() && copperfin::runtime::value_as_string(*digit_picture) == "  1235",
            "#4832: digit-only numeric pictures should not count a host decimal separator as a digit, got " +
                (digit_picture.has_value() ? copperfin::runtime::value_as_string(*digit_picture) : "<none>"));
    }

    void test_currency_stringification_ignores_grouping_locale()
    {
        const std::locale grouping_locale(std::locale::classic(), new comma_decimal_numpunct());
        global_locale_guard locale_guard(grouping_locale);

        expect(
            copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(123456789)) == "12345.6789",
            "#4839: positive currency stringification should not group the whole part under a host locale");
        expect(
            copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(-234565000)) == "-23456.5000",
            "#4839: negative currency stringification should preserve the invariant whole/fraction boundary");
        expect(
            copperfin::runtime::value_as_string(copperfin::runtime::make_currency_value(0)) == "0.0000",
            "#4839: zero currency stringification should preserve four fractional digits");
    }

    void test_string_and_math_expression_functions()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_str_math";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "str_math.prg";
        write_text(
            main_path,
                "l = LEN('hello')\n"
            "lft = LEFT('hello', 3)\n"
            "rgt = RIGHT('hello', 2)\n"
            "up = UPPER('hello')\n"
            "lo = LOWER('WORLD')\n"
            "sp = LEN(SPACE(5))\n"
            "repl = REPLICATE('ab', 3)\n"
            "trimmed = LTRIM('  hi  ')\n"
            "rtrimmed = RTRIM('  hi  ')\n"
            "trim_basic = TRIM('  hi  ')\n"
            "ltrim_tab_pos = AT(CHR(9), LTRIM(' ' + CHR(9) + 'hi'))\n"
            "rtrim_lf_pos = AT(CHR(10), RTRIM('hi' + CHR(10) + ' '))\n"
            "alltrim_tab_pos = AT(CHR(9), ALLTRIM(' ' + CHR(9) + 'hi' + CHR(9) + ' '))\n"
            "alltrim_tab_len = LEN(ALLTRIM(' ' + CHR(9) + 'hi' + CHR(9) + ' '))\n"
            "a = ABS(-7)\n"
            "b = INT(3.9)\n"
            "c = MOD(10, 3)\n"
            "mod_negative_dividend = MOD(-7, 2)\n"
            "mod_negative_divisor = MOD(7, -2)\n"
            "mod_both_negative = MOD(-7, -2)\n"
            "mod_small_divisor = MOD(0.00000025, 0.0000005)\n"
            "mod_small_negative_divisor = MOD(0.00000025, -0.0000005)\n"
            "mod_below_former_cutoff = MOD(0.00000075, 0.000001)\n"
            "d = ROUND(3.567, 2)\n"
            "e = SIGN(-5)\n"
            "log10_value = LOG10(1000)\n"
            "sin_value = ROUND(SIN(DTOR(30)), 4)\n"
            "cos_value = ROUND(COS(DTOR(60)), 4)\n"
            "tan_value = ROUND(TAN(DTOR(45)), 4)\n"
            "asin_value = ROUND(RTOD(ASIN(0.5)), 4)\n"
            "acos_value = ROUND(RTOD(ACOS(0.5)), 4)\n"
            "atan_value = ROUND(RTOD(ATAN(1)), 4)\n"
            "atn2_value = ROUND(RTOD(ATN2(0, -1)), 4)\n"
            "dtor_value = ROUND(DTOR(180), 4)\n"
            "rtod_value = ROUND(RTOD(PI()), 4)\n"
            "min_num = MIN(8, 3, 5)\n"
            "max_num = MAX(8, 3, 5)\n"
            "min_str = MIN('beta', 'alpha', 'gamma')\n"
            "max_str = MAX('beta', 'alpha', 'gamma')\n"
            "rgb_black = RGB(0, 0, 0)\n"
            "rgb_sample = RGB(1, 2, 3)\n"
            "rgb_fractional = RGB(1.9, 2.9, 3.9)\n"
            "rand_seeded = RAND(-123)\n"
            "rand_next = RAND()\n"
            "f = IIF(.T., 'yes', 'no')\n"
            "iif_true_guard = IIF(.T., 'guard-true', 1 / 0)\n"
            "iif_false_guard = IIF(.F., 1 / 0, 'guard-false')\n"
            "icase_first_guard = ICASE(.T., 'guard-first', .T., 1 / 0, 'otherwise')\n"
            "icase_second_guard = ICASE(.F., 1 / 0, .T., 'guard-second', 'otherwise')\n"
            "icase_null_condition = ICASE(.NULL., 'null-branch', .T., 'after-null', 'otherwise')\n"
            "icase_otherwise = ICASE(.F., 1 / 0, .NULL., 'ignored', 'otherwise')\n"
            "icase_no_match = ICASE(.F., 'miss')\n"
            "and_true = (1 = 1) AND (2 = 2)\n"
            "and_false = (1 = 1) AND (2 = 3)\n"
            "or_true = (1 = 2) OR (2 = 2)\n"
            "or_false = (1 = 2) OR (2 = 3)\n"
            "and_dotted = .T. .AND. .F.\n"
            "or_dotted = .F. .OR. .T.\n"
            "not_keyword = NOT (1 = 2)\n"
            "not_dotted = .NOT. (1 = 2)\n"
            "substr_hit = 'ab' $ 'abcdef'\n"
            "substr_miss = 'zz' $ 'abcdef'\n"
            "neq_hash = 1 # 2\n"
            "neq_bang_equal = 1 != 2\n"
            "pow_caret = 2 ^ 3\n"
            "pow_starstar = 2 ** 3\n"
            "pow_negative = 2 ^ -1\n"
            "pow_mul_mix = 2 * 2 ^ 3\n"
            "logic_precedence = .T. OR .F. AND .F.\n"
            "and_short_guard = .F. AND (1 / 0)\n"
            "or_short_guard = .T. OR (1 / 0)\n"
            "g = BETWEEN(5, 1, 10)\n"
            "h = OCCURS('l', 'hello world')\n"
            "v = VAL('42')\n"
            "val_plus = VAL('+5')\n"
            "val_exponent = VAL('1.25E3')\n"
            "currency_value = VAL('$12.34567')\n"
            "currency_negative = VAL('$-0.00005')\n"
            "currency_sum = currency_value + VAL('$0.0050')\n"
            "currency_product = VAL('$2.0000') * 1.5\n"
            "currency_division = VAL('$3.0000') / 2\n"
            "currency_compare = currency_value == VAL('$12.3457')\n"
            "currency_type = VARTYPE(currency_value)\n"
            "currency_type_expression = TYPE('currency_value')\n"
            "currency_empty = EMPTY(VAL('$0'))\n"
            "val_nan = VAL('nan')\n"
            "val_infinity = VAL('inf')\n"
            "val_hex = VAL('0x1A')\n"
            "at_second = AT('ha', 'ha ha ha', 2)\n"
            "rat_second = RAT('ha', 'ha ha ha', 2)\n"
            "rat_overlap_second = RAT('aa', 'aaaa', 2)\n"
            "rat_overlap_third = RAT('aa', 'aaaa', 3)\n"
            "atc_hit = ATC('FOX', 'red fox')\n"
            "ratc_hit = RATC('FOX', 'fox red fox')\n"
            "line_text = 'alpha' + CHR(13) + CHR(10) + 'Beta fox' + CHR(10) + 'gamma fox'\n"
            "atline_hit = ATLINE('fox', line_text)\n"
            "atcline_hit = ATCLINE('BETA', line_text)\n"
            "atline_second = ATLINE('fox', line_text, 2)\n"
            "ratline_hit = RATLINE('fox', line_text)\n"
            "chrtran_value = CHRTRAN('a1b2c3', '123', 'xyz')\n"
            "chrtran_case_pair = CHRTRAN('aA', 'A', 'X')\n"
            "chrtranc_value = CHRTRANC('aAbBcc', 'AB', 'xy')\n"
            "chrtranc_delete = CHRTRANC('Alpha Beta', 'AE', 'x')\n"
            "chrtranc_case_pair = CHRTRANC('aA', 'A', 'X')\n"
            "chrtranc_lower_miss = CHRTRANC('a', 'A', 'X')\n"
            "chrtranc_upper_hit = CHRTRANC('A', 'A', 'X')\n"
            "chrtranc_numeric = CHRTRANC('123', '12', 'xy')\n"
            "chrtranc_duplicate = CHRTRANC('Aa', 'AA', 'xy')\n"
            "chrtranc_short = CHRTRANC('ABa', 'AB', 'x')\n"
            "chrtranc_nul = CHRTRANC('A' + CHR(0) + 'a', CHR(0) + 'A', 'XY')\n"
            "strtran_start = STRTRAN('abcabcabc', 'abc', 'X', 2)\n"
            "strtran_count = STRTRAN('abcabcabc', 'abc', 'X', 2, 1)\n"
            "strtran_none = STRTRAN('abcabcabc', 'abc', 'X', 5, 1)\n"
            "strtran_remove = STRTRAN('a-b-c', '-')\n"
            "strtran_remove_no_match = STRTRAN('abc', '-')\n"
            "strtran_flags_sensitive = STRTRAN('Hello World', 'WORLD', 'There', 1, 1, 0)\n"
            "strtran_flags_insensitive = STRTRAN('Hello World', 'WORLD', 'There', 1, 1, 1)\n"
            "strtran_flags_start_count = STRTRAN('aBc ABC abc', 'abc', 'X', 2, 1, 1)\n"
            "strtran_negative_count = STRTRAN('abcabcabc', 'abc', 'X', 1, -1)\n"
            "strtran_negative_count_flags = STRTRAN('aBc ABC abc', 'abc', 'X', 1, -1, 1)\n"
            "proper_value = PROPER('legacy fox-pro APP')\n"
            "strconv_lower = STRCONV('MiXeD', 7)\n"
            "strconv_upper = STRCONV('MiXeD', 8)\n"
            "strconv_passthrough = STRCONV('MiXeD', 1)\n"
            "soundex_tamar = SOUNDEX('Tamar')\n"
            "soundex_ted = SOUNDEX('ted')\n"
            "soundex_smith = SOUNDEX('Smith')\n"
            "soundex_schmidt = SOUNDEX('Schmidt')\n"
            "difference_tamar_ted = DIFFERENCE('tamar', 'ted')\n"
            "difference_ted_teddy = DIFFERENCE('ted', 'teddy')\n"
            "str_default = STR(42.7)\n"
            "str_width = STR(42, 5)\n"
            "str_decimals = STR(42.678, 8, 2)\n"
            "str_overflow = STR(123456, 3)\n"
            "padl_default = PADL('fox', 5)\n"
            "padr_default = PADR('fox', 5)\n"
            "padc_default = PADC('fox', 7)\n"
            "padl_truncate = PADL('abcdef', 3)\n"
            "padr_truncate = PADR('abcdef', 3)\n"
            "padc_truncate = PADC('abcdef', 3)\n"
            "pad_custom = PADL('7', 3, '0')\n"
            "like_hit = LIKE('a?c*', 'abc legacy')\n"
            "like_miss = LIKE('A?D*', 'abc legacy')\n"
            "like_case_miss_exact_default = LIKE('A?C*', 'abc legacy')\n"
            "inlist_hit = INLIST('beta', 'alpha', 'beta', 'gamma')\n"
            "inlist_miss = INLIST(4, 1, 2, 3)\n"
            "SET EXACT ON\n"
            "like_case_miss_exact_on = LIKE('A?C*', 'abc legacy')\n"
            "inlist_exact_leading_miss = INLIST(' beta', 'beta')\n"
            "inlist_exact_leading_hit = INLIST(' beta', ' beta')\n"
            "inlist_exact_trailing_miss = INLIST('beta  ', 'beta')\n"
            "inlist_exact_all_space_miss = INLIST('   ', '')\n"
            "inlist_exact_tab_miss = INLIST('beta' + CHR(9), 'beta')\n"
            "inlist_exact_nul_miss = INLIST('beta' + CHR(0), 'beta')\n"
            "SET EXACT OFF\n"
            "like_case_miss_exact_off = LIKE('A?C*', 'abc legacy')\n"
            "inlist_off_prefix_hit = INLIST('alphabet', 'alpha')\n"
            "inlist_off_reverse_miss = INLIST('alpha', 'alphabet')\n"
            "getwordcount_1 = GETWORDCOUNT('one two three')\n"
            "getwordcount_2 = GETWORDCOUNT('a,b,c', ',')\n"
            "getwordcount_multi_delim = GETWORDCOUNT('a,b;c', ',;')\n"
            "getwordcount_tab = GETWORDCOUNT('one' + CHR(9) + 'two')\n"
            "getwordnum_1 = GETWORDNUM('one two three', 2)\n"
            "getwordnum_2 = GETWORDNUM('a,b,c', 3, ',')\n"
            "getwordnum_multi_delim = GETWORDNUM('a,b;c', 3, ',;')\n"
            "getwordnum_tab = GETWORDNUM('one' + CHR(9) + 'two', 2)\n"
            "getwordnum_zero = GETWORDNUM('one two', 0)\n"
            "getwordnum_negative = GETWORDNUM('one two', -1)\n"
            "getwordnum_out_of_range = GETWORDNUM('one two', 3)\n"
            "memo_text = 'first line' + CHR(13) + CHR(10) + 'second line' + CHR(10) + 'still second' + CHR(13) + 'third line'\n"
            "memline_count = MEMLINES(memo_text)\n"
            "mline_one = MLINE(memo_text, 1)\n"
            "mline_two = MLINE(memo_text, 2)\n"
            "mline_three = MLINE(memo_text, 3)\n"
            "mline_missing = MLINE(memo_text, 4)\n"
            "wrap_text = 'one two three four five six seven eight nine ten eleven twelve'\n"
            "wrap_count = MEMLINES(wrap_text)\n"
            "wrap_count_width8 = MEMLINES(wrap_text, 8)\n"
            "wrap_count_width0 = MEMLINES(wrap_text, 0)\n"
            "wrap_first = MLINE(wrap_text, 1)\n"
            "wrap_second = MLINE(wrap_text, 2)\n"
            "wrap_second_width8 = MLINE(wrap_text, 2, 0, 8)\n"
            "offset_line = MLINE(memo_text, 1, 12)\n"
            "tab_text = 'aa' + CHR(9) + 'bb' + CHR(9) + 'cc'\n"
            "tab_default = MLINE(tab_text, 1, 0, 40)\n"
            "tab_expanded = MLINE(tab_text, 1, 0, 40, 4)\n"
            "tab_count_expanded = MEMLINES(tab_text, 40, 4)\n"
            "lf_text = 'alpha' + CHR(10) + 'beta' + CHR(10) + 'gamma'\n"
            "lf_count_default = MEMLINES(lf_text, 80, 4, 0)\n"
            "lf_count_break = MEMLINES(lf_text, 80, 4, 1)\n"
            "lf_second_default = MLINE(lf_text, 2, 0, 80, 4, 0)\n"
            "lf_second_break = MLINE(lf_text, 2, 0, 80, 4, 1)\n"
            "memo_width_set_default = SET('MEMOWIDTH')\n"
            "nMemoWidthCalls = 0\n"
            "SET MEMOWIDTH TO memo_width_resolver(10)\n"
            "memo_width_value = _MLINE\n"
            "memo_width_set_after = SET('MEMOWIDTH')\n"
            "narrow_wrap_text = 'abc def ghi jkl mno'\n"
            "narrow_count = MEMLINES(narrow_wrap_text)\n"
            "narrow_first = MLINE(narrow_wrap_text, 1)\n"
            "narrow_second = MLINE(narrow_wrap_text, 2)\n"
            "narrow_third = MLINE(narrow_wrap_text, 3)\n"
            "strextract_case_sensitive = STREXTRACT('<Name>Beta</Name>', '<name>', '</name>')\n"
            "strextract_case_insensitive = STREXTRACT('<Name>Beta</Name>', '<name>', '</name>', 1, 1)\n"
            "strextract_empty_begin_first = STREXTRACT('hello world', '', 'o')\n"
            "strextract_empty_begin_later = STREXTRACT('hello world', '', 'o', 2)\n"
            "strextract_missing_end_default = STREXTRACT('a=one;b=two', 'b=', ';')\n"
            "strextract_missing_end_allowed = STREXTRACT('a=one;b=two', 'b=', ';', 1, 2)\n"
            "strextract_include_delims = STREXTRACT('<id>42</id>', '<id>', '</id>', 1, 4)\n"
            "stuff_zero_start = STUFF('abcdef', 0, 2, 'XY')\n"
            "stuff_negative_start = STUFF('abcdef', -3, 4, 'XY')\n"
            "stuff_insert_only = STUFF('abcdef', 3, 0, 'XY')\n"
            "stuff_clamped_length = STUFF('abcdef', 5, 99, 'XY')\n"
            "substr_basic = SUBSTR('hello', 2, 3)\n"
            "substr_no_len = SUBSTR('hello', 3)\n"
            "alltrim_basic = ALLTRIM('  hi  ')\n"
            "transform_decimal = TRANSFORM(3.14159, '9.9')\n"
            "point_default = SET('POINT')\n"
            "separator_default = SET('SEPARATOR')\n"
            "currency_default = SET('CURRENCY')\n"
            "transform_group_default = TRANSFORM(1234.5, '999,999.99')\n"
            "transform_currency_default = TRANSFORM(1234.5, '$999,999.99')\n"
            "SET POINT TO ','\n"
            "SET SEPARATOR TO '.'\n"
            "SET CURRENCY TO 'USD '\n"
            "point_after = SET('POINT')\n"
            "separator_after = SET('SEPARATOR')\n"
            "currency_after = SET('CURRENCY')\n"
            "SET DATASESSION TO 2\n"
            "memo_width_session2 = SET('MEMOWIDTH')\n"
            "point_session2 = SET('POINT')\n"
            "separator_session2 = SET('SEPARATOR')\n"
            "currency_session2 = SET('CURRENCY')\n"
            "SET DATASESSION TO 1\n"
            "memo_width_restored = SET('MEMOWIDTH')\n"
            "point_restored = SET('POINT')\n"
            "separator_restored = SET('SEPARATOR')\n"
            "currency_restored = SET('CURRENCY')\n"
            "transform_group_euro = TRANSFORM(1234.5, '999,999.99')\n"
            "transform_currency_custom = TRANSFORM(1234.5, '$999,999.99')\n"
            "transform_decimal_euro = TRANSFORM(3.14159, '9.9')\n"
            "transform_literal_phone = TRANSFORM(5551234567, '@R (999) 999-9999')\n"
            "transform_literal_id = TRANSFORM('12-34-5678', '@R 99/99/9999')\n"
            "transform_group_integer = TRANSFORM(1234567, '999,999')\n"
            "transform_upper = TRANSFORM('hello', '@!')\n"
            "SET DECIMALS TO 4\n"
            "display_fraction = 1 / 3\n"
            "display_transform = TRANSFORM(display_fraction)\n"
            "display_concat = 'value=' + TRANSFORM(display_fraction)\n"
            "display_group = TRANSFORM(12345.6789)\n"
            "SET FIXED ON\n"
            "fixed_after = SET('FIXED')\n"
            "display_fixed = TRANSFORM(1.5)\n"
            "currency_display_transform = TRANSFORM(VAL('$1234.5678'))\n"
            "SET POINT TO\n"
            "point_reset = SET('POINT')\n"
            "RETURN\n"
            "FUNCTION memo_width_resolver\n"
            "LPARAMETERS value\n"
            "nMemoWidthCalls = nMemoWidthCalls + 1\n"
            "RETURN value\n"
            "ENDFUNC\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));

        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "string/math function script should complete");

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            expect(copperfin::runtime::format_value(it->second) == expected,
                   name + " expected '" + expected + "' got '" + copperfin::runtime::format_value(it->second) + "'");
        };

        const auto check_number = [&](const std::string &name, const double expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            const double actual = copperfin::runtime::value_as_number(it->second);
            expect(std::abs(actual - expected) < 1.0e-15,
                   name + " expected numeric value " + std::to_string(expected) + " got " + std::to_string(actual));
        };

        check("l", "5");
        check("lft", "hel");
        check("rgt", "lo");
        check("up", "HELLO");
        check("lo", "world");
        check("sp", "5");
        check("repl", "ababab");
        check("trimmed", "hi  ");
        check("rtrimmed", "  hi");
        check("trim_basic", "  hi");
        check("ltrim_tab_pos", "1");
        check("rtrim_lf_pos", "3");
        check("alltrim_tab_pos", "1");
        check("alltrim_tab_len", "4");
        check("a", "7");
        check("b", "3");
        check("c", "1");
        check("d", "3.57");
        check("e", "-1");
        check("log10_value", "3");
        check("sin_value", "0.5");
        check("cos_value", "0.5");
        check("tan_value", "1");
        check("asin_value", "30");
        check("acos_value", "60");
        check("atan_value", "45");
        check("atn2_value", "180");
        check("dtor_value", "3.1416");
        check("rtod_value", "180");
        check("min_num", "3");
        check("max_num", "8");
        check("min_str", "alpha");
        check("max_str", "gamma");
        check("rgb_black", "0");
        check("rgb_sample", "197121");
        check("rgb_fractional", "197121");
        check("f", "yes");
        check("iif_true_guard", "guard-true");
        check("iif_false_guard", "guard-false");
        check("icase_first_guard", "guard-first");
        check("icase_second_guard", "guard-second");
        check("icase_null_condition", "after-null");
        check("icase_otherwise", "otherwise");
        check("and_true", "true");
        check("and_false", "false");
        check("or_true", "true");
        check("or_false", "false");
        check("and_dotted", "false");
        check("or_dotted", "true");
        check("not_keyword", "true");
        check("not_dotted", "true");
        check("substr_hit", "true");
        check("substr_miss", "false");
        check("neq_hash", "true");
        check("neq_bang_equal", "true");
        check("pow_caret", "8");
        check("pow_starstar", "8");
        check("pow_negative", "0.5");
        check("pow_mul_mix", "16");
        check("logic_precedence", "true");
        check("and_short_guard", "false");
        check("or_short_guard", "true");
        check("g", "true");
        check("h", "3");
        check("v", "42");
        check("val_plus", "5");
        check("val_exponent", "1250");
        check("currency_value", "12.3457");
        check("currency_negative", "-0.0001");
        check("currency_sum", "12.3507");
        check("currency_product", "3.0000");
        check("currency_division", "1.5000");
        check("currency_compare", "true");
        check("currency_type", "Y");
        check("currency_type_expression", "Y");
        check("currency_empty", "true");
        const auto currency_value = state.globals.find("currency_value");
        expect(currency_value != state.globals.end() &&
                   currency_value->second.kind == copperfin::runtime::PrgValueKind::currency &&
                   currency_value->second.currency_value == 123457,
               "VAL() with a leading dollar should preserve a fixed-point Currency value");
        check("val_nan", "0");
        check("val_infinity", "0");
        check("val_hex", "0");
        check("at_second", "4");
        check("rat_second", "4");
        check("rat_overlap_second", "1");
        check("rat_overlap_third", "0");
        check("atc_hit", "5");
        check("ratc_hit", "9");
        check("atline_hit", "2");
        check("atcline_hit", "2");
        check("atline_second", "3");
        check("ratline_hit", "3");
        check("chrtran_value", "axbycz");
        check("chrtran_case_pair", "aX");
        check("chrtranc_value", "axbycc");
        check("chrtranc_delete", "xlpha Beta");
        check("chrtranc_case_pair", "aX");
        check("chrtranc_lower_miss", "a");
        check("chrtranc_upper_hit", "X");
        check("chrtranc_numeric", "xy3");
        check("chrtranc_duplicate", "xa");
        check("chrtranc_short", "xa");
        check("chrtranc_nul", "YXa");
        check("strtran_start", "abcXX");
        check("strtran_count", "abcXabc");
        check("strtran_none", "abcabcabc");
        check("strtran_remove", "abc");
        check("strtran_remove_no_match", "abc");
        check("strtran_flags_sensitive", "Hello World");
        check("strtran_flags_insensitive", "Hello There");
        check("strtran_flags_start_count", "aBc X abc");
        check("strtran_negative_count", "XXX");
        check("strtran_negative_count_flags", "X X X");
        check("proper_value", "Legacy Fox-Pro App");
        check("strconv_lower", "mixed");
        check("strconv_upper", "MIXED");
        check("strconv_passthrough", "MiXeD");
        check("soundex_tamar", "T560");
        check("soundex_ted", "T300");
        check("soundex_smith", "S530");
        check("soundex_schmidt", "S530");
        check("difference_tamar_ted", "2");
        check("difference_ted_teddy", "4");
        check("str_default", "        43");
        check("str_width", "   42");
        check("str_decimals", "   42.68");
        check("str_overflow", "***");
        check("padl_default", "  fox");
        check("padr_default", "fox  ");
        check("padc_default", "  fox  ");
        // #5948: these two expectations were "def" and "bcd" before the
        // fix -- an assumption, not real VFP9 output. Real VFP9 SP2
        // truncates an over-length source to its leftmost width
        // characters for PADL()/PADC() (as PADR() already did), so
        // PADL('abcdef', 3) and PADC('abcdef', 3) are both "abc" (see
        // test_padl_padr_padc_truncate_to_leftmost_characters below for
        // the full retained differential evidence).
        check("padl_truncate", "abc");
        check("padr_truncate", "abc");
        check("padc_truncate", "abc");
        check("pad_custom", "007");
        check("like_hit", "true");
        check("like_miss", "false");
        check("like_case_miss_exact_default", "false");
        check("like_case_miss_exact_on", "false");
        check("like_case_miss_exact_off", "false");
        check("inlist_hit", "true");
        check("inlist_miss", "false");
        check("inlist_exact_leading_miss", "false");
        check("inlist_exact_leading_hit", "true");
        check("inlist_exact_trailing_miss", "false");
        check("inlist_exact_all_space_miss", "false");
        check("inlist_exact_tab_miss", "false");
        check("inlist_exact_nul_miss", "false");
        check("inlist_off_prefix_hit", "true");
        check("inlist_off_reverse_miss", "false");
        check("getwordcount_1", "3");
        check("getwordcount_2", "3");
        check("getwordcount_multi_delim", "3");
        check("getwordcount_tab", "2");
        check("getwordnum_1", "two");
        check("getwordnum_2", "c");
        check("getwordnum_multi_delim", "c");
        check("getwordnum_tab", "two");
        check("getwordnum_zero", "");
        check("getwordnum_negative", "");
        check("getwordnum_out_of_range", "");
        check("memline_count", "3");
        check("mline_one", "first line");
        check("mline_two", "second line\nstill second");
        check("mline_three", "third line");
        check("mline_missing", "");
        check("wrap_count", "2");
        check("wrap_count_width8", "11");
        check("wrap_count_width0", "2");
        check("wrap_first", "one two three four five six seven eight nine ten");
        check("wrap_second", "eleven twelve");
        check("wrap_second_width8", "three");
        check("offset_line", "second line\nstill second");
        check("tab_default", "aa\tbb\tcc");
        check("tab_expanded", "aa  bb  cc");
        check("tab_count_expanded", "1");
        check("lf_count_default", "1");
        check("lf_count_break", "3");
        check("lf_second_default", "");
        check("lf_second_break", "beta");
        check("memo_width_set_default", "50");
        check("memo_width_value", "10");
        check("memo_width_set_after", "10");
        check("nmemowidthcalls", "1");
        check("memo_width_session2", "50");
        check("memo_width_restored", "10");
        check("narrow_count", "3");
        check("narrow_first", "abc def");
        check("narrow_second", "ghi jkl");
        check("narrow_third", "mno");
        check("mod_negative_dividend", "1");
        check("mod_negative_divisor", "-1");
        check("mod_both_negative", "-1");
        check_number("mod_small_divisor", 0.00000025);
        check_number("mod_small_negative_divisor", -0.00000025);
        check_number("mod_below_former_cutoff", 0.00000075);
        check("strextract_case_sensitive", "");
        check("strextract_case_insensitive", "Beta");
        check("strextract_empty_begin_first", "hell");
        check("strextract_empty_begin_later", "");
        check("strextract_missing_end_default", "");
        check("strextract_missing_end_allowed", "two");
        check("strextract_include_delims", "<id>42</id>");
        check("stuff_zero_start", "XYcdef");
        check("stuff_negative_start", "XYef");
        check("stuff_insert_only", "abXYcdef");
        check("stuff_clamped_length", "abcdXY");
        check("substr_basic", "ell");
        check("substr_no_len", "llo");
        check("alltrim_basic", "hi");
        check("transform_decimal", "3.1");
        check("point_default", ".");
        check("separator_default", ",");
        check("currency_default", "$");
        check("point_session2", ".");
        check("separator_session2", ",");
        check("currency_session2", "$");
        check("transform_group_default", "1,234.50");
        check("transform_currency_default", "$1,234.50");
        check("point_after", ",");
        check("separator_after", ".");
        check("currency_after", "USD ");
        check("point_restored", ",");
        check("separator_restored", ".");
        check("currency_restored", "USD ");
        check("transform_group_euro", "1.234,50");
        check("transform_currency_custom", "USD 1.234,50");
        check("transform_decimal_euro", "3,1");
        check("transform_literal_phone", "(555) 123-4567");
        check("transform_literal_id", "12/34/5678");
        check("transform_group_integer", "1.234.567");
        check("transform_upper", "HELLO");
        check("display_transform", "0,3333");
        check("display_concat", "value=0,3333");
        check("display_group", "12.345,6789");
        check("fixed_after", "ON");
        check("display_fixed", "1,5000");
        // #5954: this literal uses '.' as its decimal point, but SET
        // POINT TO ',' is active at this point in the script, so real
        // VFP9 SP2 stops parsing at the '.' (treating it as the
        // alternate/terminating character, not a decimal separator) and
        // returns 1234 rather than 1234.5678 -- confirmed against actual
        // VFP9 output. This test previously asserted the fractional
        // digits survived, which baked in VAL()'s pre-fix bug of always
        // treating '.' as the decimal separator regardless of SET POINT.
        // A Currency TRANSFORM shows the configured currency symbol (here USD) with the point and separator set above,
        // as installed VFP9 does (SET CURRENCY TO 'EUR' gives EUR1,234.57; probe currency-c25/result2.txt).
        check("currency_display_transform", "USD 1.234,0000");
        check("point_reset", ".");

        for (const char *name : {"rand_seeded", "rand_next"})
        {
            const std::string name_text{name};
            const auto it = state.globals.find(name_text);
            if (it == state.globals.end())
            {
                expect(false, name_text + " variable not found");
                continue;
            }
            const double value = copperfin::platform::try_parse_invariant_double(
                                     copperfin::runtime::format_value(it->second))
                                     .value_or(-1.0);
            expect(value >= 0.0 && value < 1.0, name_text + " should be in the RAND() range [0, 1)");
        }

        const auto icase_no_match = state.globals.find("icase_no_match");
        expect(icase_no_match != state.globals.end(),
               "#3746: ICASE without an otherwise result should still assign a variable");
        if (icase_no_match != state.globals.end())
        {
            expect(icase_no_match->second.is_null &&
                       icase_no_match->second.kind == copperfin::runtime::PrgValueKind::empty,
                   "#3746: ICASE without an otherwise result should return .NULL. when no condition matches");
        }

        fs::remove_all(temp_root, ignored);
    }

    void test_index_expression_trim_functions_preserve_non_space_whitespace()
    {
        copperfin::vfp::DbfRecord record;

        expect(
            copperfin::runtime::evaluate_index_expression("ALLTRIM(' \tALPHA\t ')", record) == "\tALPHA\t",
            "index-expression ALLTRIM() should trim only outer spaces and preserve tabs");
        expect(
            copperfin::runtime::evaluate_index_expression("LTRIM(' \tALPHA\t ')", record) == "\tALPHA\t ",
            "index-expression LTRIM() should trim only leading spaces and preserve tabs");
        expect(
            copperfin::runtime::evaluate_index_expression("RTRIM(' \tALPHA\t ')", record) == " \tALPHA\t",
            "index-expression RTRIM() should trim only trailing spaces and preserve tabs");
    }

    // #5948: this test's own expectations ("AVO", "LIE" -- keeping the
    // rightmost characters) were themselves an unverified assumption, not
    // real VFP9 output. Real VFP9 SP2 truncates an over-length source to
    // its leftmost width characters for PADL() (PADL('CHARLIE', 3) is
    // "CHA", not "LIE"; retained differential evidence:
    // /home/rich/temp/vfp9-probes/pad-contract-78.{prg,out}), matching
    // evaluate_string_function()'s own PADL() behavior -- this test's
    // whole point is confirming the index-expression evaluator used for
    // index/order/SEEK keys agrees with that, not encodes a separate,
    // wrong contract of its own.
    void test_index_expression_padl_truncation_matches_runtime_padl()
    {
        copperfin::vfp::DbfRecord bravo_record;
        bravo_record.values.push_back({"NAME", 'C', false, "BRAVO", 0});

        copperfin::vfp::DbfRecord charlie_record;
        charlie_record.values.push_back({"NAME", 'C', false, "CHARLIE", 0});

        expect(
            copperfin::runtime::evaluate_index_expression("UPPER(PADL(NAME, 3))", bravo_record) == "BRA",
            "index-expression PADL() should keep the leftmost characters when truncating BRAVO to width 3");
        expect(
            copperfin::runtime::evaluate_index_expression("UPPER(PADL(NAME, 3))", charlie_record) == "CHA",
            "index-expression PADL() should keep the leftmost characters when truncating CHARLIE to width 3");
    }

    void test_financial_and_misc_expression_functions()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_financial_misc";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "fin.prg";
        write_text(
            main_path,
            // HEX
            "cHexZero    = HEX(0)\n"
            "cHex10      = HEX(10)\n"
            "cHex255     = HEX(255)\n"
            "cHex65536   = HEX(65536)\n"
            // Financial: PAYMENT
            "nPayment = ROUND(PAYMENT(1000, 0.01, 12), 4)\n"
            // Financial: FV (save for 10 periods at 5% with $100 payment, PV=0)
            "nFV = ROUND(FV(0.05, 10, -100), 4)\n"
            // Financial: PV (present value of 12 payments of $100 at 1% per period)
            "nPV = ROUND(PV(0.01, 12, -100), 4)\n"
            // FV zero-rate edge case
            "nFVZeroRate = FV(0, 5, -200)\n"
            // TEXTMERGE basic
            "cName = 'World'\n"
            "cMerged = TEXTMERGE('Hello <<cName>>!')\n"
            // TEXTMERGE custom delimiters
            "cMergedCustom = TEXTMERGE('Value={|1+1|}', .F., '{|', '|}')\n"
            "cFieldExpr = 'cName'\n"
            "cFieldExprHolder = 'cFieldExpr'\n"
            "cFieldExprDeepHolder = 'cFieldExprHolder'\n"
            "cNameExpr = 'cName'\n"
            "cNameExprHolder = 'cNameExpr'\n"
            "cNameExprDeepHolder = 'cNameExprHolder'\n"
            "cTemplateText = 'Template <<cName>>'\n"
            "cTemplateExpr = 'cTemplateText'\n"
            "cTemplateHolder = 'cTemplateExpr'\n"
            "cTemplateDeepHolder = 'cTemplateHolder'\n"
            "cMergedMacroSource = TEXTMERGE(&cTemplateExpr)\n"
            "cMergedMacroSourceSecondHop = TEXTMERGE(&cTemplateDeepHolder)\n"
            "cLiteralAngleExpr = '\"A<<B\"'\n"
            "cLiteralAngleExprHolder = 'cLiteralAngleExpr'\n"
            "cLiteralAngleMacro = &cLiteralAngleExpr\n"
            "cLiteralAngleMacroSecondHop = &cLiteralAngleExprHolder\n"
            "cRecursiveCustomExpr = '{|EVAL(&cNameExprDeepHolder)|}'\n"
            "cRecursiveCustomExprHolder = 'cRecursiveCustomExpr'\n"
            "cRecursiveCustomExprDeepHolder = 'cRecursiveCustomExprHolder'\n"
            "cMergedCustomNested = TEXTMERGE('Eval={|EVAL(cNameExpr)|}; Macro={|&cFieldExpr|}; Recursive={|cRecursiveCustomExpr|}', .T., '{|', '|}')\n"
            "cMergedCustomSecondHop = TEXTMERGE('Eval={|EVAL(&cNameExprDeepHolder)|}; Macro={|&cFieldExprDeepHolder|}; Recursive={|&cRecursiveCustomExprDeepHolder|}', .T., '{|', '|}')\n"
            "cLeftDelim = '{{'\n"
            "cRightDelim = '}}'\n"
            "cLeftDelimExpr = 'cLeftDelim'\n"
            "cRightDelimExpr = 'cRightDelim'\n"
            "cLeftDelimHolder = 'cLeftDelimExpr'\n"
            "cRightDelimHolder = 'cRightDelimExpr'\n"
            "cLeftDelimDeepHolder = 'cLeftDelimHolder'\n"
            "cRightDelimDeepHolder = 'cRightDelimHolder'\n"
            "cMergedMacroDelims = TEXTMERGE('Eval={{EVAL(cNameExpr)}}; Macro={{&cFieldExpr}}', .F., &cLeftDelimExpr, &cRightDelimExpr)\n"
            "cMergedMacroDelimsSecondHop = TEXTMERGE('Eval={{EVAL(&cNameExprDeepHolder)}}; Macro={{&cFieldExprDeepHolder}}', .F., &cLeftDelimDeepHolder, &cRightDelimDeepHolder)\n"
            // TEXTMERGE no delimiters found
            "cMergedPlain = TEXTMERGE('no markers here')\n"
            // TEXTMERGE recursive nested placeholders
            "cStage1 = '<<cStage2>>'\n"
            "cStage2 = '<<cStage3>>'\n"
            "cStage3 = 'done'\n"
            "cMergedRecursive = TEXTMERGE('Value: <<cStage1>>', .T.)\n"
            // EXECSCRIPT simple RETURN
            "nExecResult = EXECSCRIPT('RETURN 7 + 3')\n"
            // EXECSCRIPT RETURN string
            "cExecStr = EXECSCRIPT('RETURN LEFT(\"hello\", 3)')\n"
            "nExecBase = 6\n"
            "cExecReturnExpr = 'nExecBase * 4'\n"
            "cExecReturnHolder = 'cExecReturnExpr'\n"
            "cExecReturnDeepHolder = 'cExecReturnHolder'\n"
            "nExecMacroReturn = EXECSCRIPT('RETURN &cExecReturnExpr')\n"
            "nExecMacroReturnSecondHop = EXECSCRIPT('RETURN &cExecReturnDeepHolder')\n"
            "cExecScriptText = 'RETURN nExecBase + 5'\n"
            "cExecScriptExpr = 'cExecScriptText'\n"
            "cExecScriptHolder = 'cExecScriptExpr'\n"
            "cExecScriptDeepHolder = 'cExecScriptHolder'\n"
            "nExecMacroSource = EXECSCRIPT(&cExecScriptExpr)\n"
            "nExecMacroSourceSecondHop = EXECSCRIPT(&cExecScriptDeepHolder)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "financial/misc function script should complete");

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            const std::string actual = copperfin::runtime::format_value(it->second);
            expect(actual == expected, name + ": expected \"" + expected + "\", got \"" + actual + "\"");
        };

        check("chexzero",  "0");
        check("chex10",    "A");
        check("chex255",   "FF");
        check("chex65536", "10000");
        check("npayment",  "88.8488");
        check("nfv",       "1257.79");
        check("npv",       "1125.51");
        check("nfvzerorate", "1000");
        check("cmerged",       "Hello World!");
        check("cmergedcustom", "Value=2");
        check("cmergedmacrosource", "Template World");
        check("cmergedmacrosourcesecondhop", "Template World");
        check("cliteralanglemacro", "A<<B");
        check("cliteralanglemacrosecondhop", "A<<B");
        check("cmergedcustomnested", "Eval=World; Macro=World; Recursive=World");
        check("cmergedcustomsecondhop", "Eval=World; Macro=World; Recursive=World");
        check("cmergedmacrodelims", "Eval=World; Macro=World");
        check("cmergedmacrodelimssecondhop", "Eval=World; Macro=World");
        check("cmergedplain",  "no markers here");
        check("cmergedrecursive", "Value: done");
        check("nexecresult",   "10");
        check("cexecstr",      "hel");
        check("nexecmacroreturn", "24");
        check("nexecmacroreturnsecondhop", "24");
        check("nexecmacrosource", "11");
        check("nexecmacrosourcesecondhop", "11");

        fs::remove_all(temp_root, ignored);
    }

    void test_textmerge_set_state_and_delimiters()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_textmerge_set_state";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "textmerge_set.prg";
        write_text(
            main_path,
            "cTextmergeDefault = SET('TEXTMERGE')\n"
            "cDelimsDefault = SET('TEXTMERGE', 1)\n"
            "SET TEXTMERGE ON NOSHOW\n"
            "cTextmergeOn = SET('TEXTMERGE')\n"
            "SET TEXTMERGE DELIMITERS TO '{|', '|}'\n"
            "cDelimsCustom = SET('TEXTMERGE', 1)\n"
            "cMergedFromSet = TEXTMERGE('Value={|1+1|}')\n"
            "SET DATASESSION TO 2\n"
            "cTextmergeSession2 = SET('TEXTMERGE')\n"
            "cDelimsSession2 = SET('TEXTMERGE', 1)\n"
            "SET DATASESSION TO 1\n"
            "cDelimsRestored = SET('TEXTMERGE', 1)\n"
            "SET TEXTMERGE DELIMITERS TO '<@'\n"
            "cDelimsShared = SET('TEXTMERGE', 1)\n"
            "cMergedShared = TEXTMERGE('Shared=<@3+4<@')\n"
            "SET TEXTMERGE DELIMITERS TO\n"
            "cDelimsResetTo = SET('TEXTMERGE', 1)\n"
            "cMergedResetTo = TEXTMERGE('ResetTo=<<2+1>>')\n"
            "SET TEXTMERGE DELIMITERS TO '[', ']'\n"
            "SET TEXTMERGE DELIMITERS\n"
            "cDelimsResetBare = SET('TEXTMERGE', 1)\n"
            "cMergedResetBare = TEXTMERGE('ResetBare=<<4+1>>')\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "SET TEXTMERGE delimiter script should complete");

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            const std::string actual = copperfin::runtime::format_value(it->second);
            expect(actual == expected, name + ": expected \"" + expected + "\", got \"" + actual + "\"");
        };

        check("ctextmergedefault", "OFF");
        check("cdelimsdefault", "<<,>>");
        check("ctextmergeon", "ON");
        check("cdelimscustom", "{|,|}");
        check("cmergedfromset", "Value=2");
        check("ctextmergesession2", "OFF");
        check("cdelimssession2", "<<,>>");
        check("cdelimsrestored", "{|,|}");
        check("cdelimsshared", "<@,<@");
        check("cmergedshared", "Shared=7");
        check("cdelimsresetto", "<<,>>");
        check("cmergedresetto", "ResetTo=3");
        check("cdelimsresetbare", "<<,>>");
        check("cmergedresetbare", "ResetBare=5");

        fs::remove_all(temp_root, ignored);
    }

    void test_nested_macro_eval_textmerge_execscript_semantics()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_nested_macro_eval_surfaces";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "nested_macro_eval_surfaces.prg";
        write_text(
            main_path,
            "cName = 'Copperfin'\n"
            "cEvalExpr = 'LEFT(cName, 9)'\n"
            "cEvalExprHolder = 'cEvalExpr'\n"
            "cEvalExprDeepHolder = 'cEvalExprHolder'\n"
            "cEvalNested = EVAL(EVAL(cEvalExprDeepHolder))\n"
            "cEvalNestedSecondHop = EVAL(&cEvalExprDeepHolder)\n"
            "cMergedFromEval = TEXTMERGE('Hello <<EVAL(cEvalExpr)>>!')\n"
            "cMergedFromEvalSecondHop = TEXTMERGE('Hello <<EVAL(&cEvalExprDeepHolder)>>!')\n"
            "nBase = 10\n"
            "cScriptExpr = 'nBase + 2'\n"
            "cScriptExprHolder = 'cScriptExpr'\n"
            "cScriptExprDeepHolder = 'cScriptExprHolder'\n"
            "cScriptText = 'RETURN EVAL(&cScriptExprDeepHolder)'\n"
            "cScriptHolder = 'cScriptText'\n"
            "cScriptDeepHolder = 'cScriptHolder'\n"
            "nExecNested = EXECSCRIPT(&cScriptHolder)\n"
            "nExecNestedSecondHop = EXECSCRIPT(&cScriptDeepHolder)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "nested macro/eval surface script should complete");

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            const std::string actual = copperfin::runtime::format_value(it->second);
            expect(actual == expected, name + ": expected \"" + expected + "\", got \"" + actual + "\"");
        };

        check("cevalnested", "Copperfin");
        check("cevalnestedsecondhop", "Copperfin");
        check("cmergedfromeval", "Hello Copperfin!");
        check("cmergedfromevalsecondhop", "Hello Copperfin!");
        check("nexecnested", "12");
        check("nexecnestedsecondhop", "12");

        fs::remove_all(temp_root, ignored);
    }

    void test_numeric_domain_errors_route_through_runtime_catalog()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_numeric_domain_errors";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const auto run_fault = [&](const std::string &script_name, const std::string &source)
        {
            const fs::path main_path = temp_root / script_name;
            write_text(main_path, source);
            copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
                make_runtime_session_options(main_path.string(), temp_root.string()));
            return session.run(copperfin::runtime::DebugResumeAction::continue_run);
        };

        const auto log_state = run_fault("log_domain.prg", "n = LOG(0)\nRETURN\n");
        expect(!log_state.completed, "LOG(0) should pause with a runtime error");
        expect(log_state.message == "Runtime fault: LOG() requires a positive argument (got 0.000000)",
               "#2540: LOG() domain error should route through the default locale catalog");

        const auto log10_state = run_fault("log10_domain.prg", "n = LOG10(-1)\nRETURN\n");
        expect(!log10_state.completed, "LOG10(-1) should pause with a runtime error");
        expect(log10_state.message == "Runtime fault: LOG10() requires a positive argument (got -1.000000)",
               "#2540: LOG10() domain error should preserve function and value placeholders");

        const auto asin_state = run_fault("asin_domain.prg", "n = ASIN(2)\nRETURN\n");
        expect(!asin_state.completed, "ASIN(2) should pause with a runtime error");
        expect(asin_state.message == "Runtime fault: ASIN() requires an argument between -1 and 1 (got 2.000000)",
               "#2540: ASIN() domain error should route through the default locale catalog");

        const auto acos_state = run_fault("acos_domain.prg", "n = ACOS(-2)\nRETURN\n");
        expect(!acos_state.completed, "ACOS(-2) should pause with a runtime error");
        expect(acos_state.message == "Runtime fault: ACOS() requires an argument between -1 and 1 (got -2.000000)",
               "#2540: ACOS() domain error should preserve function and value placeholders");

        const auto sqrt_state = run_fault("sqrt_domain.prg", "n = SQRT(-1)\nRETURN\n");
        expect(!sqrt_state.completed, "SQRT(-1) should pause with a runtime error");
        expect(sqrt_state.message == "Runtime fault: SQRT() requires a non-negative argument (got -1.000000)",
               "#4268: SQRT() domain error should route through the default locale catalog");

        const auto sqrt_valid_state = run_fault(
            "sqrt_valid.prg",
            "nZero = SQRT(0)\n"
            "nPositive = SQRT(9)\n"
            "RETURN\n");
        expect(sqrt_valid_state.completed,
               "#4268: SQRT() should retain valid non-negative behavior: " + sqrt_valid_state.message);
        expect(copperfin::runtime::format_value(sqrt_valid_state.globals.at("nzero")) == "0",
               "#4268: SQRT(0) should remain zero");
        expect(copperfin::runtime::format_value(sqrt_valid_state.globals.at("npositive")) == "3",
               "#4268: SQRT(9) should remain three");

        fs::remove_all(temp_root, ignored);
    }

    void test_round_uses_decimal_half_away_from_zero_behavior()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_round_decimal_edges";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "round_edges.prg";
        write_text(
            main_path,
            "nBinary = ROUND(1.005, 2)\n"
            "nBinarySmall = ROUND(0.145, 2)\n"
            "nPositiveTie = ROUND(2.5, 0)\n"
            "nNegativeTie = ROUND(-2.5, 0)\n"
            "nNegativePlaces = ROUND(1234.5678, -2)\n"
            "nThreePlaces = ROUND(1.2345, 3)\n"
            "nCarry = ROUND(9.995, 2)\n"
            "nNegativeCarry = ROUND(-9.995, 2)\n"
            "nSmallTie = ROUND(0.0005, 3)\n"
            "nBelowNegativePlace = ROUND(0.004, -2)\n"
            "nBelowNegativeTie = ROUND(149, -2)\n"
            "nNegativePlaceTie = ROUND(150, -2)\n"
            "nNegativePlaceNegativeTie = ROUND(-150, -2)\n"
            "nNegativePlaceCarry = ROUND(999, -2)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "ROUND decimal edge script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("nbinary", "1.01");
        check("nbinarysmall", "0.15");
        check("npositivetie", "3");
        check("nnegativetie", "-3");
        check("nnegativeplaces", "1200");
        check("nthreeplaces", "1.235");
        check("ncarry", "10");
        check("nnegativecarry", "-10");
        check("nsmalltie", "0.001");
        check("nbelownegativeplace", "0");
        check("nbelownegativetie", "100");
        check("nnegativeplacetie", "200");
        check("nnegativeplacenegativetie", "-200");
        check("nnegativeplacecarry", "1000");

        fs::remove_all(temp_root, ignored);
    }

    // #5899: real VFP9 SP2 output for these exact four expressions was
    // "1|1|1.23|1.23" (retained differential evidence:
    // /home/rich/temp/vfp9-probes/round-decimals-12.{prg,out}). VFP9
    // truncates a fractional nDecimalPlaces argument toward zero --
    // 0.6 and -0.6 both act as 0 decimal places, and 2.4 and 2.6 both
    // act as 2 -- rather than rounding it to the nearest integer first.
    void test_round_truncates_fractional_decimal_places_argument()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_round_fractional_decimals";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "round_fractional.prg";
        write_text(
            main_path,
            // Written as 0.6/-0.6 rather than VFP's .6/-.6 shorthand --
            // Copperfin's parser does not yet accept a leading-decimal
            // numeric literal without an integer part (tracked separately
            // as #5879); unrelated to this ROUND-specific fix.
            "nPositiveFraction = ROUND(1.25, 0.6)\n"
            "nNegativeFraction = ROUND(1.25, -0.6)\n"
            "nTruncateNotRoundDown = ROUND(1.2345, 2.4)\n"
            "nTruncateNotRoundUp = ROUND(1.2345, 2.6)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "ROUND fractional-decimals script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("npositivefraction", "1");
        check("nnegativefraction", "1");
        check("ntruncatenotrounddown", "1.23");
        check("ntruncatenotroundup", "1.23");

        fs::remove_all(temp_root, ignored);
    }

    // #5900: real VFP9 SP2 output for these exact expressions was
    // "65|4|>  12<|8|>     1.2<" (retained differential evidence:
    // /home/rich/temp/vfp9-probes/chr-str-fractional-15.{prg,out}). VFP9
    // truncates CHR()'s character-code argument and STR()'s width
    // argument toward zero rather than rounding to the nearest integer;
    // STR()'s decimal-count argument already truncated correctly before
    // this fix and is included here only as an unaffected regression
    // check.
    void test_chr_and_str_truncate_fractional_arguments()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_chr_str_fractional_arguments";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "chr_str_fractional.prg";
        write_text(
            main_path,
            "nAscChr = ASC(CHR(65.9))\n"
            "nLenStr = LEN(STR(12, 4.9))\n"
            "cStrValue = STR(12, 4.9)\n"
            "nLenStrDecimals = LEN(STR(1.234, 8, 1.9))\n"
            "cStrDecimalsValue = STR(1.234, 8, 1.9)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "CHR/STR fractional-argument script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("nascchr", "65");
        check("nlenstr", "4");
        check("cstrvalue", "  12");
        check("nlenstrdecimals", "8");
        check("cstrdecimalsvalue", "     1.2");

        fs::remove_all(temp_root, ignored);
    }

    // #5900: real VFP9 SP2 output for CHR(-1), CHR(256), and CHR(300) was
    // "ERR11|ERR11|ERR11" (retained differential evidence:
    // /home/rich/temp/vfp9-probes/chr-range-16.{prg,out}) -- VFP9 raises
    // error 11 for a character code outside its accepted [0, 255] byte
    // range rather than narrowing it. Modeled on the AT_C invalid-
    // occurrence test's ON ERROR capture pattern in
    // test_prg_engine_functions.cpp; a nonfinite argument (EXP(10000),
    // the same construction that test uses) is included on the same
    // "out of range" basis as the three VFP9-verified boundary values,
    // since CHR() has no valid finite representation for it either.
    void test_chr_rejects_out_of_range_character_code()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_chr_out_of_range_code";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "chr_out_of_range.prg";
        write_text(
            main_path,
            "PUBLIC nCapturedCode\n"
            "PUBLIC nCapturedCount\n"
            "PUBLIC cCapturedMessage\n"
            "PUBLIC nAfterError\n"
            "nCapturedCode = 0\n"
            "nCapturedCount = 0\n"
            "cCapturedMessage = ''\n"
            "nAfterError = 0\n"
            "ON ERROR DO HandleChrError\n"
            "cUnexpectedNegative = CHR(-1)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleChrError\n"
            "cUnexpectedTooHigh = CHR(256)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleChrError\n"
            "cUnexpectedWayTooHigh = CHR(300)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleChrError\n"
            "cUnexpectedNonfinite = CHR(EXP(10000))\n"
            "ON ERROR\n"
            "nAfterError = 42\n"
            "RETURN\n"
            "PROCEDURE HandleChrError\n"
            "nCapturedCount = nCapturedCount + 1\n"
            "nCapturedCode = ERROR()\n"
            "cCapturedMessage = MESSAGE()\n"
            "RETURN\n"
            "ENDPROC\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "CHR out-of-range script should recover through ON ERROR: " + state.message);

        const auto code = state.globals.find("ncapturedcode");
        const auto message = state.globals.find("ccapturedmessage");
        const auto after_error = state.globals.find("naftererror");
        expect(code != state.globals.end() && copperfin::runtime::format_value(code->second) == "11",
               "CHR() outside [0, 255] should report VFP error 11");
        const auto count = state.globals.find("ncapturedcount");
        expect(count != state.globals.end() && copperfin::runtime::format_value(count->second) == "4",
               "CHR(-1), CHR(256), CHR(300), and a nonfinite argument should all report through ON ERROR");
        const std::string captured_message = message == state.globals.end()
            ? std::string{}
            : copperfin::runtime::format_value(message->second);
        const auto catalog = copperfin::localization::load_catalogs(
            copperfin::localization::resolve_catalog_root(),
            copperfin::localization::select_locale());
        const std::string expected_message = catalog.translate(
            "Runtime.Prg.String.Error.InvalidCharacterCode");
        expect(message != state.globals.end() && captured_message == expected_message,
               "CHR() out-of-range should use the active locale's invalid-argument message");
        expect(after_error != state.globals.end() && copperfin::runtime::format_value(after_error->second) == "42",
               "CHR() out-of-range should resume after its ON ERROR handler");

        fs::remove_all(temp_root, ignored);
    }

    // #5947 PR review (chatgpt-codex-connector, P2): an earlier version of
    // the #5900 fix saturated an out-of-range STR() width to INT_MAX
    // instead of rejecting it, so STR(1, 1e100) attempted to allocate
    // roughly 2 GiB of padding spaces -- a real denial-of-service risk,
    // not just a narrowing-cast correctness concern. STR() must instead
    // report VFP error 1908 for a width beyond its installed-runtime bound without
    // ever attempting the oversized allocation.
    void test_str_rejects_oversized_width_instead_of_allocating()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_str_oversized_width";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "str_oversized_width.prg";
        write_text(
            main_path,
            "PUBLIC nCapturedCode\n"
            "PUBLIC nAfterError\n"
            "nCapturedCode = 0\n"
            "nAfterError = 0\n"
            "ON ERROR DO HandleStrError\n"
            "cUnexpected = STR(1, 1e100)\n"
            "ON ERROR\n"
            "nAfterError = 42\n"
            "RETURN\n"
            "PROCEDURE HandleStrError\n"
            "nCapturedCode = ERROR()\n"
            "RETURN\n"
            "ENDPROC\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "STR() oversized-width script should recover through ON ERROR rather than attempting a huge "
               "allocation: " + state.message);

        const auto code = state.globals.find("ncapturedcode");
        expect(code != state.globals.end() && copperfin::runtime::format_value(code->second) == "1908",
               "STR() with a width far beyond any supported bound should report VFP error 1908");
        const auto after_error = state.globals.find("naftererror");
        expect(after_error != state.globals.end() && copperfin::runtime::format_value(after_error->second) == "42",
               "STR() oversized width should resume after its ON ERROR handler");

        fs::remove_all(temp_root, ignored);
    }

    // #5928: real VFP9 SP2 output for these exact five expressions was
    // "l=Abc\nr=Abc\na=Abc\nli=abc\nmulti=ABC" (retained differential
    // evidence: /home/rich/temp/vfp9-probes/trim-parse-56.{prg,out}).
    // LTRIM/RTRIM/ALLTRIM's optional nFlags/cParseStringN arguments strip
    // a character SET (not a literal substring) from the requested
    // edge(s); flag 0/omitted compares case-sensitively, flag 1
    // case-insensitively; multiple parse-string arguments contribute to
    // one combined character set.
    void test_trim_family_supports_parse_characters_and_flags()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_trim_parse_characters";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "trim_parse.prg";
        write_text(
            main_path,
            "cLeft = LTRIM('xxAbc', 0, 'x')\n"
            "cRight = RTRIM('Abcxx', 0, 'x')\n"
            "cBoth = ALLTRIM('xxAbcxx', 0, 'x')\n"
            "cLeftInsensitive = LTRIM('XXabc', 1, 'x')\n"
            "cMulti = ALLTRIM('xyABCyx', 0, 'x', 'y')\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "TRIM-family parse-character script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("cleft", "Abc");
        check("cright", "Abc");
        check("cboth", "Abc");
        check("cleftinsensitive", "abc");
        check("cmulti", "ABC");

        fs::remove_all(temp_root, ignored);
    }

    // #5956 PR review (chatgpt-codex-connector, P1): a multi-character
    // cParseStringN argument is a whole removable token, not a union of
    // individual characters -- LTRIM('xHello', 0, 'xy') must leave
    // "xHello" untouched (the complete two-character token "xy" is not
    // present as a prefix; only the character-class-union bug would
    // wrongly strip the lone leading 'x'), while a string that does
    // start/end with the complete token has it removed as one unit,
    // repeated for consecutive whole-token occurrences.
    void test_trim_family_matches_whole_parse_string_tokens()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_trim_whole_token";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "trim_whole_token.prg";
        write_text(
            main_path,
            "cPartialNoMatch = LTRIM('xHello', 0, 'xy')\n"
            "cWholeTokenMatch = LTRIM('xyxyHello', 0, 'xy')\n"
            "cWholeTokenRight = RTRIM('HelloAbAb', 0, 'Ab')\n"
            "cConvertedToken = LTRIM('11Hello', 0, 11)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "TRIM-family whole-token script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("cpartialnomatch", "xHello");
        check("cwholetokenmatch", "Hello");
        check("cwholetokenright", "Hello");
        check("cconvertedtoken", "Hello");

        fs::remove_all(temp_root, ignored);
    }

    void test_trim_parse_tokens_do_not_duplicate_evaluated_character_arguments()
    {
#if defined(__linux__) && !defined(COPPERFIN_TRIM_TEST_ASAN)
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_trim_token_amplification";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        std::string repeated_arguments;
        for (std::size_t index = 0U; index < 200U; ++index) {
            repeated_arguments += ",t";
        }
        const auto write_case = [&](const fs::path& path, bool trim) {
            write_text(
                path,
                "s=REPLICATE('a',1000000)\n"
                "t=REPLICATE('a',999999)+'b'\n"
                "hit=" + std::string(trim ? "LEN(LTRIM(s,0" : "LEN(s") +
                    repeated_arguments + std::string(trim ? "))" : ")") + "\n"
                "RETURN\n");
        };
        const fs::path control_path = temp_root / "control.prg";
        const fs::path trim_path = temp_root / "trim.prg";
        write_case(control_path, false);
        write_case(trim_path, true);

        const auto run_capped = [&](const fs::path& path) {
            const pid_t child = ::fork();
            expect(child >= 0, "#7342: fork should create the capped public-PRG child");
            if (child == 0) {
                constexpr rlim_t address_cap = 512ULL * 1024ULL * 1024ULL;
                const rlimit limit{address_cap, address_cap};
                if (::setrlimit(RLIMIT_AS, &limit) != 0) {
                    _exit(2);
                }
                auto session = copperfin::runtime::PrgRuntimeSession::create(
                    make_runtime_session_options(path.string(), temp_root.string()));
                const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
                const auto hit = state.globals.find("hit");
                const bool passed = state.completed && hit != state.globals.end() &&
                    copperfin::runtime::format_value(hit->second) == "1000000";
                _exit(passed ? 0 : 3);
            }
            if (child < 0) {
                return false;
            }
            int status = 0;
            return ::waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == 0;
        };

        expect(run_capped(control_path),
               "#7342: the same-argument LEN control should complete under the 512 MiB address cap");
        expect(run_capped(trim_path),
               "#7342: LTRIM should not duplicate 200 already-evaluated 1 MiB parse tokens under the cap");
        fs::remove_all(temp_root, ignored);
#endif
    }

    void test_alines_and_line_search_bound_intermediate_memory()
    {
#if defined(__linux__) && !defined(COPPERFIN_TRIM_TEST_ASAN)
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_alines_line_search_memory_bound";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "bounded_lines.prg";
        write_text(
            main_path,
            "DIMENSION aLines[2]\n"
            "aLines[1] = 'old-value'\n"
            "nAtLimit = ALINES(aLines, REPLICATE('x,',64999) + 'x', 0, ',')\n"
            "nArrayAtLimit = ALEN(aLines)\n"
            "aLines[1] = 'preserved'\n"
            "splitSource = REPLICATE('x,',64999) + REPLICATE('x',4000000)\n"
            "nMultiToken = ALINES(aSplitLines, splitSource, 0, ',', 'z')\n"
            "firstMultiToken = aSplitLines[1]\n"
            "lastMultiTokenLength = LEN(aSplitLines[65000])\n"
            "nFoundToken = ALINES(aFoundToken, 'one::two:three', 0, '::', ':')\n"
            "firstFoundToken = aFoundToken[1]\n"
            "lastFoundToken = aFoundToken[3]\n"
            "nError = 0\n"
            "TRY\n"
            "  nOverLimit = ALINES(aLines, REPLICATE('x,',2000000), 0, ',')\n"
            "CATCH TO oError\n"
            "  nError = oError.ErrorNo\n"
            "ENDTRY\n"
            "nArrayAfterError = ALEN(aLines)\n"
            "firstAfterError = aLines[1]\n"
            "lineSource = REPLICATE(CHR(10),8000000)\n"
            "atlineMiss = ATLINE('z', lineSource)\n"
            "atclineMiss = ATCLINE('Z', lineSource)\n"
            "ratlineMiss = RATLINE('z', lineSource, 2)\n"
            "RETURN\n");

        const pid_t child = ::fork();
        expect(child >= 0, "#7285: fork should create the capped public-PRG child");
        if (child == 0) {
            ::alarm(20U);
            constexpr rlim_t address_cap = 256ULL * 1024ULL * 1024ULL;
            const rlimit limit{address_cap, address_cap};
            if (::setrlimit(RLIMIT_AS, &limit) != 0) {
                _exit(2);
            }
            auto session = copperfin::runtime::PrgRuntimeSession::create(
                make_runtime_session_options(main_path.string(), temp_root.string()));
            const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
            const auto value = [&](const std::string& name) -> std::string {
                const auto found = state.globals.find(name);
                return found == state.globals.end()
                    ? std::string{}
                    : copperfin::runtime::format_value(found->second);
            };
            const bool passed = state.completed &&
                value("natlimit") == "65000" &&
                value("narrayatlimit") == "65000" &&
                value("nerror") == "230" &&
                value("narrayaftererror") == "65000" &&
                value("firstaftererror") == "preserved" &&
                value("nmultitoken") == "65000" &&
                value("firstmultitoken") == "x" &&
                value("lastmultitokenlength") == "4000000" &&
                value("nfoundtoken") == "3" &&
                value("firstfoundtoken") == "one" &&
                value("lastfoundtoken") == "three" &&
                value("atlinemiss") == "0" &&
                value("atclinemiss") == "0" &&
                value("ratlinemiss") == "0";
            _exit(passed ? 0 : 3);
        }

        int status = 0;
        const bool passed = child > 0 && ::waitpid(child, &status, 0) == child &&
            WIFEXITED(status) && WEXITSTATUS(status) == 0;
        expect(passed,
               "#7285: ALINES should reject after the supported array bound and line search should scan many lines under a 256 MiB cap");
        fs::remove_all(temp_root, ignored);
#endif
    }

    void test_alines_and_line_search_cooperate_with_session_cancellation()
    {
#if defined(__linux__) && !defined(COPPERFIN_TRIM_TEST_ASAN)
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_resource_bound_scan_cancel";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const auto run_cancelled = [&](
            const std::string& filename,
            const std::string& body,
            const std::size_t fire_on_poll) {
            const fs::path main_path = temp_root / filename;
            write_text(main_path, body);
            auto session = copperfin::runtime::PrgRuntimeSession::create(
                make_runtime_session_options(main_path.string(), temp_root.string()));
            resource_bound_scan_poll_entered.store(false, std::memory_order_relaxed);
            release_resource_bound_scan_poll.store(false, std::memory_order_relaxed);
            copperfin::runtime::test_hooks::set_resource_bound_scan_poll_test_hook(
                pause_at_resource_bound_scan_poll,
                fire_on_poll);

            copperfin::runtime::RuntimePauseState state;
            std::mutex runner_mutex;
            std::condition_variable runner_condition;
            bool runner_done = false;
            std::thread runner([&]() {
                state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
                {
                    std::lock_guard lock(runner_mutex);
                    runner_done = true;
                }
                runner_condition.notify_one();
            });
            std::thread watchdog([&]() {
                std::unique_lock lock(runner_mutex);
                if (!runner_condition.wait_for(lock, std::chrono::seconds(8), [&]() { return runner_done; })) {
                    std::cerr << "FAIL: #7285: resource-bounded scan cancellation exceeded the 8-second watchdog.\n";
                    std::abort();
                }
            });
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
            while (!resource_bound_scan_poll_entered.load(std::memory_order_acquire) &&
                   std::chrono::steady_clock::now() < deadline) {
                std::this_thread::yield();
            }
            const bool reached_scan = resource_bound_scan_poll_entered.load(std::memory_order_acquire);
            session.request_cancel();
            release_resource_bound_scan_poll.store(true, std::memory_order_release);
            runner.join();
            watchdog.join();
            copperfin::runtime::test_hooks::set_resource_bound_scan_poll_test_hook(nullptr, 0U);
            return reached_scan && !state.completed && state.message == "Async task cancelled.";
        };

        expect(run_cancelled(
                   "alines_cancel.prg",
                   "DIMENSION aLines[1]\n"
                   "aLines[1] = 'preserved'\n"
                   "n = ALINES(aLines, REPLICATE(CHR(10),8000000))\n"
                   "RETURN\n",
                   1U),
               "#7285: ALINES should observe session cancellation while scanning and before publishing a partial target array");
        expect(run_cancelled(
                   "atline_cancel.prg",
                   "lineSource = REPLICATE(CHR(10),8000000)\n"
                   "n = ATLINE('z', lineSource)\n"
                   "RETURN\n",
                   1U),
               "#7285: ATLINE should observe session cancellation while scanning many lines");
        expect(run_cancelled(
                   "alines_token_cancel.prg",
                   "sourceText = REPLICATE('a',16000000)\n"
                   "splitToken = REPLICATE('a',8000000)+'b'\n"
                   "n = ALINES(aLines, sourceText, 0, splitToken)\n"
                   "RETURN\n",
                   2U),
               "#7285: ALINES should observe cancellation while preparing a long parse-token matcher");
        expect(run_cancelled(
                   "alines_token_search_cancel.prg",
                   "sourceText = REPLICATE('a',16000000)\n"
                   "splitToken = REPLICATE('a',100000)+'b'\n"
                   "n = ALINES(aLines, sourceText, 0, splitToken)\n"
                   "RETURN\n",
                   100U),
               "#7285: ALINES should observe cancellation while scanning a long frame for a parse token");
        expect(run_cancelled(
                   "atcline_match_cancel.prg",
                   "lineSource = REPLICATE('a',8000000)\n"
                   "n = ATCLINE('z', lineSource)\n"
                   "RETURN\n",
                   7814U),
               "#7285: ATCLINE should observe cancellation while matching within one long line");
        expect(run_cancelled(
                   "atcline_casefold_cancel.prg",
                   "needle = REPLICATE('a',2000000)\n"
                   "n = ATCLINE(needle, 'x')\n"
                   "RETURN\n",
                   2U),
               "#7285: ATCLINE should observe cancellation while case-folding a long needle");
        fs::remove_all(temp_root, ignored);
#endif
    }

    void test_like_wildcard_suffix_matching_is_bounded_and_cancellable()
    {
#if defined(__linux__) && !defined(COPPERFIN_TRIM_TEST_ASAN)
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_like_bounded_work";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "like_bounded_work.prg";
        write_text(
            main_path,
            "n=24000\n"
            "suffix=REPLICATE('a',n/2)\n"
            "miss=REPLICATE('a',n)+'c'\n"
            "hit=REPLICATE('a',n)+'b'\n"
            "linear=REPLICATE('a',1000000)\n"
            "byteMiss=LIKE('*'+suffix+'b',miss)\n"
            "byteHit=LIKE('*'+suffix+'b',hit)\n"
            "byteShort=LIKE('*b',miss)\n"
            "byteLinear=LIKE(linear,linear)\n"
            "literalN=96000\n"
            "literalSuffix=REPLICATE('a',literalN/2)\n"
            "literalText=REPLICATE('a',literalN)+'*c'\n"
            "byteLiteralMiss=LIKE('*'+literalSuffix+'b',literalText)\n"
            "scalarMiss=LIKEC('*'+suffix+'b',miss)\n"
            "scalarHit=LIKEC('*'+suffix+'b',hit)\n"
            "scalarShort=LIKEC('*b',miss)\n"
            "scalarLinear=LIKEC(linear,linear)\n"
            "scalarLiteralMiss=LIKEC('*'+literalSuffix+'b',literalText)\n"
            "RETURN\n");

        const pid_t child = ::fork();
        expect(child >= 0, "#7339: fork should create the capped public-PRG child");
        if (child == 0) {
            constexpr rlim_t address_cap = 512ULL * 1024ULL * 1024ULL;
            const rlimit limit{address_cap, address_cap};
            if (::setrlimit(RLIMIT_AS, &limit) != 0) {
                _exit(2);
            }
            auto session = copperfin::runtime::PrgRuntimeSession::create(
                make_runtime_session_options(main_path.string(), temp_root.string()));
            const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
            const auto is = [&](const std::string& name, bool expected) {
                const auto found = state.globals.find(name);
                return found != state.globals.end() && found->second.boolean_value == expected;
            };
            const bool passed = state.completed &&
                is("bytemiss", false) && is("bytehit", true) && is("byteshort", false) &&
                is("bytelinear", true) && is("byteliteralmiss", false) &&
                is("scalarmiss", false) && is("scalarhit", true) && is("scalarshort", false) &&
                is("scalarlinear", true) && is("scalarliteralmiss", false);
            _exit(passed ? 0 : 3);
        }

        bool completed = false;
        int child_status = -1;
        if (child > 0) {
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(8);
            int status = 0;
            while (std::chrono::steady_clock::now() < deadline) {
                const pid_t result = ::waitpid(child, &status, WNOHANG);
                if (result == child) {
                    child_status = status;
                    completed = WIFEXITED(status) && WEXITSTATUS(status) == 0;
                    break;
                }
                if (result < 0) {
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            if (!completed) {
                (void)::kill(child, SIGKILL);
                (void)::waitpid(child, &status, 0);
            }
        }
        expect(completed,
               "#7339: LIKE/LIKEC ordinary and literal-star pathological misses plus matching/short controls should finish under the 8-second watchdog; status=" +
                   std::to_string(child_status));
        fs::remove_all(temp_root, ignored);
#endif

        std::size_t cancellation_polls = 0U;
        bool cancelled = false;
        try {
            (void)copperfin::runtime::evaluate_string_function(
                "like",
                {copperfin::runtime::make_string_value("*" + std::string(5000U, 'a') + "b"),
                 copperfin::runtime::make_string_value(std::string(10000U, 'a') + "c")},
                false,
                80U,
                [](const std::string&) { return std::string{}; },
                [&]() {
                    return ++cancellation_polls >= 15U;
                });
        } catch (const copperfin::runtime::PrgStringFunctionCancellation&) {
            cancelled = true;
        }
        expect(cancellation_polls >= 15U && cancelled,
               "#7339: LIKE should poll cancellation during packed text traversal");

        cancellation_polls = 0U;
        cancelled = false;
        try {
            (void)copperfin::runtime::evaluate_string_function(
                "like",
                {copperfin::runtime::make_string_value("*" + std::string(5000U, 'a') + "b"),
                 copperfin::runtime::make_string_value(std::string(10000U, 'a') + "*c")},
                false,
                80U,
                [](const std::string&) { return std::string{}; },
                [&]() {
                    return ++cancellation_polls >= 15U;
                });
        } catch (const copperfin::runtime::PrgStringFunctionCancellation&) {
            cancelled = true;
        }
        expect(cancellation_polls >= 15U && cancelled,
               "#7339: the literal-star compatibility path should remain cooperatively cancellable");

        namespace fs = std::filesystem;
        const fs::path cancel_root = fs::temp_directory_path() / "copperfin_like_session_cancel";
        std::error_code cancel_ignored;
        fs::remove_all(cancel_root, cancel_ignored);
        fs::create_directories(cancel_root);
        const fs::path cancel_path = cancel_root / "like_session_cancel.prg";
        write_text(
            cancel_path,
            "cExpr=\"LIKE('*'+REPLICATE('a',100000)+'b',REPLICATE('a',200000)+'*c')\"\n"
            "hit=&cExpr\n"
            "RETURN\n");
        auto cancel_session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(cancel_path.string(), cancel_root.string()));
        wildcard_match_poll_entered.store(false, std::memory_order_relaxed);
        release_wildcard_match_poll.store(false, std::memory_order_relaxed);
        // Poll 320 is after the initial pattern/text star scans and the
        // one-star classification scan, inside the long suffix comparison.
        copperfin::runtime::test_hooks::set_wildcard_match_poll_test_hook(
            pause_at_wildcard_match_poll,
            320U);
        copperfin::runtime::RuntimePauseState cancel_state;
        std::mutex runner_mutex;
        std::condition_variable runner_condition;
        bool runner_done = false;
        std::thread runner([&]() {
            cancel_state = cancel_session.run(copperfin::runtime::DebugResumeAction::continue_run);
            {
                std::lock_guard lock(runner_mutex);
                runner_done = true;
            }
            runner_condition.notify_one();
        });
        std::thread runner_watchdog([&]() {
            std::unique_lock lock(runner_mutex);
            if (!runner_condition.wait_for(
                    lock,
                    std::chrono::seconds(8),
                    [&]() { return runner_done; })) {
                std::cerr << "FAIL: #7339: deterministic session cancellation runner exceeded the 8-second watchdog.\n";
                std::abort();
            }
        });
        const auto poll_deadline =
            std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while (!wildcard_match_poll_entered.load(std::memory_order_acquire) &&
               std::chrono::steady_clock::now() < poll_deadline) {
            std::this_thread::yield();
        }
        const bool reached_matcher =
            wildcard_match_poll_entered.load(std::memory_order_acquire);
        cancel_session.request_cancel();
        release_wildcard_match_poll.store(true, std::memory_order_release);
        runner.join();
        runner_watchdog.join();
        copperfin::runtime::test_hooks::set_wildcard_match_poll_test_hook(nullptr, 0U);
        const bool emitted_cancel_event = std::any_of(
            cancel_state.events.begin(),
            cancel_state.events.end(),
            [](const copperfin::runtime::RuntimeEvent& event) {
                return event.category == "runtime.task.cancelled";
            });
        expect(reached_matcher && !cancel_state.completed &&
                   cancel_state.message == "Async task cancelled." &&
                   emitted_cancel_event,
               "#7339: deterministic in-flight session cancellation during literal-star-compatible LIKE should use the runtime cancellation path; reached_matcher=" +
                   std::string(reached_matcher ? "true" : "false") +
                   " completed=" + std::string(cancel_state.completed ? "true" : "false") +
                   " message=" + cancel_state.message +
                   " cancel_event=" + (emitted_cancel_event ? "true" : "false"));

        const fs::path watch_path = cancel_root / "like_watch_cancel.prg";
        write_text(watch_path, "x=1\ny=2\nRETURN\n");
        auto watch_session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(watch_path.string(), cancel_root.string()));
        watch_session.add_breakpoint({.file_path = watch_path.string(), .line = 2});
        const auto watch_pause =
            watch_session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(watch_pause.reason == copperfin::runtime::DebugPauseReason::breakpoint,
               "#7339: watch cancellation control should pause on the requested frame");
        watch_session.request_cancel();
        const auto cancelled_watch = watch_session.evaluate_watch_expression(
            "LIKE('*'+REPLICATE('a',1000)+'b',REPLICATE('a',2000)+'c')");
        expect(!cancelled_watch.ok && cancelled_watch.message == "Async task cancelled.",
               "#7339: watch evaluation should preserve the standard cancellation message");
        fs::remove_all(cancel_root, cancel_ignored);
    }

    void test_like_packed_nfa_preserves_wildcard_semantics()
    {
        const auto reference_match = [](const std::string& pattern, const std::string& text) {
            std::size_t pattern_index = 0U;
            std::size_t text_index = 0U;
            const std::size_t no_star = std::numeric_limits<std::size_t>::max();
            std::size_t saved_star = no_star;
            std::size_t saved_text = 0U;
            while (text_index < text.size()) {
                if (pattern_index < pattern.size() &&
                    (pattern[pattern_index] == '?' ||
                     pattern[pattern_index] == text[text_index])) {
                    ++pattern_index;
                    ++text_index;
                } else if (pattern_index < pattern.size() &&
                           pattern[pattern_index] == '*') {
                    saved_star = pattern_index++;
                    saved_text = text_index;
                } else if (saved_star != no_star) {
                    pattern_index = saved_star + 1U;
                    text_index = ++saved_text;
                } else {
                    return false;
                }
            }
            while (pattern_index < pattern.size() && pattern[pattern_index] == '*') {
                ++pattern_index;
            }
            return pattern_index == pattern.size();
        };
        const auto actual_match = [](const std::string& function,
                                     const std::string& pattern,
                                     const std::string& text) {
            const auto result = copperfin::runtime::evaluate_string_function(
                function,
                {copperfin::runtime::make_string_value(pattern),
                 copperfin::runtime::make_string_value(text)},
                false,
                80U,
                [](const std::string&) { return std::string{}; });
            return result.has_value() && result->boolean_value;
        };

        std::vector<std::string> patterns{std::string{}};
        std::vector<std::string> generation{std::string{}};
        for (std::size_t length = 1U; length <= 4U; ++length) {
            std::vector<std::string> next;
            for (const std::string& prefix : generation) {
                for (const char symbol : std::string{"ab?*"}) {
                    next.push_back(prefix + symbol);
                }
            }
            generation = next;
            patterns.insert(patterns.end(), generation.begin(), generation.end());
        }
        std::vector<std::string> texts{std::string{}};
        generation = {std::string{}};
        for (std::size_t length = 1U; length <= 5U; ++length) {
            std::vector<std::string> next;
            for (const std::string& prefix : generation) {
                next.push_back(prefix + 'a');
                next.push_back(prefix + 'b');
            }
            generation = next;
            texts.insert(texts.end(), generation.begin(), generation.end());
        }
        for (const std::string& pattern : patterns) {
            for (const std::string& text : texts) {
                const bool expected = reference_match(pattern, text);
                expect(actual_match("like", pattern, text) == expected,
                       "#7339: packed LIKE semantics differ for pattern=" + pattern + " text=" + text);
            }
        }

        for (const std::size_t literal_count : {61U, 62U, 63U, 64U, 65U, 126U, 127U}) {
            const std::string pattern = "*" + std::string(literal_count, 'a') + "?b";
            const std::string text = std::string(literal_count + 7U, 'a') + "xb";
            expect(actual_match("like", pattern, text) == reference_match(pattern, text),
                   "#7339: packed LIKE carry boundary differs at literal count " +
                       std::to_string(literal_count));
        }
        const std::string frequent_and_rare_pattern =
            "*" + std::string(1024U, 'a') + "b?c";
        const std::string frequent_and_rare_text =
            std::string(1024U, 'a') + "bxc";
        expect(actual_match("like", frequent_and_rare_pattern, frequent_and_rare_text),
               "#7339: frequent literal masks should compose with rare literals and question states");
        expect(actual_match("likec", "**猫?é*", "前猫xé後"),
               "#7339: LIKEC should collapse adjacent stars and consume one UTF-8 scalar for question");
        expect(!actual_match("likec", "猫??", "猫é"),
               "#7339: LIKEC question marks should count scalars rather than UTF-8 bytes");
        expect(!actual_match("like", "a*", "a*c"),
               "#7339: the short-pattern fast path should preserve prior literal-star precedence");
        expect(!actual_match("like", std::string(65U, 'a') + "*b",
                             std::string(65U, 'a') + "*c"),
               "#7339: literal-star input should preserve prior precedence across the packed threshold");
        const std::vector<std::pair<std::string, std::string>> literal_star_cases{
            {"*", "a*a"},
            {"a*", "a*c"},
            {"**", "**"},
            {"**", "***"},
            {"*a*", "x*a?"},
            {"*?b", "aa*xb"},
            {"***a", "**a"},
            {"*a*b", "xx*aayb"},
        };
        for (const auto& [suffix_pattern, suffix_text] : literal_star_cases) {
            const std::string pattern = std::string(65U, 'z') + suffix_pattern;
            const std::string text = std::string(65U, 'z') + suffix_text;
            expect(actual_match("like", pattern, text) == reference_match(pattern, text),
                   "#7339: packed literal-star LIKE precedence differs for suffix pattern=" +
                       suffix_pattern + " text=" + suffix_text);
            expect(actual_match("likec", pattern, text) == reference_match(pattern, text),
                   "#7339: packed literal-star LIKEC precedence differs for suffix pattern=" +
                       suffix_pattern + " text=" + suffix_text);
        }
        std::vector<std::string> literal_suffix_patterns{std::string{}};
        generation = {std::string{}};
        for (std::size_t length = 1U; length <= 3U; ++length) {
            std::vector<std::string> next;
            for (const std::string& prefix : generation) {
                for (const char symbol : std::string{"ab?*"}) {
                    next.push_back(prefix + symbol);
                }
            }
            generation = next;
            literal_suffix_patterns.insert(
                literal_suffix_patterns.end(), generation.begin(), generation.end());
        }
        std::vector<std::string> literal_suffix_texts{std::string{}};
        generation = {std::string{}};
        for (std::size_t length = 1U; length <= 4U; ++length) {
            std::vector<std::string> next;
            for (const std::string& prefix : generation) {
                for (const char symbol : std::string{"ab*"}) {
                    next.push_back(prefix + symbol);
                }
            }
            generation = next;
            literal_suffix_texts.insert(
                literal_suffix_texts.end(), generation.begin(), generation.end());
        }
        for (const std::string& suffix_pattern : literal_suffix_patterns) {
            const std::string pattern = std::string(65U, 'z') + suffix_pattern;
            for (const std::string& suffix_text : literal_suffix_texts) {
                if (suffix_text.find('*') == std::string::npos) {
                    continue;
                }
                const std::string text = std::string(65U, 'z') + suffix_text;
                const bool expected = reference_match(pattern, text);
                expect(actual_match("like", pattern, text) == expected,
                       "#7339: exhaustive packed literal-star LIKE precedence differs");
                expect(actual_match("likec", pattern, text) == expected,
                       "#7339: exhaustive packed literal-star LIKEC precedence differs");
            }
        }
        expect(actual_match("like", std::string(100000U, 'a') + "?",
                            std::string(100001U, 'a')),
               "#7339: long star-free question patterns should remain linear and preserve wildcard semantics");
    }

    // #5946: real VFP9 SP2 rejects SPACE(300000000) with error 1903,
    // "String is too long to fit." (retained differential evidence:
    // /home/rich/temp/vfp9-probes/space-allocation-74.{prg,out}), while
    // Copperfin previously attempted the allocation directly (measured
    // over 1 GiB peak RSS for that one call). SPACE() and REPLICATE()
    // must both reject a request beyond VFP9's documented Character
    // string-length ceiling before ever allocating, modeled on the same
    // ON ERROR capture pattern as test_at_c_rejects_nonpositive_occurrence
    // in test_prg_engine_functions.cpp.
    void test_space_and_replicate_reject_oversized_requests()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_space_replicate_oversized";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "space_replicate_oversized.prg";
        write_text(
            main_path,
            "PUBLIC nCapturedCode\n"
            "PUBLIC nCapturedCount\n"
            "PUBLIC cCapturedMessage\n"
            "PUBLIC nAfterError\n"
            "nCapturedCode = 0\n"
            "nCapturedCount = 0\n"
            "cCapturedMessage = ''\n"
            "nAfterError = 0\n"
            "ON ERROR DO HandleOversizedError\n"
            "cUnexpectedSpace = SPACE(300000000)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleOversizedError\n"
            "cUnexpectedReplicate = REPLICATE('ab', 20000000)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleOversizedError\n"
            "cUnexpectedReplicateOverflow = REPLICATE('a', 1e20)\n"
            "ON ERROR\n"
            "nAfterError = 42\n"
            "RETURN\n"
            "PROCEDURE HandleOversizedError\n"
            "nCapturedCount = nCapturedCount + 1\n"
            "nCapturedCode = ERROR()\n"
            "cCapturedMessage = MESSAGE()\n"
            "RETURN\n"
            "ENDPROC\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "SPACE/REPLICATE oversized-request script should recover through ON ERROR rather than "
               "allocating: " + state.message);

        const auto code = state.globals.find("ncapturedcode");
        expect(code != state.globals.end() && copperfin::runtime::format_value(code->second) == "1903",
               "an oversized SPACE()/REPLICATE() request should report VFP error 1903");
        const auto count = state.globals.find("ncapturedcount");
        expect(count != state.globals.end() && copperfin::runtime::format_value(count->second) == "3",
               "SPACE(300000000), REPLICATE('ab', 20000000), and an overflow-scale REPLICATE count should "
               "all report through ON ERROR");
        const std::string captured_message = [&] {
            const auto message = state.globals.find("ccapturedmessage");
            return message == state.globals.end() ? std::string{}
                                                   : copperfin::runtime::format_value(message->second);
        }();
        const auto catalog = copperfin::localization::load_catalogs(
            copperfin::localization::resolve_catalog_root(),
            copperfin::localization::select_locale());
        const std::string expected_message = catalog.translate(
            "Runtime.Prg.String.Error.StringTooLong");
        expect(captured_message == expected_message,
               "an oversized SPACE()/REPLICATE() request should use the active locale's string-too-long "
               "message");
        const auto after_error = state.globals.find("naftererror");
        expect(after_error != state.globals.end() && copperfin::runtime::format_value(after_error->second) == "42",
               "SPACE/REPLICATE oversized requests should resume after their ON ERROR handler");

        fs::remove_all(temp_root, ignored);
    }

    // #5968 PR review (chatgpt-codex-connector, P2): the ceiling check
    // must compare against the same truncated-toward-zero value the
    // allocation itself uses, not the raw fractional argument --
    // SPACE(16777184.5) truncates to exactly the permitted 16,777,184
    // bytes and must succeed, and REPLICATE() with a ten-byte source and
    // a count of 1677718.5 truncates to a count of 1677718 (product
    // 16,777,180 bytes, under the ceiling) and must also succeed. An
    // earlier version of the fix compared the ceiling against the raw
    // double and wrongly rejected both.
    void test_space_and_replicate_accept_values_truncating_to_the_ceiling()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_space_replicate_ceiling_boundary";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "space_replicate_ceiling_boundary.prg";
        write_text(
            main_path,
            "nSpaceAtCeiling = LEN(SPACE(16777184.5))\n"
            "nReplicateAtCeiling = LEN(REPLICATE('0123456789', 1677718.5))\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "SPACE/REPLICATE values truncating to the ceiling should succeed, not raise error 1903: " +
                   state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("nspaceatceiling", "16777184");
        check("nreplicateatceiling", "16777180");

        fs::remove_all(temp_root, ignored);
    }

    // #5948: real VFP9 SP2 output for these exact three expressions was
    // "PADL_LONG=[abc]\nPADR_LONG=[abc]\nPADC_LONG=[abc]" (retained
    // differential evidence:
    // /home/rich/temp/vfp9-probes/pad-contract-78.{prg,out}). VFP9
    // truncates an over-length source to its leftmost width characters
    // for PADL(), PADR(), and PADC() alike, regardless of which side
    // each function pads on when the source is too short. PADR() was
    // already correct; PADL() previously kept the rightmost characters
    // (a plausible-seeming but wrong mirror of its own padding side) and
    // PADC() centered the clip -- neither matches VFP9's actual,
    // side-independent leftmost-retention rule. This is distinct from
    // #5907, which covers repeating a multi-character pad string when
    // padding (not truncating) -- not attempted here.
    void test_padl_padr_padc_truncate_to_leftmost_characters()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_pad_truncate_leftmost";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "pad_truncate_leftmost.prg";
        write_text(
            main_path,
            "cPadlLong = PADL('abcdef', 3)\n"
            "cPadrLong = PADR('abcdef', 3)\n"
            "cPadcLong = PADC('abcdef', 3)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "PADL/PADR/PADC leftmost-truncation script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("cpadllong", "abc");
        check("cpadrlong", "abc");
        check("cpadclong", "abc");

        fs::remove_all(temp_root, ignored);
    }

    // #5949: real VFP9 SP2 output for these exact expressions was
    // "EMPTY_EMPTY=0\nABC_EMPTY=1\nSPACES_EMPTY=1\nNUM_EMPTY=[]" and
    // "NUM1=[abc]\nNUM2=[]\nNUM0=[]\nNUMNEG=[]" (retained differential
    // evidence: /home/rich/temp/vfp9-probes/getword-empty-delimiter-80.
    // {prg,out} and -81.{prg,out}). With an empty delimiter,
    // GETWORDCOUNT() counts a nonempty source (even one that is only
    // spaces, since an empty delimiter never matches to split on) as
    // exactly one word and an empty source as zero words; GETWORDNUM()
    // returns the source only for word index 1 of a nonempty source,
    // and an empty string for every other index (zero, negative, or
    // greater than 1) or an empty source.
    void test_getword_functions_handle_empty_delimiter()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_getword_empty_delimiter";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "getword_empty_delimiter.prg";
        write_text(
            main_path,
            "nCountEmptyEmpty = GETWORDCOUNT('', '')\n"
            "nCountAbcEmpty = GETWORDCOUNT('abc', '')\n"
            "nCountSpacesEmpty = GETWORDCOUNT('   ', '')\n"
            "cNumEmptySource = GETWORDNUM('', 1, '')\n"
            "cNum1 = GETWORDNUM('abc', 1, '')\n"
            "cNum2 = GETWORDNUM('abc', 2, '')\n"
            "cNum0 = GETWORDNUM('abc', 0, '')\n"
            "cNumNeg = GETWORDNUM('abc', -1, '')\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "GETWORDCOUNT/GETWORDNUM empty-delimiter script should complete: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end(), name + " should be present");
            if (it != state.globals.end())
            {
                expect(copperfin::runtime::format_value(it->second) == expected,
                       name + ": expected \"" + expected + "\", got \"" +
                           copperfin::runtime::format_value(it->second) + "\"");
            }
        };

        check("ncountemptyempty", "0");
        check("ncountabcempty", "1");
        check("ncountspacesempty", "1");
        check("cnumemptysource", "");
        check("cnum1", "abc");
        check("cnum2", "");
        check("cnum0", "");
        check("cnumneg", "");

        fs::remove_all(temp_root, ignored);
    }

    // #5951: real VFP9 SP2 output for these exact five expressions was
    // "AT0_ERR=11\nATCN_ERR=11\nRAT0_ERR=11\nRATCN_ERR=11" and
    // "ATCC0_ERR=11" (retained differential evidence:
    // /home/rich/temp/vfp9-probes/at-occurrence-boundary-82.{prg,out}
    // and atcc-occurrence-boundary-83.{prg,out}) -- VFP9 raises error 11
    // for a zero, negative, or non-finite occurrence argument to
    // AT()/ATC()/ATCC()/RAT()/RATC() rather than clamping it to
    // occurrence 1. Modeled on the AT_C() invalid-occurrence test's
    // ON ERROR capture pattern in test_prg_engine_functions.cpp; a
    // nonfinite argument (EXP(10000), the same construction that test
    // uses) is included on the same "out of range" basis as the
    // VFP9-verified zero/negative boundary values.
    void test_at_family_rejects_invalid_occurrence()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_at_family_invalid_occurrence";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "at_family_invalid_occurrence.prg";
        write_text(
            main_path,
            "PUBLIC nCapturedCode\n"
            "PUBLIC nCapturedCount\n"
            "PUBLIC cCapturedMessage\n"
            "PUBLIC nAfterError\n"
            "nCapturedCode = 0\n"
            "nCapturedCount = 0\n"
            "cCapturedMessage = ''\n"
            "nAfterError = 0\n"
            "ON ERROR DO HandleAtFamilyError\n"
            "nUnexpectedAt = AT('a', 'a', 0)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleAtFamilyError\n"
            "nUnexpectedAtc = ATC('a', 'a', -1)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleAtFamilyError\n"
            "nUnexpectedAtcc = ATCC('a', 'a', 0)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleAtFamilyError\n"
            "nUnexpectedRat = RAT('a', 'a', 0)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleAtFamilyError\n"
            "nUnexpectedRatc = RATC('a', 'a', -1)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleAtFamilyError\n"
            "nUnexpectedNonfinite = AT('a', 'a', EXP(10000))\n"
            "ON ERROR\n"
            "nAfterError = 42\n"
            "RETURN\n"
            "PROCEDURE HandleAtFamilyError\n"
            "nCapturedCount = nCapturedCount + 1\n"
            "nCapturedCode = ERROR()\n"
            "cCapturedMessage = MESSAGE()\n"
            "RETURN\n"
            "ENDPROC\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "AT-family invalid-occurrence script should recover through ON ERROR: " + state.message);

        const auto code = state.globals.find("ncapturedcode");
        expect(code != state.globals.end() && copperfin::runtime::format_value(code->second) == "11",
               "AT()/ATC()/ATCC()/RAT()/RATC() with an invalid occurrence should report VFP error 11");
        const auto count = state.globals.find("ncapturedcount");
        expect(count != state.globals.end() && copperfin::runtime::format_value(count->second) == "6",
               "AT(0), ATC(-1), ATCC(0), RAT(0), RATC(-1), and a nonfinite occurrence should all report "
               "through ON ERROR");
        const std::string captured_message = [&] {
            const auto message = state.globals.find("ccapturedmessage");
            return message == state.globals.end() ? std::string{}
                                                   : copperfin::runtime::format_value(message->second);
        }();
        const auto catalog = copperfin::localization::load_catalogs(
            copperfin::localization::resolve_catalog_root(),
            copperfin::localization::select_locale());
        const std::string expected_message = catalog.translate(
            "Runtime.Prg.String.Error.InvalidOccurrence");
        expect(captured_message == expected_message,
               "AT-family invalid occurrence should use the active locale's invalid-argument message");
        const auto after_error = state.globals.find("naftererror");
        expect(after_error != state.globals.end() && copperfin::runtime::format_value(after_error->second) == "42",
               "AT-family invalid occurrence should resume after its ON ERROR handler");

        fs::remove_all(temp_root, ignored);
    }

    void test_val_accepts_leading_decimal_point()
    {
        // #5953: VAL() scanned for an integer digit before ever checking
        // for a decimal point and returned 0 immediately when none was
        // found, making the leading-decimal branch unreachable for
        // '.5', '-.5', '+.5', '.5e2', and '$.5'. Real VFP9 SP2 parses a
        // decimal point followed by at least one digit as a valid
        // fractional value even without an integer portion (confirmed
        // against actual VFP9 output, retained differential evidence:
        // /home/rich/temp/vfp9-probes/val-leading-decimal-87.{prg,out}).
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_val_leading_decimal";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "val_leading_decimal.prg";
        write_text(
            main_path,
            "nPlainLeadingDecimal = VAL('.5')\n"
            "nNegativeLeadingDecimal = VAL('-.5')\n"
            "nPositiveLeadingDecimal = VAL('+.5')\n"
            "nExponentLeadingDecimal = VAL('.5e2')\n"
            "nCurrencyLeadingDecimal = VAL('$.5')\n"
            "nBareDot = VAL('.')\n"
            "nNonNumeric = VAL('abc')\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "VAL leading-decimal script should complete: " + state.message);

        const auto check = [&](const char* name, const char* expected) {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end() && copperfin::runtime::format_value(it->second) == expected,
                   std::string("VAL leading-decimal: ") + name + " expected " + expected);
        };
        check("nplainleadingdecimal", "0.5");
        check("nnegativeleadingdecimal", "-0.5");
        check("npositiveleadingdecimal", "0.5");
        check("nexponentleadingdecimal", "50");
        check("ncurrencyleadingdecimal", "0.5000");
        check("nbaredot", "0");
        check("nnonnumeric", "0");

        fs::remove_all(temp_root, ignored);
    }

    void test_val_respects_set_point_decimal_separator()
    {
        // #5954: VAL() hard-coded '.' as its only decimal separator and
        // never consulted SET POINT, so localized numeric text parsed
        // with the wrong magnitude after SET POINT TO ','. Real VFP9 SP2
        // parses the configured POINT character as the decimal separator
        // and stops at the alternate character (confirmed against actual
        // VFP9 output, retained differential evidence:
        // /home/rich/temp/vfp9-probes/val-set-point-89.{prg,out}).
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_val_set_point";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "val_set_point.prg";
        write_text(
            main_path,
            "nBeforeComma = VAL('1,5')\n"
            "nBeforeDot = VAL('1.5')\n"
            "SET POINT TO ','\n"
            "nCommaAsPoint = VAL('1,5')\n"
            "nDotStopsAtComma = VAL('1.5')\n"
            "nCurrencyCommaAsPoint = VAL('$1,5')\n"
            "SET POINT TO\n"
            "nRestoredDot = VAL('1.5')\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed, "VAL SET-POINT script should complete: " + state.message);

        const auto check = [&](const char* name, const char* expected) {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end() && copperfin::runtime::format_value(it->second) == expected,
                   std::string("VAL SET POINT: ") + name + " expected " + expected);
        };
        check("nbeforecomma", "1");
        check("nbeforedot", "1.5");
        check("ncommaaspoint", "1.5");
        check("ndotstopsatcomma", "1");
        check("ncurrencycommaaspoint", "1.5000");
        check("nrestoreddot", "1.5");

        fs::remove_all(temp_root, ignored);
    }

    // #6494: the Apple libc++ stream fallback rejected a representable subnormal because
    // libc++ sets failbit when strtod reports ERANGE. Checked directly on the shared parser
    // (including the negative boundary and malformed tails) so every platform runs it.
    void test_invariant_double_parser_accepts_subnormals_and_rejects_malformed_tokens()
    {
        const auto parse = [](const char *text) { return copperfin::platform::try_parse_invariant_double(text); };
        for (const auto &[text, expected] : {std::pair<const char *, double>{"1e-308", 1e-308},
                                             {"-1e-308", -1e-308},
                                             {"-1E-308", -1e-308},
                                             {"5e-324", 4.9406564584124654e-324},
                                             {"1e307", 1e307},
                                             {"-2.5", -2.5}})
        {
            const auto value = parse(text);
            expect(value.has_value() && *value == expected,
                   std::string("#6494: invariant parser should accept ") + text);
        }
        for (const char *text : {"1e-999", "1e309", "-1e309", "1e-308f", "1e-308x", "abc", "1.5x", "0x1p-1030"})
        {
            expect(!parse(text).has_value(), std::string("#6494: invariant parser should reject ") + text);
        }
    }

    void test_val_raises_numeric_overflow_for_out_of_range_magnitudes()
    {
        // #6146: VAL() collapsed every std::from_chars range failure --
        // overflow (magnitude too large) and underflow (magnitude too
        // small) alike -- to a silently returned 0.0, and never checked
        // an in-IEEE-double-range value against VFP9's own narrower
        // numeric ceiling at all. Real VFP9 SP2 raises catchable error
        // 39 ("Numeric overflow.") for any magnitude exceeding its own
        // ceiling -- it accepts 1E307 but rejects 1E308, 1.7E308,
        // 1.8E308, 1E309, and 1E999 (positive or negative sign) -- and
        // treats underflow (1E-999) as zero, not an error (confirmed
        // against actual VFP9 output, retained differential evidence:
        // /home/rich/temp/vfp9-probes/val-overflow-threshold-1789396768987627394/
        // {main.prg,vfp.out} and
        // val-boundaries-1789396712129717159/{main.prg,vfp.out}).
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_val_numeric_overflow";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "val_numeric_overflow.prg";
        // #6146 review: the classification of a range-failing parse must
        // use the token's true effective exponent (first significant
        // digit's place value plus the explicit exponent), not the
        // explicit exponent's sign alone -- these two adversarial
        // vectors decouple the two: 400 significant digits with a small
        // negative exponent is still overflow, and 400 leading fraction
        // zeros with a small positive exponent is still underflow. A
        // sign-only heuristic misclassifies both.
        const std::string adversarial_overflow_digits(400U, '9');
        const std::string adversarial_underflow_zeros(400U, '0');
        std::string script =
            "PUBLIC nCapturedCount\n"
            "PUBLIC nCapturedCode\n"
            "PUBLIC cCapturedMessage\n"
            "PUBLIC nAfterError\n"
            "nCapturedCount = 0\n"
            "nCapturedCode = 0\n"
            "cCapturedMessage = ''\n"
            "nAfterError = 0\n"
            // Accepted magnitudes (including VFP9's own boundary, 1E307)
            // run outside any ON ERROR handler -- an unexpected error
            // here would fault the whole script and fail this test via
            // its completion check.
            "nVal1e307 = VAL('1E307')\n"
            "nValNeg1e308Underflow = VAL('1E-308')\n"
            "nValExtremeUnderflow = VAL('1E-999')\n"
            "nValAdversarialUnderflow = VAL('0." + adversarial_underflow_zeros + "1E1')\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected1 = VAL('1E308')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected2 = VAL('1.7E308')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected3 = VAL('1.8E308')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected4 = VAL('1E309')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected5 = VAL('1E999')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected6 = VAL('-1E308')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected7 = VAL('-1E999')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected8 = VAL('$99999999999999999999')\n"
            "ON ERROR\n"
            "ON ERROR DO HandleValOverflowError\n"
            "nUnexpected9 = VAL('" + adversarial_overflow_digits + "E-1')\n"
            "ON ERROR\n"
            "nAfterError = 42\n"
            "RETURN\n"
            "PROCEDURE HandleValOverflowError\n"
            "nCapturedCount = nCapturedCount + 1\n"
            "nCapturedCode = ERROR()\n"
            "cCapturedMessage = MESSAGE()\n"
            "RETURN\n"
            "ENDPROC\n";
        write_text(main_path, script);

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "VAL numeric-overflow script should recover through ON ERROR and complete: " + state.message);

        const auto check = [&](const char* name, const char* expected) {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end() && copperfin::runtime::format_value(it->second) == expected,
                   std::string("VAL numeric overflow: ") + name + " expected " + expected);
        };
        // #6146 review: assert the accepted boundary values' actual
        // parsed magnitude, not merely that no error was raised.
        // format_value()/value_as_string() is unsuitable here -- its
        // "is this basically an integer" heuristic
        // (std::abs(x - std::round(x)) < 0.000001) is true for any
        // finite double at this magnitude (doubles lose sub-integer
        // precision long before 1E307), which routes it into
        // std::llround(), an operation whose result is undefined
        // behavior once the rounded value exceeds a 64-bit integer's
        // range -- a separate, pre-existing formatting defect (filed
        // as its own issue) unrelated to VAL()'s own overflow/underflow
        // detection under test here. Comparing the raw PrgValue field
        // directly sidesteps that unrelated bug entirely.
        const auto check_numeric_close = [&](const char* name, double expected_value) {
            const auto it = state.globals.find(name);
            const bool found = it != state.globals.end()
                && it->second.kind == copperfin::runtime::PrgValueKind::number;
            const double actual = found ? it->second.number_value : 0.0;
            const double relative_error = found
                ? std::fabs(actual - expected_value) / std::fabs(expected_value)
                : std::numeric_limits<double>::infinity();
            expect(found && relative_error < 1e-9,
                   std::string("VAL numeric overflow: ") + name + " expected a Number near "
                       + std::to_string(expected_value));
        };
        check_numeric_close("nval1e307", 1e307);
        check_numeric_close("nvalneg1e308underflow", 1e-308);
        check("nvalextremeunderflow", "0");
        check("nvaladversarialunderflow", "0");
        check("ncapturedcount", "9");
        check("ncapturedcode", "39");
        check("naftererror", "42");
        const auto message = state.globals.find("ccapturedmessage");
        expect(message != state.globals.end() && copperfin::runtime::format_value(message->second) == "Numeric overflow.",
               "VAL numeric overflow should surface real VFP9's error 39 message text");

        fs::remove_all(temp_root, ignored);
    }

    void test_transform_and_str_render_numeric_overflow_as_asterisks()
    {
        // #6144: a non-finite Numeric (IEEE infinity, reached via
        // EXP(1000) -- a valid VFP9 Numeric overflow, not a catchable
        // error) leaked the raw C++ stream spelling "inf"/"-inf"/"nan"
        // through TRANSFORM()'s pictureless path and STR()'s default/
        // explicit-width path. Real VFP9 SP2 keeps the VFP Numeric
        // result contract and fills the value's display width with
        // asterisks instead (confirmed against actual VFP9 output,
        // retained differential evidence:
        // /home/rich/temp/vfp9-probes/nonfinite-format-6143a/
        // {main.prg,result.out}). TRANSFORM() with a digit-only picture
        // ('999') already handled this correctly before this fix
        // (format_digit_only_numeric_picture() already asterisk-fills
        // non-finite values) and is included here as a non-regression
        // check, not a new behavior.
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_nonfinite_display";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "nonfinite_display.prg";
        write_text(
            main_path,
            "PUBLIC cTransformPictureless\n"
            "PUBLIC cTransformDigitPicture\n"
            "PUBLIC cTransformSymbolPicture\n"
            "PUBLIC cTransformFunctionCodePicture\n"
            "PUBLIC cTransformNegativePictureless\n"
            "PUBLIC cTransformNegativeSymbolPicture\n"
            "PUBLIC cStrDefault\n"
            "PUBLIC cStrExplicitWidth\n"
            "PUBLIC cStrNegativeDefault\n"
            "SET DECIMALS TO 2\n"
            "nOverflow = EXP(1000)\n"
            "nNegativeOverflow = -EXP(1000)\n"
            "cTransformPictureless = TRANSFORM(nOverflow)\n"
            "cTransformDigitPicture = TRANSFORM(nOverflow, '999')\n"
            "cTransformSymbolPicture = TRANSFORM(nOverflow, '999,999.99')\n"
            "cTransformFunctionCodePicture = TRANSFORM(nOverflow, '@B 999,999.99')\n"
            "cTransformNegativePictureless = TRANSFORM(nNegativeOverflow)\n"
            "cTransformNegativeSymbolPicture = TRANSFORM(nNegativeOverflow, '999,999.99')\n"
            "cStrDefault = STR(nOverflow)\n"
            "cStrExplicitWidth = STR(nOverflow, 20)\n"
            "cStrNegativeDefault = STR(nNegativeOverflow)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "Numeric-overflow display script should complete without faulting: " + state.message);

        const auto check = [&](const char* name, const char* expected) {
            const auto it = state.globals.find(name);
            expect(it != state.globals.end() && copperfin::runtime::format_value(it->second) == expected,
                   std::string("Numeric overflow display: ") + name + " expected " + expected);
        };
        // 9 default integer digits + DECIMALS(2) + 1 decimal point + 1
        // sign = 13, matching the retained VFP9 evidence exactly for a
        // function-call result assigned to a variable. VFP9's width for
        // overflow produced directly by an inline arithmetic expression
        // (e.g. 1E+308 * 1E+308) differs (40, not 13) and is a disclosed,
        // deliberately deferred gap -- not covered by this test.
        check("ctransformpictureless", "*************");
        check("ctransformdigitpicture", "***");
        check("ctransformsymbolpicture", "**********");
        check("ctransformfunctioncodepicture", "**********");
        check("ctransformnegativepictureless", "*************");
        check("ctransformnegativesymbolpicture", "**********");
        check("cstrdefault", "**********");
        check("cstrexplicitwidth", "********************");
        check("cstrnegativedefault", "**********");

        // A supported PRG expression cannot currently construct NaN: both
        // 0/0 and 1/0 raise runtime error 1 before producing a value, while
        // domain-limited numeric functions reject invalid inputs explicitly.
        // Copperfin nevertheless retains IEEE NaN as an internal/interoperable
        // Numeric and contains it at these VFP-facing display boundaries.
        const auto set_callback = [](const std::string& name) {
            return name == "DECIMALS" ? std::string{"2"} : std::string{};
        };
        const auto nan = copperfin::runtime::make_number_value(
            std::numeric_limits<double>::quiet_NaN());
        expect(nan.kind == copperfin::runtime::PrgValueKind::number &&
                   std::isnan(nan.number_value),
               "NaN should remain an internal/interoperable Numeric value");
        expect(copperfin::runtime::format_value_for_display(nan, set_callback) == "*************",
               "pictureless NaN display should be contained at the VFP-facing boundary");

        const auto nan_transform = copperfin::runtime::evaluate_string_function(
            "transform",
            {nan, copperfin::runtime::make_string_value("999,999.99")},
            false,
            80U,
            set_callback);
        expect(nan_transform.has_value() &&
                   copperfin::runtime::value_as_string(*nan_transform) == "**********",
               "symbol-picture TRANSFORM() should contain an interoperable NaN");

        const auto nan_str = copperfin::runtime::evaluate_string_function(
            "str",
            {nan, copperfin::runtime::make_number_value(20.0)},
            false,
            80U,
            set_callback);
        expect(nan_str.has_value() &&
                   copperfin::runtime::value_as_string(*nan_str) == "********************",
               "STR() should contain an interoperable NaN at its requested width");

        fs::remove_all(temp_root, ignored);
    }

    void test_str_nonfinite_width_and_decimals_follow_numeric_behavior()
    {
        using copperfin::runtime::PrgCompatibilityError;
        const double infinity = std::numeric_limits<double>::infinity();
        const double nan = std::numeric_limits<double>::quiet_NaN();

        const auto evaluate = [](const char* mode, const double width, const double decimals) {
            const auto set_callback = [mode](const std::string& name) {
                return name == "NUMERICBEHAVIOR" ? std::string(mode) : std::string{};
            };
            return copperfin::runtime::evaluate_string_function(
                "str",
                {copperfin::runtime::make_number_value(1.5),
                 copperfin::runtime::make_number_value(width),
                 copperfin::runtime::make_number_value(decimals)},
                false,
                80U,
                set_callback);
        };
        const auto expect_error_1908 = [&](const char* mode, const double width, const double decimals,
                                           const std::string& label) {
            try {
                (void)evaluate(mode, width, decimals);
                expect(false, label + " should raise error 1908");
            } catch (const PrgCompatibilityError& error) {
                expect(error.error_code() == 1908, label + " should raise error 1908");
            }
        };

        // Default mode rejects every raw non-finite argument, while explicit VFP9 mode reproduces its integer-
        // indefinite low bits (0) for NaN and negative infinity. Positive infinity remains above the maximum in
        // both modes. NaN needs direct dispatch coverage because no supported PRG expression constructs it.
        for (const double value : {nan, -infinity}) {
            expect_error_1908("COPPERFIN", value, 2.0, "COPPERFIN non-finite STR width");
            expect_error_1908("COPPERFIN", 10.0, value, "COPPERFIN non-finite STR decimals");

            const auto vfp_width = evaluate("VFP9", value, 2.0);
            expect(vfp_width.has_value() && copperfin::runtime::value_as_string(*vfp_width).empty(),
                   "VFP9 NaN/negative-infinity STR width should convert to zero");
            const auto vfp_decimals = evaluate("VFP9", 10.0, value);
            expect(vfp_decimals.has_value() &&
                       copperfin::runtime::value_as_string(*vfp_decimals) == "         2",
                   "VFP9 NaN/negative-infinity STR decimals should convert to zero");
        }
        for (const char* mode : {"COPPERFIN", "VFP9"}) {
            expect_error_1908(mode, infinity, 2.0, std::string(mode) + " positive-infinity STR width");
            expect_error_1908(mode, 10.0, infinity, std::string(mode) + " positive-infinity STR decimals");
        }

        const auto vfp9_set_callback = [](const std::string& name) {
            return name == "NUMERICBEHAVIOR" ? std::string{"VFP9"} : std::string{};
        };
        const auto exact_low_bit_one = copperfin::runtime::make_int64_value(
            std::numeric_limits<std::int64_t>::min() + 1);
        const auto exact_width = copperfin::runtime::evaluate_string_function(
            "str",
            {copperfin::runtime::make_number_value(1.0), exact_low_bit_one,
             copperfin::runtime::make_number_value(0.0)},
            false,
            80U,
            vfp9_set_callback);
        expect(exact_width.has_value() && copperfin::runtime::value_as_string(*exact_width) == "1",
               "VFP9 STR width should preserve an exact int64 operand's low 32 bits");
        const auto exact_decimals = copperfin::runtime::evaluate_string_function(
            "str",
            {copperfin::runtime::make_number_value(1.5), copperfin::runtime::make_number_value(10.0),
             exact_low_bit_one},
            false,
            80U,
            vfp9_set_callback);
        expect(exact_decimals.has_value() &&
                   copperfin::runtime::value_as_string(*exact_decimals) == "       1.5",
               "VFP9 STR decimals should preserve an exact int64 operand's low 32 bits");
    }

    void test_strtran_rejects_zero_occurrence_controls()
    {
        // #5952: STRTRAN()'s nStartOccurrence and nCount arguments both
        // treat zero as invalid, while a negative value is a distinct,
        // valid sentinel meaning "from/for all occurrences". Real VFP9
        // SP2 raises catchable error 11 for STRTRAN('aaa','a','x',0) and
        // STRTRAN('aaa','a','x',1,0), while STRTRAN('aaa','a','x',-1) and
        // STRTRAN('aaa','a','x',1,-1) both succeed (confirmed against
        // actual VFP9 output, retained differential evidence:
        // /home/rich/temp/vfp9-probes/strtran-boundary-84.{prg,out}).
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_strtran_zero_occurrence";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "strtran_zero_occurrence.prg";
        write_text(
            main_path,
            "PUBLIC nCapturedCode\n"
            "PUBLIC nCapturedCount\n"
            "PUBLIC cCapturedMessage\n"
            "PUBLIC nAfterError\n"
            "PUBLIC cStartNegative\n"
            "PUBLIC cLimitNegative\n"
            "nCapturedCode = 0\n"
            "nCapturedCount = 0\n"
            "cCapturedMessage = ''\n"
            "nAfterError = 0\n"
            "ON ERROR DO HandleStrtranError\n"
            "cUnexpectedStart = STRTRAN('aaa', 'a', 'x', 0)\n"
            "ON ERROR\n"
            "ON ERROR DO HandleStrtranError\n"
            "cUnexpectedLimit = STRTRAN('aaa', 'a', 'x', 1, 0)\n"
            "ON ERROR\n"
            "cStartNegative = STRTRAN('aaa', 'a', 'x', -1)\n"
            "cLimitNegative = STRTRAN('aaa', 'a', 'x', 1, -1)\n"
            "nAfterError = 42\n"
            "RETURN\n"
            "PROCEDURE HandleStrtranError\n"
            "nCapturedCount = nCapturedCount + 1\n"
            "nCapturedCode = ERROR()\n"
            "cCapturedMessage = MESSAGE()\n"
            "RETURN\n"
            "ENDPROC\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
        expect(state.completed,
               "STRTRAN zero-occurrence script should recover through ON ERROR: " + state.message);

        const auto code = state.globals.find("ncapturedcode");
        expect(code != state.globals.end() && copperfin::runtime::format_value(code->second) == "11",
               "STRTRAN() with a zero nStartOccurrence or nCount should report VFP error 11");
        const auto count = state.globals.find("ncapturedcount");
        expect(count != state.globals.end() && copperfin::runtime::format_value(count->second) == "2",
               "STRTRAN('aaa','a','x',0) and STRTRAN('aaa','a','x',1,0) should both report through ON ERROR");
        const std::string captured_message = [&] {
            const auto message = state.globals.find("ccapturedmessage");
            return message == state.globals.end() ? std::string{}
                                                    : copperfin::runtime::format_value(message->second);
        }();
        const auto catalog = copperfin::localization::load_catalogs(
            copperfin::localization::resolve_catalog_root(),
            copperfin::localization::select_locale());
        const std::string expected_message = catalog.translate(
            "Runtime.Prg.String.Error.InvalidOccurrence");
        expect(captured_message == expected_message,
               "STRTRAN zero-occurrence error should use the active locale's invalid-argument message");
        const auto after_error = state.globals.find("naftererror");
        expect(after_error != state.globals.end() && copperfin::runtime::format_value(after_error->second) == "42",
               "STRTRAN zero-occurrence error should resume after its ON ERROR handler");

        const auto start_negative = state.globals.find("cstartnegative");
        expect(start_negative != state.globals.end() && copperfin::runtime::format_value(start_negative->second) == "xxx",
               "STRTRAN('aaa','a','x',-1) should replace all occurrences, matching real VFP9's negative sentinel");
        const auto limit_negative = state.globals.find("climitnegative");
        expect(limit_negative != state.globals.end() && copperfin::runtime::format_value(limit_negative->second) == "xxx",
               "STRTRAN('aaa','a','x',1,-1) should replace all occurrences, matching real VFP9's negative sentinel");

        fs::remove_all(temp_root, ignored);
    }

    void test_numeric_coercion_of_blank_padded_string_does_not_fault()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_numeric_coercion_blank_string";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "coerce.prg";
        write_text(
            main_path,
            "nBlank = ROUND(SPACE(10), 2)\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);

        expect(state.completed,
               "#numeric-coercion: ROUND() on a space-padded blank string should not fault: " + state.message);

        const auto it = state.globals.find("nblank");
        if (it == state.globals.end())
        {
            expect(false, "nblank variable not found");
        }
        else
        {
            const std::string actual = copperfin::runtime::format_value(it->second);
            expect(actual == "0", "nblank: expected \"0\", got \"" + actual + "\"");
        }

        fs::remove_all(temp_root, ignored);
    }

    void test_ordering_comparisons_on_non_numeric_strings_do_not_fault()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_string_ordering_comparisons";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "ordering.prg";
        write_text(
            main_path,
            "cA = 'BRAVO'\n"
            "cB = 'APPLE'\n"
            "lGreater = cA > cB\n"
            "lLess = cA < cB\n"
            "lGreaterOrEqual = cA >= 'BRAVO'\n"
            "lLessOrEqual = cB <= cA\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);

        expect(state.completed,
               "#ordering-comparison: comparing two non-numeric strings with </>/</=/>= should not fault: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            const std::string actual = copperfin::runtime::format_value(it->second);
            expect(actual == expected, name + ": expected \"" + expected + "\", got \"" + actual + "\"");
        };

        check("lgreater", "true");
        check("lless", "false");
        check("lgreaterorequal", "true");
        check("llessorequal", "true");

        fs::remove_all(temp_root, ignored);
    }

    void test_between_on_non_numeric_strings_does_not_fault()
    {
        namespace fs = std::filesystem;
        const fs::path temp_root = fs::temp_directory_path() / "copperfin_string_between_non_numeric";
        std::error_code ignored;
        fs::remove_all(temp_root, ignored);
        fs::create_directories(temp_root);

        const fs::path main_path = temp_root / "between.prg";
        write_text(
            main_path,
            "lHit = BETWEEN('b', 'a', 'c')\n"
            "lMissLow = BETWEEN('a', 'b', 'c')\n"
            "lMissHigh = BETWEEN('z', 'a', 'c')\n"
            "RETURN\n");

        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);

        expect(state.completed,
               "#3697: BETWEEN() on non-numeric strings should not fault: " + state.message);

        const auto check = [&](const std::string &name, const std::string &expected)
        {
            const auto it = state.globals.find(name);
            if (it == state.globals.end())
            {
                expect(false, name + " variable not found");
                return;
            }
            const std::string actual = copperfin::runtime::format_value(it->second);
            expect(actual == expected, name + ": expected \"" + expected + "\", got \"" + actual + "\"");
        };

        check("lhit", "true");
        check("lmisslow", "false");
        check("lmisshigh", "false");

        fs::remove_all(temp_root, ignored);
    }

} // namespace

int main()
{
    test_numeric_formatting_ignores_host_global_locale();
    test_currency_stringification_ignores_grouping_locale();
    test_string_and_math_expression_functions();
    test_index_expression_trim_functions_preserve_non_space_whitespace();
    test_index_expression_padl_truncation_matches_runtime_padl();
    test_financial_and_misc_expression_functions();
    test_textmerge_set_state_and_delimiters();
    test_nested_macro_eval_textmerge_execscript_semantics();
    test_round_uses_decimal_half_away_from_zero_behavior();
    test_round_truncates_fractional_decimal_places_argument();
    test_chr_and_str_truncate_fractional_arguments();
    test_chr_rejects_out_of_range_character_code();
    test_str_rejects_oversized_width_instead_of_allocating();
    test_trim_family_supports_parse_characters_and_flags();
    test_trim_family_matches_whole_parse_string_tokens();
    test_trim_parse_tokens_do_not_duplicate_evaluated_character_arguments();
    test_alines_and_line_search_bound_intermediate_memory();
    test_alines_and_line_search_cooperate_with_session_cancellation();
    test_like_wildcard_suffix_matching_is_bounded_and_cancellable();
    test_like_packed_nfa_preserves_wildcard_semantics();
    test_space_and_replicate_reject_oversized_requests();
    test_space_and_replicate_accept_values_truncating_to_the_ceiling();
    test_padl_padr_padc_truncate_to_leftmost_characters();
    test_getword_functions_handle_empty_delimiter();
    test_at_family_rejects_invalid_occurrence();
    test_val_accepts_leading_decimal_point();
    test_val_respects_set_point_decimal_separator();
    test_invariant_double_parser_accepts_subnormals_and_rejects_malformed_tokens();
    test_val_raises_numeric_overflow_for_out_of_range_magnitudes();
    test_transform_and_str_render_numeric_overflow_as_asterisks();
    test_str_nonfinite_width_and_decimals_follow_numeric_behavior();
    test_strtran_rejects_zero_occurrence_controls();
    test_numeric_domain_errors_route_through_runtime_catalog();
    test_numeric_coercion_of_blank_padded_string_does_not_fault();
    test_ordering_comparisons_on_non_numeric_strings_do_not_fault();
    test_between_on_non_numeric_strings_does_not_fault();

    if (test_failures() != 0)
    {
        std::cerr << test_failures() << " test(s) failed.\n";
        return EXIT_FAILURE;
    }

    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}
