// Copyright © 2026 Richard M. Hamilton.
// SPDX-License-Identifier: GPL-3.0-only
// Additional permission: Copperfin Application, Runtime, and Toolchain Exception 1.0; see LICENSE.

#include "copperfin/localization/localization.h"
#include "copperfin/runtime/prg_engine.h"
#include "copperfin/vfp/dbf_table.h"
#include "test_environment_support.h"
#include "prg_engine_test_support.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace copperfin::sql_cursor_mutation_tests
{

using namespace copperfin::test_support;
using copperfin::test_support::ScopedEnvironmentValue;
using copperfin::test_support::set_env_value;

void test_sql_result_cursor_multi_field_replace_uses_original_values_for_later_expressions() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_replace_original_values";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path main_path = temp_root / "sql_replace_original_values.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "LOCATE FOR NAME = 'BRAVO'\n"
        "REPLACE NAME WITH 'Q', AMOUNT WITH LEN(NAME)\n"
        "cAfterName = NAME\n"
        "nAfterAmount = AMOUNT\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SQL multi-field REPLACE original-value script should complete");
    expect(state.sql_connections.empty(), "SQL multi-field REPLACE original-value script should disconnect its SQL handle");

    const auto exec = state.globals.find("nexec");
    const auto after_name = state.globals.find("caftername");
    const auto after_amount = state.globals.find("nafteramount");
    const auto disc = state.globals.find("ldisc");
    expect(exec != state.globals.end(), "SQLEXEC result should be captured for SQL multi-field REPLACE original-value parity");
    expect(after_name != state.globals.end(), "SQL multi-field REPLACE should expose the updated NAME");
    expect(after_amount != state.globals.end(), "SQL multi-field REPLACE should expose the later AMOUNT expression result");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured for SQL multi-field REPLACE original-value parity");

    if (exec != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec->second) == "1", "SQLEXEC should succeed before SQL multi-field REPLACE checks");
    }
    if (after_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(after_name->second) == "Q", "SQL multi-field REPLACE should still update the first assignment");
    }
    if (after_amount != state.globals.end()) {
        expect(copperfin::runtime::format_value(after_amount->second) == "5", "later SQL REPLACE expressions should read the original NAME value before any assignments are applied");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1", "SQLDISCONNECT should succeed after SQL multi-field REPLACE checks");
    }

    fs::remove_all(temp_root, ignored);
}

void test_sql_result_cursor_sql_style_mutation_parity() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_style_mutation_parity";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path main_path = temp_root / "sql_style_mutation_parity.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExecCust = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "nExecOther = SQLEXEC(nConn, 'select * from customers', 'sqlother')\n"
        "SELECT sqlother\n"
        "GO BOTTOM\n"
        "cAliasBefore = ALIAS()\n"
        "nOtherRecBefore = RECNO()\n"
        "nBeforeTarget = RECCOUNT('sqlcust')\n"
        "INSERT INTO sqlcust (ID, NAME, AMOUNT) VALUES (4, 'DELTA', 44)\n"
        "INSERT INTO sqlcust VALUES (5, 'ECHO', 55)\n"
        "DELETE FROM sqlcust WHERE NAME = 'BRAVO'\n"
        "cAliasAfter = ALIAS()\n"
        "nOtherRecAfter = RECNO()\n"
        "nAfterTarget = RECCOUNT('sqlcust')\n"
        "SELECT sqlcust\n"
        "LOCATE FOR NAME = 'DELTA'\n"
        "nDeltaId = ID\n"
        "cDeltaName = NAME\n"
        "nDeltaAmount = AMOUNT\n"
        "lDeltaDeleted = DELETED()\n"
        "LOCATE FOR NAME = 'ECHO'\n"
        "nEchoId = ID\n"
        "cEchoName = NAME\n"
        "nEchoAmount = AMOUNT\n"
        "lEchoDeleted = DELETED()\n"
        "GO 2\n"
        "cBravoName = NAME\n"
        "lBravoDeleted = DELETED()\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SQL-style mutation parity script should complete");
    expect(state.sql_connections.empty(), "SQL-style mutation parity script should disconnect its SQL handle");

    const auto exec_cust = state.globals.find("nexeccust");
    const auto exec_other = state.globals.find("nexecother");
    const auto alias_before = state.globals.find("caliasbefore");
    const auto other_rec_before = state.globals.find("notherrecbefore");
    const auto before_target = state.globals.find("nbeforetarget");
    const auto alias_after = state.globals.find("caliasafter");
    const auto other_rec_after = state.globals.find("notherrecafter");
    const auto after_target = state.globals.find("naftertarget");
    const auto delta_id = state.globals.find("ndeltaid");
    const auto delta_name = state.globals.find("cdeltaname");
    const auto delta_amount = state.globals.find("ndeltaamount");
    const auto delta_deleted = state.globals.find("ldeltadeleted");
    const auto echo_id = state.globals.find("nechoid");
    const auto echo_name = state.globals.find("cechoname");
    const auto echo_amount = state.globals.find("nechoamount");
    const auto echo_deleted = state.globals.find("lechodeleted");
    const auto bravo_name = state.globals.find("cbravoname");
    const auto bravo_deleted = state.globals.find("lbravodeleted");
    const auto disc = state.globals.find("ldisc");

    expect(exec_cust != state.globals.end(), "First SQLEXEC result should be captured for SQL-style mutation parity");
    expect(exec_other != state.globals.end(), "Second SQLEXEC result should be captured for SQL-style mutation parity");
    expect(alias_before != state.globals.end(), "Selected alias before SQL-style mutation should be captured");
    expect(other_rec_before != state.globals.end(), "Selected cursor pointer before SQL-style mutation should be captured");
    expect(before_target != state.globals.end(), "Target SQL cursor RECCOUNT() before INSERT INTO should be captured");
    expect(alias_after != state.globals.end(), "Selected alias after SQL-style mutation should be captured");
    expect(other_rec_after != state.globals.end(), "Selected cursor pointer after SQL-style mutation should be captured");
    expect(after_target != state.globals.end(), "Target SQL cursor RECCOUNT() after INSERT INTO should be captured");
    expect(delta_id != state.globals.end(), "field-list INSERT INTO should expose appended SQL ID");
    expect(delta_name != state.globals.end(), "field-list INSERT INTO should expose appended SQL NAME");
    expect(delta_amount != state.globals.end(), "field-list INSERT INTO should expose appended SQL AMOUNT");
    expect(delta_deleted != state.globals.end(), "field-list INSERT INTO should create a live SQL row");
    expect(echo_id != state.globals.end(), "schema-order INSERT INTO should expose appended SQL ID");
    expect(echo_name != state.globals.end(), "schema-order INSERT INTO should expose appended SQL NAME");
    expect(echo_amount != state.globals.end(), "schema-order INSERT INTO should expose appended SQL AMOUNT");
    expect(echo_deleted != state.globals.end(), "schema-order INSERT INTO should create a live SQL row");
    expect(bravo_name != state.globals.end(), "DELETE FROM should leave the matched SQL row readable");
    expect(bravo_deleted != state.globals.end(), "DELETE FROM should expose the matched SQL tombstone state");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured for SQL-style mutation parity");

    if (exec_cust != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec_cust->second) == "1", "First SQLEXEC should succeed before SQL-style mutation checks");
    }
    if (exec_other != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec_other->second) == "1", "Second SQLEXEC should succeed before SQL-style mutation checks");
    }
    if (alias_before != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_before->second)) == "SQLOTHER", "selected SQL alias should start on sqlother before SQL-style mutations");
    }
    if (other_rec_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_before->second) == "3", "selected SQL cursor should start at bottom before SQL-style mutations");
    }
    if (before_target != state.globals.end()) {
        expect(copperfin::runtime::format_value(before_target->second) == "3", "synthetic SQL result cursor should start with three rows before SQL-style inserts");
    }
    if (alias_after != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_after->second)) == "SQLOTHER", "INSERT INTO / DELETE FROM should preserve the selected SQL alias");
    }
    if (other_rec_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_after->second) == "3", "INSERT INTO / DELETE FROM should preserve the selected SQL cursor pointer");
    }
    if (after_target != state.globals.end()) {
        expect(copperfin::runtime::format_value(after_target->second) == "5", "two SQL-style INSERT INTO commands should append two synthetic SQL rows");
    }
    if (delta_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(delta_id->second) == "4", "field-list INSERT INTO should map SQL ID by field name");
    }
    if (delta_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(delta_name->second) == "DELTA", "field-list INSERT INTO should map SQL NAME by field name");
    }
    if (delta_amount != state.globals.end()) {
        expect(copperfin::runtime::format_value(delta_amount->second) == "44", "field-list INSERT INTO should map SQL AMOUNT by field name");
    }
    if (delta_deleted != state.globals.end()) {
        expect(copperfin::runtime::format_value(delta_deleted->second) == "false", "field-list INSERT INTO should append a non-deleted SQL row");
    }
    if (echo_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(echo_id->second) == "5", "schema-order INSERT INTO should map SQL ID by schema order");
    }
    if (echo_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(echo_name->second) == "ECHO", "schema-order INSERT INTO should map SQL NAME by schema order");
    }
    if (echo_amount != state.globals.end()) {
        expect(copperfin::runtime::format_value(echo_amount->second) == "55", "schema-order INSERT INTO should map SQL AMOUNT by schema order");
    }
    if (echo_deleted != state.globals.end()) {
        expect(copperfin::runtime::format_value(echo_deleted->second) == "false", "schema-order INSERT INTO should append a non-deleted SQL row");
    }
    if (bravo_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(bravo_name->second) == "BRAVO", "DELETE FROM should match the requested synthetic SQL row");
    }
    if (bravo_deleted != state.globals.end()) {
        expect(copperfin::runtime::format_value(bravo_deleted->second) == "true", "DELETE FROM should tombstone the matching synthetic SQL row");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1", "SQLDISCONNECT should succeed after SQL-style mutation checks");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.insert_into";
        }) &&
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.delete_from";
        }),
        "SQL-style mutation commands should emit INSERT INTO and DELETE FROM runtime events for synthetic SQL cursors");

    fs::remove_all(temp_root, ignored);
}

void test_sql_result_cursor_mutation_in_target_parity() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_mutation_in_target_parity";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path main_path = temp_root / "sql_mutation_in_target_parity.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExecCust = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "nExecOther = SQLEXEC(nConn, 'select * from customers', 'sqlother')\n"
        "SELECT sqlother\n"
        "GO BOTTOM\n"
        "cAliasBefore = ALIAS()\n"
        "nOtherRecBefore = RECNO()\n"
        "GO BOTTOM IN sqlcust\n"
        "nCustRecBefore = RECNO('sqlcust')\n"
        "REPLACE NAME WITH 'CHARLIEX' IN sqlcust\n"
        "cAliasAfterReplace = ALIAS()\n"
        "nOtherRecAfterReplace = RECNO()\n"
        "nCustRecAfterReplace = RECNO('sqlcust')\n"
        "DELETE FOR NAME = 'BRAVO' IN sqlcust\n"
        "cAliasAfterDelete = ALIAS()\n"
        "nOtherRecAfterDelete = RECNO()\n"
        "nCustRecAfterDelete = RECNO('sqlcust')\n"
        "RECALL FOR NAME = 'BRAVO' IN sqlcust\n"
        "cAliasAfterRecall = ALIAS()\n"
        "nOtherRecAfterRecall = RECNO()\n"
        "nCustRecAfterRecall = RECNO('sqlcust')\n"
        "SELECT sqlcust\n"
        "LOCATE FOR NAME = 'CHARLIEX'\n"
        "cTargetReplacedName = NAME\n"
        "LOCATE FOR NAME = 'BRAVO'\n"
        "lTargetBravoDeleted = DELETED()\n"
        "SELECT sqlother\n"
        "cAliasFinal = ALIAS()\n"
        "nOtherRecFinal = RECNO()\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SQL mutation IN-target parity script should complete");
    expect(state.sql_connections.empty(), "SQL mutation IN-target parity script should disconnect its SQL handle");

    const auto exec_cust = state.globals.find("nexeccust");
    const auto exec_other = state.globals.find("nexecother");
    const auto alias_before = state.globals.find("caliasbefore");
    const auto other_rec_before = state.globals.find("notherrecbefore");
    const auto cust_rec_before = state.globals.find("ncustrecbefore");
    const auto alias_after_replace = state.globals.find("caliasafterreplace");
    const auto other_rec_after_replace = state.globals.find("notherrecafterreplace");
    const auto cust_rec_after_replace = state.globals.find("ncustrecafterreplace");
    const auto alias_after_delete = state.globals.find("caliasafterdelete");
    const auto other_rec_after_delete = state.globals.find("notherrecafterdelete");
    const auto cust_rec_after_delete = state.globals.find("ncustrecafterdelete");
    const auto alias_after_recall = state.globals.find("caliasafterrecall");
    const auto other_rec_after_recall = state.globals.find("notherrecafterrecall");
    const auto cust_rec_after_recall = state.globals.find("ncustrecafterrecall");
    const auto target_replaced_name = state.globals.find("ctargetreplacedname");
    const auto target_bravo_deleted = state.globals.find("ltargetbravodeleted");
    const auto alias_final = state.globals.find("caliasfinal");
    const auto other_rec_final = state.globals.find("notherrecfinal");
    const auto disc = state.globals.find("ldisc");

    expect(exec_cust != state.globals.end(), "First SQLEXEC result should be captured for SQL mutation IN-target parity");
    expect(exec_other != state.globals.end(), "Second SQLEXEC result should be captured for SQL mutation IN-target parity");
    expect(alias_before != state.globals.end(), "Selected alias before targeted SQL mutation commands should be captured");
    expect(other_rec_before != state.globals.end(), "Selected SQL cursor RECNO() before targeted mutations should be captured");
    expect(cust_rec_before != state.globals.end(), "Target SQL cursor RECNO() before targeted mutations should be captured");
    expect(alias_after_replace != state.globals.end(), "Selected alias after REPLACE IN should be captured");
    expect(other_rec_after_replace != state.globals.end(), "Selected SQL cursor RECNO() after REPLACE IN should be captured");
    expect(cust_rec_after_replace != state.globals.end(), "Target SQL cursor RECNO() after REPLACE IN should be captured");
    expect(alias_after_delete != state.globals.end(), "Selected alias after DELETE FOR ... IN should be captured");
    expect(other_rec_after_delete != state.globals.end(), "Selected SQL cursor RECNO() after DELETE FOR ... IN should be captured");
    expect(cust_rec_after_delete != state.globals.end(), "Target SQL cursor RECNO() after DELETE FOR ... IN should be captured");
    expect(alias_after_recall != state.globals.end(), "Selected alias after RECALL FOR ... IN should be captured");
    expect(other_rec_after_recall != state.globals.end(), "Selected SQL cursor RECNO() after RECALL FOR ... IN should be captured");
    expect(cust_rec_after_recall != state.globals.end(), "Target SQL cursor RECNO() after RECALL FOR ... IN should be captured");
    expect(target_replaced_name != state.globals.end(), "Target SQL cursor REPLACE IN field update should be captured");
    expect(target_bravo_deleted != state.globals.end(), "Target SQL cursor DELETE/RECALL IN state should be captured");
    expect(alias_final != state.globals.end(), "Selected alias after targeted SQL mutation verification should be captured");
    expect(other_rec_final != state.globals.end(), "Selected SQL cursor RECNO() final position should be captured");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured for SQL mutation IN-target parity");

    if (exec_cust != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec_cust->second) == "1", "First SQLEXEC should succeed before targeted SQL mutation checks");
    }
    if (exec_other != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec_other->second) == "1", "Second SQLEXEC should succeed before targeted SQL mutation checks");
    }
    if (alias_before != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_before->second)) == "SQLOTHER", "selected SQL alias should start on sqlother before targeted mutations");
    }
    if (other_rec_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_before->second) == "3", "selected SQL cursor should start at bottom before targeted mutations");
    }
    if (cust_rec_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(cust_rec_before->second) == "3", "target SQL cursor should be positioned at bottom before REPLACE IN");
    }
    if (alias_after_replace != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_after_replace->second)) == "SQLOTHER", "REPLACE IN should preserve the selected SQL alias");
    }
    if (other_rec_after_replace != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_after_replace->second) == "3", "REPLACE IN should preserve the selected SQL cursor pointer");
    }
    if (cust_rec_after_replace != state.globals.end()) {
        expect(copperfin::runtime::format_value(cust_rec_after_replace->second) == "3", "REPLACE IN should keep the targeted SQL cursor pointer on the current record");
    }
    if (alias_after_delete != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_after_delete->second)) == "SQLOTHER", "DELETE FOR ... IN should preserve the selected SQL alias");
    }
    if (other_rec_after_delete != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_after_delete->second) == "3", "DELETE FOR ... IN should preserve the selected SQL cursor pointer");
    }
    if (cust_rec_after_delete != state.globals.end()) {
        expect(copperfin::runtime::format_value(cust_rec_after_delete->second) == "3", "DELETE FOR ... IN should restore the targeted SQL cursor pointer");
    }
    if (alias_after_recall != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_after_recall->second)) == "SQLOTHER", "RECALL FOR ... IN should preserve the selected SQL alias");
    }
    if (other_rec_after_recall != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_after_recall->second) == "3", "RECALL FOR ... IN should preserve the selected SQL cursor pointer");
    }
    if (cust_rec_after_recall != state.globals.end()) {
        expect(copperfin::runtime::format_value(cust_rec_after_recall->second) == "3", "RECALL FOR ... IN should restore the targeted SQL cursor pointer");
    }
    if (target_replaced_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(target_replaced_name->second) == "CHARLIEX", "REPLACE IN should update the targeted SQL row fields");
    }
    if (target_bravo_deleted != state.globals.end()) {
        expect(copperfin::runtime::format_value(target_bravo_deleted->second) == "false", "DELETE FOR ... IN followed by RECALL FOR ... IN should leave the targeted SQL row recalled");
    }
    if (alias_final != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_final->second)) == "SQLOTHER", "selected SQL alias should remain on sqlother at the end of targeted mutation checks");
    }
    if (other_rec_final != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_final->second) == "3", "selected SQL cursor pointer should remain unchanged at the end of targeted mutation checks");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1", "SQLDISCONNECT should succeed after targeted SQL mutation checks");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) { return event.category == "runtime.replace"; }) &&
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) { return event.category == "runtime.delete"; }) &&
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) { return event.category == "runtime.recall"; }),
        "targeted SQL mutation commands should emit runtime.replace, runtime.delete, and runtime.recall events");

    fs::remove_all(temp_root, ignored);
}

void test_append_from_json_mutates_selected_sql_result_cursor() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_json";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path json_path = temp_root / "new_rows.json";
    const fs::path main_path = temp_root / "sql_append_from_json.prg";

    write_text(json_path.string(),
        "[{\"ID\":\"801\",\"NAME\":\"FOXTROT\",\"AMOUNT\":\"9.00\"},"
        "{\"ID\":\"802\",\"NAME\":\"GOLF\",\"AMOUNT\":\"10.50\"}]");

    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "nRowsBefore = RECCOUNT()\n"
        "APPEND FROM '" + json_path.string() + "' TYPE JSON\n"
        "nRowsAfter = RECCOUNT()\n"
        "GO BOTTOM\n"
        "nBottomId = ID\n"
        "cBottomName = NAME\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "APPEND FROM TYPE JSON selected SQL result-cursor script should complete: " + state.message);

    const auto rows_before = state.globals.find("nrowsbefore");
    const auto rows_after = state.globals.find("nrowsafter");
    const auto bottom_id = state.globals.find("nbottomid");
    const auto bottom_name = state.globals.find("cbottomname");
    const auto disc = state.globals.find("ldisc");

    expect(rows_before != state.globals.end(), "SQL cursor row count before APPEND FROM JSON should be captured");
    expect(rows_after != state.globals.end(), "SQL cursor row count after APPEND FROM JSON should be captured");
    expect(bottom_id != state.globals.end(), "SQL cursor bottom ID after APPEND FROM JSON should be captured");
    expect(bottom_name != state.globals.end(), "SQL cursor bottom NAME after APPEND FROM JSON should be captured");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured after APPEND FROM JSON checks");

    if (rows_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_before->second) == "3",
            "selected SQL result cursor should start with seeded row count before APPEND FROM JSON");
    }
    if (rows_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_after->second) == "5",
            "APPEND FROM TYPE JSON should add 2 rows to the selected SQL/result cursor");
    }
    if (bottom_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_id->second) == "802",
            "APPEND FROM TYPE JSON should set last row ID in selected SQL/result cursor");
    }
    if (bottom_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_name->second) == "GOLF",
            "APPEND FROM TYPE JSON should set last row NAME in selected SQL/result cursor");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1",
            "SQLDISCONNECT should succeed after APPEND FROM TYPE JSON checks");
    }

    fs::remove_all(temp_root, ignored);
}

void test_append_from_csv_discards_first_line_in_selected_sql_result_cursor() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_csv_first_line";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    // #6511/#6591: the SQL/result-cursor path must apply the same rule as local
    // tables: the first CSV line is discarded whatever it contains (VFP9
    // 09.00.0000.7423 COM results for the same bytes).
    struct Case {
        std::string name;
        std::string bytes;
        std::size_t added_rows;
        std::string last_id;    // empty when no rows are added
        std::string last_name;
    };
    const std::string bom = "\xEF\xBB\xBF";
    const std::vector<Case> cases = {
        {"bom_header", bom + "ID,NAME,AMOUNT\r\n901,HOTEL,11.00\r\n", 1U, "901", "HOTEL"},
        {"bom_quoted_header", bom + "\"ID\",\"NAME\",\"AMOUNT\"\r\n901,HOTEL,11.00\r\n", 1U, "901", "HOTEL"},
        {"mismatched_header", "X,Y,Z\r\n901,HOTEL,11.00\r\n", 1U, "901", "HOTEL"},
        {"no_header_first_row_lost", "901,HOTEL,11.00\r\n902,INDIA,12.50\r\n", 1U, "902", "INDIA"},
        {"blank_first_line", "\r\n901,HOTEL,11.00\r\n", 1U, "901", "HOTEL"},
        {"header_only", "ID,NAME,AMOUNT\r\n", 0U, "", ""},
        {"bom_without_header", bom + "901,HOTEL,11.00\r\n", 0U, "", ""},
    };

    std::string script = "nConn = SQLCONNECT('dsn=Northwind')\n";
    for (std::size_t index = 0U; index < cases.size(); ++index) {
        const fs::path csv_path = temp_root / (cases[index].name + ".csv");
        write_text(csv_path.string(), cases[index].bytes);
        expect(read_text(csv_path.string()) == cases[index].bytes,
            "#6511/#6591: SQL-result fixture " + cases[index].name + " must retain its exact bytes");
        const std::string k = std::to_string(index);
        script += "nExec" + k + " = SQLEXEC(nConn, 'select * from customers', 'sqlcase" + k + "')\n";
        script += "SELECT sqlcase" + k + "\n";
        script += "nBefore" + k + " = RECCOUNT()\n";
        script += "APPEND FROM '" + csv_path.string() + "' TYPE CSV\n";
        script += "nTally" + k + " = _TALLY\n";
        script += "nAfter" + k + " = RECCOUNT()\n";
        script += "GO BOTTOM\n";
        script += "nLastId" + k + " = ID\n";
        script += "cLastName" + k + " = NAME\n";
    }
    script += "lDisc = SQLDISCONNECT(nConn)\nRETURN\n";
    const fs::path main_path = temp_root / "sql_append_from_csv_first_line.prg";
    write_text(main_path, script);

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "#6511/#6591: SQL-result CSV first-line script should complete: " + state.message);

    std::size_t append_events = 0U;
    for (const auto &event : state.events) {
        if (event.category == "runtime.append_from") {
            ++append_events;
        }
    }
    expect(append_events == cases.size(),
        "#6511/#6591: every SQL-result APPEND FROM TYPE CSV should emit a success event");

    for (std::size_t index = 0U; index < cases.size(); ++index) {
        const std::string k = std::to_string(index);
        const auto before = state.globals.find("nbefore" + k);
        const auto after = state.globals.find("nafter" + k);
        expect(before != state.globals.end() && after != state.globals.end(),
            "#6511/#6591: " + cases[index].name + " row counts should be captured");
        if (before == state.globals.end() || after == state.globals.end()) {
            continue;
        }
        const std::size_t before_rows = static_cast<std::size_t>(std::stoul(copperfin::runtime::format_value(before->second)));
        const std::size_t after_rows = static_cast<std::size_t>(std::stoul(copperfin::runtime::format_value(after->second)));
        expect(after_rows - before_rows == cases[index].added_rows,
            "#6511/#6591: " + cases[index].name + " should add exactly the rows VFP9 adds to the SQL/result cursor");
        const auto tally = state.globals.find("ntally" + k);
        expect(tally != state.globals.end() &&
                   copperfin::runtime::format_value(tally->second) == std::to_string(cases[index].added_rows),
            "#6511/#6591: " + cases[index].name + " should set _TALLY to the appended row count, got " +
                (tally == state.globals.end() ? std::string("<missing>") : copperfin::runtime::format_value(tally->second)));
        if (cases[index].added_rows > 0U) {
            const auto last_id = state.globals.find("nlastid" + k);
            const auto last_name = state.globals.find("clastname" + k);
            expect(last_id != state.globals.end() && last_name != state.globals.end(),
                "#6511/#6591: " + cases[index].name + " last row values should be captured");
            if (last_id != state.globals.end() && last_name != state.globals.end()) {
                expect(copperfin::runtime::format_value(last_id->second) == cases[index].last_id,
                    "#6511/#6591: " + cases[index].name + " last ID should match VFP9 positional import");
                expect(copperfin::runtime::format_value(last_name->second) == cases[index].last_name,
                    "#6511/#6591: " + cases[index].name + " last NAME should match VFP9 positional import");
            }
        }
    }

    fs::remove_all(temp_root, ignored);
}

void test_append_from_csv_mutates_selected_sql_result_cursor() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_csv";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path csv_path = temp_root / "new_rows.csv";
    const fs::path main_path = temp_root / "sql_append_from_csv.prg";

    const std::string source_bytes =
        "NAME,AMOUNT,ID\r\n"
        "\r\n"
        "901,HOTEL,11.00\r\n"
        "902,INDIA,12.50\r\n"
        "903,\"ab\"\"cd\",13.75\r\n"
        "904,ab\"\"cd,14.25\r\n";
    write_text(csv_path.string(), source_bytes);
    expect(read_text(csv_path.string()) == source_bytes,
        "#6519/#6522: SQL-result CSV source must retain exact enclosed and unquoted quote bytes");

    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "nRowsBefore = RECCOUNT()\n"
        "APPEND FROM '" + csv_path.string() + "' TYPE CSV\n"
        "nRowsAfter = RECCOUNT()\n"
        "GO 4\n"
        "cBlankName = NAME\n"
        "GO BOTTOM\n"
        "nBottomId = ID\n"
        "cBottomName = NAME\n"
        "SKIP -1\n"
        "nPreviousId = ID\n"
        "cPreviousName = NAME\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "APPEND FROM TYPE CSV selected SQL result-cursor script should complete: " + state.message);

    const auto rows_before = state.globals.find("nrowsbefore");
    const auto rows_after = state.globals.find("nrowsafter");
    const auto blank_name = state.globals.find("cblankname");
    const auto bottom_id = state.globals.find("nbottomid");
    const auto bottom_name = state.globals.find("cbottomname");
    const auto previous_id = state.globals.find("npreviousid");
    const auto previous_name = state.globals.find("cpreviousname");
    const auto disc = state.globals.find("ldisc");

    expect(rows_before != state.globals.end(), "SQL cursor row count before APPEND FROM CSV should be captured");
    expect(rows_after != state.globals.end(), "SQL cursor row count after APPEND FROM CSV should be captured");
    expect(blank_name != state.globals.end(), "blank physical CSV row should be captured in the selected SQL result cursor");
    expect(bottom_id != state.globals.end(), "SQL cursor bottom ID after APPEND FROM CSV should be captured");
    expect(bottom_name != state.globals.end(), "SQL cursor bottom NAME after APPEND FROM CSV should be captured");
    expect(previous_id != state.globals.end(), "SQL cursor preceding ID after APPEND FROM CSV should be captured");
    expect(previous_name != state.globals.end(), "SQL cursor preceding NAME after APPEND FROM CSV should be captured");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured after APPEND FROM CSV checks");

    if (rows_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_before->second) == "3",
            "selected SQL result cursor should start with seeded row count before APPEND FROM CSV");
    }
    if (rows_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_after->second) == "8",
            "#6598: APPEND FROM TYPE CSV should add the blank physical row and four populated rows");
    }
    if (blank_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(blank_name->second).empty(),
            "#6598: the blank physical CSV row should remain blank in the selected SQL/result cursor");
    }
    if (bottom_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_id->second) == "904",
            "APPEND FROM TYPE CSV should set last row ID in selected SQL/result cursor");
    }
    if (bottom_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_name->second) == "ab\"\"cd",
            "#6519: APPEND FROM TYPE CSV should preserve adjacent quote bytes in an unquoted selected SQL/result field");
    }
    if (previous_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(previous_id->second) == "903",
            "#6522: the enclosed doubled-quote SQL-result row should remain adjacent to the new unquoted row");
    }
    if (previous_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(previous_name->second) == "ab\"\"cd",
            "#6522: APPEND FROM TYPE CSV should still preserve enclosed doubled-quote bytes in the SQL/result cursor");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1",
            "SQLDISCONNECT should succeed after APPEND FROM TYPE CSV checks");
    }

    fs::remove_all(temp_root, ignored);
}

void test_append_from_delimited_fields_clause_preserves_typed_order_for_selected_sql_result_cursor() {
    namespace fs = std::filesystem;
    const fs::path temp_root =
        fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_delimited_fields_order";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path delimited_path = temp_root / "new_rows.txt";
    const fs::path main_path = temp_root / "sql_append_from_delimited_fields_order.prg";

    write_text(delimited_path.string(),
        "\"HOTEL\",11.00,901\n"
        "\"INDIA\",12.50,902\n"
        "\"ab\"\"cd\",13.75,903\r\n");
    expect(read_text(delimited_path.string()) ==
               "\"HOTEL\",11.00,901\n\"INDIA\",12.50,902\n\"ab\"\"cd\",13.75,903\r\n",
           "#6665: remote DELIMITED source must retain the exact doubled-quote bytes");

    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "nRowsBefore = RECCOUNT()\n"
        "APPEND FROM '" + delimited_path.string() +
            "' DELIMITED WITH CHARACTER ',' FIELDS NAME, AMOUNT, ID\n"
        "nRowsAfter = RECCOUNT()\n"
        "GO BOTTOM\n"
        "nBottomId = ID\n"
        "cBottomName = NAME\n"
        "nBottomAmount = AMOUNT\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session =
        copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed,
           "#3692: APPEND FROM DELIMITED with reordered explicit fields should mutate the selected SQL/result cursor: " +
               state.message);

    const auto rows_before = state.globals.find("nrowsbefore");
    const auto rows_after = state.globals.find("nrowsafter");
    const auto bottom_id = state.globals.find("nbottomid");
    const auto bottom_name = state.globals.find("cbottomname");
    const auto bottom_amount = state.globals.find("nbottomamount");
    const auto disc = state.globals.find("ldisc");

    expect(rows_before != state.globals.end(),
           "#3692: selected SQL/result cursor reordered-fields row count before APPEND FROM should be captured");
    expect(rows_after != state.globals.end(),
           "#3692: selected SQL/result cursor reordered-fields row count after APPEND FROM should be captured");
    expect(bottom_id != state.globals.end(),
           "#3692: selected SQL/result cursor reordered-fields bottom ID should be captured");
    expect(bottom_name != state.globals.end(),
           "#3692: selected SQL/result cursor reordered-fields bottom NAME should be captured");
    expect(bottom_amount != state.globals.end(),
           "#3692: selected SQL/result cursor reordered-fields bottom AMOUNT should be captured");
    expect(disc != state.globals.end(),
           "#3692: SQLDISCONNECT result should be captured after reordered-fields APPEND FROM checks");

    if (rows_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_before->second) == "3",
               "#3692: selected SQL/result cursor should start with seeded row count before reordered-fields APPEND FROM");
    }
    if (rows_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_after->second) == "6",
               "#6665: reordered-fields APPEND FROM should add all three rows to the selected SQL/result cursor");
    }
    if (bottom_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_id->second) == "903",
               "#6665: reordered-fields APPEND FROM should map the third source column into ID");
    }
    if (bottom_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_name->second) == "ab",
               "#6665: remote DELIMITED doubled quotes must truncate the first source column to ab");
    }
    if (bottom_amount != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_amount->second) == "13.75",
               "#3692: reordered-fields APPEND FROM should map the second source column into AMOUNT");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1",
               "#3692: SQLDISCONNECT should succeed after reordered-fields APPEND FROM checks");
    }

    fs::remove_all(temp_root, ignored);
}

void test_append_from_selected_sql_result_cursor_runtime_errors_localize() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_localization";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    ScopedEnvironmentValue scoped_locale("COPPERFIN_LOCALE");
    set_env_value("COPPERFIN_LOCALE", "qps-ploc", true);

    const fs::path main_path = temp_root / "sql_append_from_localization.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "APPEND FROM '" + (temp_root / "unsupported.xls").string() + "' TYPE XLS\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session =
        copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path, temp_root));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(!state.completed, "#2709: qps-ploc APPEND FROM TYPE XLS against a selected SQL result cursor should fail");
    expect(
        state.message ==
            copperfin::localization::pseudo_localize("APPEND FROM: selected SQL/result cursor does not support this source type"),
        "#2709: qps-ploc APPEND FROM SQL/result source-type error should route through the pseudo-localization transform");

    write_people_dbf(temp_root / "source.dbf", {{"Alpha", 1}});

    const fs::path fields_main_path = temp_root / "sql_append_from_fields_localization.prg";
    write_text(
        fields_main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "APPEND FROM '" + (temp_root / "source.dbf").string() + "' FIELDS MissingField\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession fields_session =
        copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(fields_main_path, temp_root));

    const auto fields_state = fields_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(!fields_state.completed, "#2709: qps-ploc APPEND FROM selected SQL result cursor with no matching fields should fail");
    expect(
        fields_state.message ==
            copperfin::localization::pseudo_localize("APPEND FROM: no fields match the FIELDS clause"),
        "#2709: qps-ploc APPEND FROM empty-fields error should route through the pseudo-localization transform");

    const fs::path type_open_main_path = temp_root / "sql_append_from_type_open_localization.prg";
    write_text(
        type_open_main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "APPEND FROM '" + (temp_root / "missing.json").string() + "' TYPE JSON\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession type_open_session =
        copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(type_open_main_path, temp_root));

    const auto type_open_state = type_open_session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(!type_open_state.completed, "#2710: qps-ploc APPEND FROM TYPE JSON missing-source selected SQL result cursor script should fail");
    expect(
        type_open_state.message.find("[!! ") == 0U &&
            type_open_state.message.find("JSON") != std::string::npos &&
            type_open_state.message.find("unable to open source file") == std::string::npos,
        "#2710: qps-ploc APPEND FROM TYPE open-source error should pseudo-localize prose while preserving the type");

    fs::remove_all(temp_root, ignored);
}

void test_sql_plain_temporary_order_in_target_honors_collate_and_preserves_selection() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_plain_temp_order_collate_in_target";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path main_path = temp_root / "sql_plain_temp_order_collate_in_target.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExecCust = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "nExecOther = SQLEXEC(nConn, 'select * from customers', 'sqlother')\n"
        "SELECT sqlother\n"
        "GO BOTTOM\n"
        "nOtherRecBefore = RECNO()\n"
        "SET ORDER TO EXPRESSION NAME IN sqlcust\n"
        "lMachineMiss = SEEK('bravo', 'sqlcust', 'NAME')\n"
        "nCustRecAfterMachine = RECNO('sqlcust')\n"
        "SET COLLATE TO GENERAL\n"
        "GO TOP IN sqlcust\n"
        "lGeneralHit = SEEK('bravo', 'sqlcust', 'NAME')\n"
        "SELECT sqlcust\n"
        "cCustNameAfterGeneral = NAME\n"
        "SELECT sqlother\n"
        "cAliasAfterSeek = ALIAS()\n"
        "nOtherRecAfter = RECNO()\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session =
        copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SQL plain temporary-order IN-target collate script should complete");
    expect(state.sql_connections.empty(), "SQL plain temporary-order IN-target collate script should disconnect its SQL handle");

    const auto exec_cust = state.globals.find("nexeccust");
    const auto exec_other = state.globals.find("nexecother");
    const auto other_rec_before = state.globals.find("notherrecbefore");
    const auto machine_miss = state.globals.find("lmachinemiss");
    const auto cust_rec_after_machine = state.globals.find("ncustrecaftermachine");
    const auto general_hit = state.globals.find("lgeneralhit");
    const auto cust_name_after_general = state.globals.find("ccustnameaftergeneral");
    const auto alias_after_seek = state.globals.find("caliasafterseek");
    const auto other_rec_after = state.globals.find("notherrecafter");
    const auto disc = state.globals.find("ldisc");

    expect(exec_cust != state.globals.end(), "First SQLEXEC result should be captured for targeted SQL collate seek parity");
    expect(exec_other != state.globals.end(), "Second SQLEXEC result should be captured for targeted SQL collate seek parity");
    expect(other_rec_before != state.globals.end(), "selected SQL cursor RECNO() before targeted collate seek should be captured");
    expect(machine_miss != state.globals.end(), "MACHINE-collate targeted SQL SEEK() miss should be captured");
    expect(cust_rec_after_machine != state.globals.end(), "target SQL cursor RECNO() after MACHINE-collate seek should be captured");
    expect(general_hit != state.globals.end(), "GENERAL-collate targeted SQL SEEK() hit should be captured");
    expect(cust_name_after_general != state.globals.end(), "target SQL cursor NAME after GENERAL-collate seek should be captured");
    expect(alias_after_seek != state.globals.end(), "ALIAS() after targeted SQL collate seek should be captured");
    expect(other_rec_after != state.globals.end(), "selected SQL cursor RECNO() after targeted collate seek should be captured");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured for targeted SQL collate seek parity");

    if (exec_cust != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec_cust->second) == "1", "First SQLEXEC should succeed before targeted SQL collate seek checks");
    }
    if (exec_other != state.globals.end()) {
        expect(copperfin::runtime::format_value(exec_other->second) == "1", "Second SQLEXEC should succeed before targeted SQL collate seek checks");
    }
    if (other_rec_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_before->second) == "3", "selected non-target SQL cursor should begin at bottom");
    }
    if (machine_miss != state.globals.end()) {
        expect(copperfin::runtime::format_value(machine_miss->second) == "false", "MACHINE collation should keep plain NAME seek case-sensitive in targeted SQL cursor");
    }
    if (cust_rec_after_machine != state.globals.end()) {
        expect(copperfin::runtime::format_value(cust_rec_after_machine->second) == "4", "MACHINE-collate miss should position the targeted SQL cursor at EOF");
    }
    if (general_hit != state.globals.end()) {
        expect(copperfin::runtime::format_value(general_hit->second) == "true", "GENERAL collation should case-fold plain NAME seek in targeted SQL cursor");
    }
    if (cust_name_after_general != state.globals.end()) {
        expect(copperfin::runtime::format_value(cust_name_after_general->second) == "BRAVO", "GENERAL-collate targeted SQL seek should expose the case-folded match row");
    }
    if (alias_after_seek != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_after_seek->second)) == "SQLOTHER", "targeted SQL SEEK() should preserve the selected non-target alias");
    }
    if (other_rec_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_after->second) == "3", "targeted SQL SEEK() should preserve the selected non-target SQL cursor pointer");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1", "SQLDISCONNECT should succeed after targeted SQL collate seek checks");
    }

    fs::remove_all(temp_root, ignored);
}

void test_append_from_json_for_filters_selected_sql_result_cursor() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_json_for";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path json_path = temp_root / "for_rows.json";
    const fs::path main_path = temp_root / "sql_append_from_json_for.prg";
    write_text(json_path.string(),
        "[{\"ID\":\"811\",\"NAME\":\"JULIET\",\"AMOUNT\":\"13.25\"},"
        "{\"ID\":\"812\",\"NAME\":\"KILO\",\"AMOUNT\":\"9.50\"}]");

    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "nRowsBefore = RECCOUNT()\n"
        "APPEND FROM '" + json_path.string() + "' TYPE JSON FOR VAL(AMOUNT) >= 10\n"
        "nRowsAfter = RECCOUNT()\n"
        "GO BOTTOM\n"
        "nBottomId = ID\n"
        "cBottomName = NAME\n"
        "lDisc = SQLDISCONNECT(nConn)\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "APPEND FROM TYPE JSON FOR selected SQL result-cursor script should complete: " + state.message);

    const auto rows_before = state.globals.find("nrowsbefore");
    const auto rows_after = state.globals.find("nrowsafter");
    const auto bottom_id = state.globals.find("nbottomid");
    const auto bottom_name = state.globals.find("cbottomname");
    const auto disc = state.globals.find("ldisc");

    expect(rows_before != state.globals.end(), "selected SQL cursor row count before APPEND FROM TYPE JSON FOR should be captured");
    expect(rows_after != state.globals.end(), "selected SQL cursor row count after APPEND FROM TYPE JSON FOR should be captured");
    expect(bottom_id != state.globals.end(), "selected SQL cursor bottom ID after APPEND FROM TYPE JSON FOR should be captured");
    expect(bottom_name != state.globals.end(), "selected SQL cursor bottom NAME after APPEND FROM TYPE JSON FOR should be captured");
    expect(disc != state.globals.end(), "SQLDISCONNECT result should be captured after APPEND FROM TYPE JSON FOR checks");

    if (rows_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_before->second) == "3",
               "selected SQL cursor should start with seeded row count before APPEND FROM TYPE JSON FOR");
    }
    if (rows_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(rows_after->second) == "4",
               "APPEND FROM TYPE JSON FOR should append only matching rows");
    }
    if (bottom_id != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_id->second) == "811",
               "APPEND FROM TYPE JSON FOR should append only the matching ID");
    }
    if (bottom_name != state.globals.end()) {
        expect(copperfin::runtime::format_value(bottom_name->second) == "JULIET",
               "APPEND FROM TYPE JSON FOR should append only the matching row payload");
    }
    if (disc != state.globals.end()) {
        expect(copperfin::runtime::format_value(disc->second) == "1",
               "SQLDISCONNECT should succeed after APPEND FROM TYPE JSON FOR checks");
    }

    fs::remove_all(temp_root, ignored);
}


// #6322: every remote/SQL-result APPEND FROM ... FOR path pushes a provisional
// row into the target cursor and then evaluates the FOR predicate, which can
// run arbitrary VFP code. A predicate that closes (or closes and reopens) the
// target used to leave the command reading/rolling back through a freed
// CursorState. It must now fail catchably, evaluate the predicate exactly
// once, and leave no provisional row in any replacement cursor.
namespace {

enum class RemoteAppendSource { json, csv, dbf };

enum class PredicateAction { close, close_and_reopen, switch_data_session };

void run_remote_append_from_predicate_closes_target(
    RemoteAppendSource source,
    bool predicate_result,
    PredicateAction action,
    const std::string &label,
    const std::string &for_clause = "CloseTarget()") {
    const bool reopen_target = action == PredicateAction::close_and_reopen;
    const bool switch_session = action == PredicateAction::switch_data_session;
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / ("copperfin_prg_engine_sql_append_from_6322_" + label);
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    fs::path source_path;
    std::string type_clause;
    switch (source) {
    case RemoteAppendSource::json:
        source_path = temp_root / "rows.json";
        write_text(source_path.string(),
            "[{\"ID\":\"801\",\"NAME\":\"JULIET\",\"AMOUNT\":\"1\"},"
            "{\"ID\":\"802\",\"NAME\":\"KILO\",\"AMOUNT\":\"2\"}]");
        type_clause = " TYPE JSON";
        break;
    case RemoteAppendSource::csv:
        source_path = temp_root / "rows.csv";
        write_text(source_path.string(),
            "ID,NAME,AMOUNT\n"
            "801,JULIET,1.00\n"
            "802,KILO,2.00\n");
        type_clause = " TYPE CSV";
        break;
    case RemoteAppendSource::dbf: {
        source_path = temp_root / "rows.dbf";
        const auto source_write = copperfin::vfp::create_dbf_table_file(
            source_path.string(),
            {
                copperfin::vfp::DbfFieldDescriptor{.name = "ID", .type = 'N', .length = 6U, .decimal_count = 0U},
                copperfin::vfp::DbfFieldDescriptor{.name = "NAME", .type = 'C', .length = 20U, .decimal_count = 0U},
                copperfin::vfp::DbfFieldDescriptor{.name = "AMOUNT", .type = 'N', .length = 10U, .decimal_count = 2U},
            },
            {
                {"801", "JULIET", "1"},
                {"802", "KILO", "2"},
            });
        expect(source_write.ok, "#6322 " + label + ": source DBF fixture should be created");
        break;
    }
    }

    const fs::path main_path = temp_root / "remote_append_closes_target.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "nCalls = 0\n"
        "cPred = 'CloseTargetDeferred()'\n"
        "lErrorCaught = .F.\n"
        "cErrMsg = ''\n"
        "TRY\n"
        "    APPEND FROM '" + source_path.string() + "'" + type_clause + " FOR " + for_clause + "\n"
        "CATCH TO oErr\n"
        "    lErrorCaught = .T.\n"
        "    cErrMsg = oErr.Message\n"
        "ENDTRY\n"
        "SET DATASESSION TO 1\n"
        "lTargetOpen = USED('sqlcust')\n"
        "nTargetRows = IIF(USED('sqlcust'), RECCOUNT('sqlcust'), -1)\n"
        "lAfterAppend = .T.\n"
        "RETURN\n"
        "\n"
        "FUNCTION CloseTarget\n"
        "    nCalls = nCalls + 1\n" +
        std::string(switch_session ? "    SET DATASESSION TO 2\n" : "    USE IN sqlcust\n") +
        std::string(reopen_target ? "    nReopen = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n" : "") +
        "    RETURN " + (predicate_result ? ".T." : ".F.") + "\n"
        "ENDFUNC\n"
        "\n"
        "FUNCTION CloseTargetDeferred\n"
        "    CloseTarget()\n"
        "    RETURN 'ID > 0'\n"
        "ENDFUNC\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "#6322 " + label + ": script should complete past the caught error: " + state.message);

    const auto global_text = [&](const std::string &name) -> std::string {
        const auto found = state.globals.find(name);
        return found == state.globals.end() ? std::string("<missing>") : copperfin::runtime::format_value(found->second);
    };
    expect(global_text("lafterappend") == "true",
        "#6322 " + label + ": execution should continue after APPEND FROM");
    expect(global_text("lerrorcaught") == "true",
        "#6322 " + label + ": closing the target from the FOR predicate should raise a catchable error");
    const auto active_catalog = copperfin::localization::load_catalogs(
        copperfin::localization::resolve_catalog_root(),
        copperfin::localization::select_locale());
    const std::string expected_message = active_catalog.translate(
        "Runtime.Prg.Dispatch.Error.CommandTargetWorkAreaNotFound", {{"command", "APPEND FROM"}});
    expect(global_text("cerrmsg").find(expected_message) != std::string::npos,
        "#6322 " + label + ": error should report the lost target, got: " + global_text("cerrmsg"));
    expect(global_text("ncalls") == "1",
        "#6322 " + label + ": the predicate should be evaluated exactly once before the command stops, got: " +
            global_text("ncalls"));
    if (reopen_target || switch_session) {
        expect(global_text("ltargetopen") == "true",
            "#6322 " + label + ": the replacement or still-open target cursor should survive");
        expect(global_text("ntargetrows") == "3",
            "#6322 " + label + ": no candidate row should reach the surviving cursor, got: " +
                global_text("ntargetrows"));
    } else {
        expect(global_text("ltargetopen") == "false",
            "#6322 " + label + ": the closed target should stay closed");
    }

    fs::remove_all(temp_root, ignored);
}

}  // namespace

// #6322: a FOR predicate that raises an error on a surviving remote target
// must not leave its provisional row behind in that target.
void test_remote_append_from_for_predicate_error_leaves_no_provisional_row() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_6322_error";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path json_path = temp_root / "rows.json";
    write_text(json_path.string(),
        "[{\"ID\":\"801\",\"NAME\":\"JULIET\",\"AMOUNT\":\"1\"},"
        "{\"ID\":\"802\",\"NAME\":\"KILO\",\"AMOUNT\":\"2\"}]");
    const fs::path main_path = temp_root / "remote_append_predicate_error.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "lErrorCaught = .F.\n"
        "TRY\n"
        "    APPEND FROM '" + json_path.string() + "' TYPE JSON FOR RaiseFromPredicate()\n"
        "CATCH TO oErr\n"
        "    lErrorCaught = .T.\n"
        "ENDTRY\n"
        "nTargetRows = RECCOUNT('sqlcust')\n"
        "RETURN\n"
        "\n"
        "FUNCTION RaiseFromPredicate\n"
        "    ERROR 'predicate failed'\n"
        "    RETURN .T.\n"
        "ENDFUNC\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "#6322 predicate error: script should complete: " + state.message);
    const auto rows = state.globals.find("ntargetrows");
    const auto caught = state.globals.find("lerrorcaught");
    expect(caught != state.globals.end() && copperfin::runtime::format_value(caught->second) == "true",
        "#6322 predicate error: the predicate's error should reach the CATCH block");
    expect(rows != state.globals.end() && copperfin::runtime::format_value(rows->second) == "3",
        "#6322 predicate error: the surviving target must not keep a provisional row, got: " +
            (rows == state.globals.end() ? std::string("<missing>") : copperfin::runtime::format_value(rows->second)));

    fs::remove_all(temp_root, ignored);
}

// #6322 review: a predicate that deletes an earlier row and PACKs the
// surviving target before rejecting the candidate must neither leave the
// candidate behind nor remove a different row.
void test_remote_append_from_for_predicate_packing_target_keeps_rows_consistent() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_6322_pack";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path json_path = temp_root / "rows.json";
    write_text(json_path.string(),
        "[{\"ID\":\"801\",\"NAME\":\"JULIET\",\"AMOUNT\":\"1\"},"
        "{\"ID\":\"802\",\"NAME\":\"KILO\",\"AMOUNT\":\"2\"}]");
    const fs::path main_path = temp_root / "remote_append_predicate_pack.prg";
    write_text(
        main_path,
        "nConn = SQLCONNECT('dsn=Northwind')\n"
        "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
        "SELECT sqlcust\n"
        "nCalls = 0\n"
        "APPEND FROM '" + json_path.string() + "' TYPE JSON FOR PackThenAccept(ID)\n"
        "nTargetRows = RECCOUNT('sqlcust')\n"
        "GO BOTTOM IN sqlcust\n"
        "nBottomId = sqlcust.ID\n"
        "RETURN\n"
        "\n"
        "FUNCTION PackThenAccept\n"
        "    LPARAMETERS nCandidateId\n"
        "    nCalls = nCalls + 1\n"
        "    IF nCalls = 1\n"
        "        GO 1 IN sqlcust\n"
        "        DELETE IN sqlcust\n"
        "        PACK IN sqlcust\n"
        "    ENDIF\n"
        "    RETURN VAL(TRANSFORM(nCandidateId)) = 802\n"
        "ENDFUNC\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "#6322 pack: script should complete: " + state.message);
    const auto global_text = [&](const std::string &name) -> std::string {
        const auto found = state.globals.find(name);
        return found == state.globals.end() ? std::string("<missing>") : copperfin::runtime::format_value(found->second);
    };
    // #6551: VFP9 evaluates FOR once up front (validation) plus once per
    // source row, so two source rows mean three calls.
    expect(global_text("ncalls") == "3",
        "#6322/#6551 pack: predicate should run once up front and once per source row, got: " + global_text("ncalls"));
    expect(global_text("ntargetrows") == "3",
        "#6322 pack: 3 seeded - 1 packed + 1 accepted candidate should leave 3 rows, got: " + global_text("ntargetrows"));
    expect(global_text("nbottomid") == "802",
        "#6322 pack: only the accepted candidate should be appended, got bottom ID: " + global_text("nbottomid"));

    fs::remove_all(temp_root, ignored);
}

void test_remote_append_from_for_predicate_closing_target_fails_catchably() {
    using enum PredicateAction;
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::json, true, close, "json_true");
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::json, false, close, "json_false");
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::csv, true, close, "csv_true");
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::csv, false, close_and_reopen, "csv_false_reopen");
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::dbf, false, close, "dbf_false");
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::dbf, true, close_and_reopen, "dbf_true_reopen");
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::json, true, close_and_reopen, "json_true_reopen");
    // #6322 review: a predicate that leaves the target open but switches
    // DATASESSION must also stop the command.
    run_remote_append_from_predicate_closes_target(RemoteAppendSource::json, true, switch_data_session, "json_session");
    // #6322 review: a leading-& FOR expression is evaluated twice; the first
    // pass closing the target must not hand the second pass a freed cursor.
    run_remote_append_from_predicate_closes_target(
        RemoteAppendSource::json, true, close, "json_macro", "&cPred");
}


// #6551: remote/SQL-result targets follow the same VFP9 FOR semantics as
// local ones: one up-front validation call on the target's current record,
// then DBF sources with the source selected and text sources on the row
// provisionally appended to the target.
void test_remote_append_from_for_follows_vfp9_semantics() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_sql_append_from_6551";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path dbf_path = temp_root / "rows.dbf";
    const auto source_write = copperfin::vfp::create_dbf_table_file(
        dbf_path.string(),
        {
            copperfin::vfp::DbfFieldDescriptor{.name = "ID", .type = 'N', .length = 6U, .decimal_count = 0U},
            copperfin::vfp::DbfFieldDescriptor{.name = "NAME", .type = 'C', .length = 20U, .decimal_count = 0U},
            copperfin::vfp::DbfFieldDescriptor{.name = "AMOUNT", .type = 'N', .length = 10U, .decimal_count = 2U},
        },
        {
            {"801", "JULIET", "1"},
            {"802", "KILO", "2"},
        });
    expect(source_write.ok, "#6551 remote: source DBF fixture should be created");
    const fs::path csv_path = temp_root / "rows.csv";
    write_text(csv_path.string(), "ID,NAME,AMOUNT\n801,JULIET,1.00\n802,KILO,2.00\n");

    const auto global_text = [](const auto &state, const std::string &name) -> std::string {
        const auto found = state.globals.find(name);
        return found == state.globals.end() ? std::string("<missing>") : copperfin::runtime::format_value(found->second);
    };
    const auto lower = [](std::string text) {
        std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return text;
    };
    const auto run_case = [&](const std::string &label, const std::string &append_statement) {
        const fs::path main_path = temp_root / (label + ".prg");
        write_text(
            main_path,
            "cLog = ''\n"
            "nCalls = 0\n"
            "nErr = 0\n"
            "nConn = SQLCONNECT('dsn=Northwind')\n"
            "nExec = SQLEXEC(nConn, 'select * from customers', 'sqlcust')\n"
            "SELECT sqlcust\n"
            "GO TOP\n"
            "TRY\n"
            "    " + append_statement + "\n"
            "CATCH TO oErr\n"
            "    nErr = oErr.ErrorNo\n"
            "ENDTRY\n"
            "cAliasAfter = ALIAS()\n"
            "nRows = RECCOUNT('sqlcust')\n"
            "GO BOTTOM IN sqlcust\n"
            "nBottom = sqlcust.ID\n"
            "RETURN\n"
            "FUNCTION LogRow\n"
            "    nCalls = nCalls + 1\n"
            "    cLog = cLog + ALIAS() + ':' + TRANSFORM(RECNO()) + '/' + TRANSFORM(RECCOUNT()) + ':' + TRANSFORM(ID) + ';'\n"
            "    RETURN .T.\n"
            "ENDFUNC\n"
            "FUNCTION NotLogical\n"
            "    nCalls = nCalls + 1\n"
            "    RETURN 1\n"
            "ENDFUNC\n"
            "FUNCTION ReplaceThenReject\n"
            "    nCalls = nCalls + 1\n"
            "    IF nCalls > 1\n"
            "        REPLACE NAME WITH 'CHANGED' IN sqlcust\n"
            "    ENDIF\n"
            "    RETURN nCalls = 1\n"
            "ENDFUNC\n");
        copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
            make_runtime_session_options(main_path.string(), temp_root.string()));
        return session.run(copperfin::runtime::DebugResumeAction::continue_run);
    };

    {
        const auto state = run_case("dbf", "APPEND FROM '" + dbf_path.string() + "' FOR LogRow() AND ID = 802");
        expect(state.completed, "#6551 remote DBF: script should complete: " + state.message);
        const std::string log = lower(global_text(state, "clog"));
        expect(log.rfind("sqlcust:1/3:", 0) == 0 &&
                   log.find(";rows:1/2:801;rows:2/2:802;") != std::string::npos,
            "#6551 remote DBF: FOR should validate on the target, then run per source row with the source selected, got: " +
                global_text(state, "clog"));
        expect(global_text(state, "nrows") == "4" && global_text(state, "nbottom") == "802",
            "#6551 remote DBF: only the matching source row should be appended, got rows " + global_text(state, "nrows") +
                " bottom " + global_text(state, "nbottom"));
        expect(lower(global_text(state, "caliasafter")) == "sqlcust",
            "#6551 remote DBF: the target stays selected, got " + global_text(state, "caliasafter"));
    }
    {
        const auto state = run_case("csv", "APPEND FROM '" + csv_path.string() + "' TYPE CSV FOR LogRow() AND ID = 802");
        expect(state.completed, "#6551 remote CSV: script should complete: " + state.message);
        const std::string log = lower(global_text(state, "clog"));
        expect(log.rfind("sqlcust:1/3:", 0) == 0 &&
                   log.find(";sqlcust:4/4:801;sqlcust:4/4:802;") != std::string::npos,
            "#6551 remote CSV: FOR should run on each row provisionally appended to the target, got: " +
                global_text(state, "clog"));
        expect(global_text(state, "nrows") == "4" && global_text(state, "nbottom") == "802",
            "#6551 remote CSV: the rejected provisional row should be removed, got rows " + global_text(state, "nrows") +
                " bottom " + global_text(state, "nbottom"));
    }
    {
        const auto state = run_case("notlogical", "APPEND FROM '" + csv_path.string() + "' TYPE CSV FOR NotLogical()");
        expect(state.completed, "#6551 remote non-logical FOR: script should complete: " + state.message);
        expect(global_text(state, "nerr") == "1127" && global_text(state, "ncalls") == "1" && global_text(state, "nrows") == "3",
            "#6551 remote non-logical FOR: error 1127 after one validation call, with nothing appended, got error " +
                global_text(state, "nerr") + " / calls " + global_text(state, "ncalls") + " / rows " + global_text(state, "nrows"));
    }

    // #6553 review: a FOR callback that REPLACEs the provisional row and then
    // rejects it must still have that row removed.
    {
        const auto state = run_case("replace", "APPEND FROM '" + csv_path.string() + "' TYPE CSV FOR ReplaceThenReject()");
        expect(state.completed, "#6553 remote replace: script should complete: " + state.message);
        expect(global_text(state, "nrows") == "3" && global_text(state, "nerr") == "0",
            "#6553 remote replace: a REPLACEd-then-rejected provisional row should be removed, got rows " +
                global_text(state, "nrows") + " / error " + global_text(state, "nerr"));
    }

    fs::remove_all(temp_root, ignored);
}

}  // namespace copperfin::sql_cursor_mutation_tests
