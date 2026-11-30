#include "test_prg_engine_seek_index_support.h"

namespace copperfin::seek_index_tests
{
void test_seek_supports_str_default_width_tag_expressions() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_seek_str_default";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_people_dbf(table_path, {{"ALPHA", 10}, {"BRAVO", 20}, {"CHARLIE", 30}});
    write_synthetic_cdx(cdx_path, "AGESTRD", "UPPER(STR(AGE))");

    const fs::path main_path = temp_root / "seek_str_default.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO TAG AGESTRD\n"
        "lSeekCmd = SEEK('        30')\n"
        "nSeekCmdRec = RECNO()\n"
        "GO TOP\n"
        "lSeekFn = SEEK('        10', 'People', 'AGESTRD')\n"
        "nSeekFnRec = RECNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "STR() default-width seek script should complete");

    const auto seek_cmd = state.globals.find("lseekcmd");
    const auto seek_cmd_rec = state.globals.find("nseekcmdrec");
    const auto seek_fn = state.globals.find("lseekfn");
    const auto seek_fn_rec = state.globals.find("nseekfnrec");

    expect(seek_cmd != state.globals.end(), "command SEEK on a STR() default-width tag should be captured");
    expect(seek_cmd_rec != state.globals.end(), "command STR() default-width SEEK RECNO() should be captured");
    expect(seek_fn != state.globals.end(), "SEEK() on a STR() default-width tag should be captured");
    expect(seek_fn_rec != state.globals.end(), "SEEK() STR() default-width RECNO() should be captured");

    if (seek_cmd != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_cmd->second) == "true", "command SEEK should match STR() default-width derived keys");
    }
    if (seek_cmd_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_cmd_rec->second) == "3", "command SEEK should land on STR() default-width exact match");
    }
    if (seek_fn != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn->second) == "true", "SEEK() should match STR() default-width derived keys");
    }
    if (seek_fn_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn_rec->second) == "1", "SEEK() should land on requested STR() default-width match");
    }

    fs::remove_all(temp_root, ignored);
}

void test_seek_supports_str_decimal_tag_expressions() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_seek_str_decimal";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_people_dbf(table_path, {{"ALPHA", 10}, {"BRAVO", 20}, {"CHARLIE", 30}});
    write_synthetic_cdx(cdx_path, "AGESTRX", "UPPER(STR(AGE, 5, 1))");

    const fs::path main_path = temp_root / "seek_str_decimal.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO TAG AGESTRX\n"
        "lSeekCmd = SEEK(' 30.0')\n"
        "nSeekCmdRec = RECNO()\n"
        "GO TOP\n"
        "lSeekFn = SEEK(' 10.0', 'People', 'AGESTRX')\n"
        "nSeekFnRec = RECNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "STR() decimal seek script should complete");

    const auto seek_cmd = state.globals.find("lseekcmd");
    const auto seek_cmd_rec = state.globals.find("nseekcmdrec");
    const auto seek_fn = state.globals.find("lseekfn");
    const auto seek_fn_rec = state.globals.find("nseekfnrec");

    expect(seek_cmd != state.globals.end(), "command SEEK on a STR() decimal tag should be captured");
    expect(seek_cmd_rec != state.globals.end(), "command STR() decimal SEEK RECNO() should be captured");
    expect(seek_fn != state.globals.end(), "SEEK() on a STR() decimal tag should be captured");
    expect(seek_fn_rec != state.globals.end(), "SEEK() STR() decimal RECNO() should be captured");

    if (seek_cmd != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_cmd->second) == "true", "command SEEK should match STR() decimal derived keys");
    }
    if (seek_cmd_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_cmd_rec->second) == "3", "command SEEK should land on STR() decimal exact match");
    }
    if (seek_fn != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn->second) == "true", "SEEK() should match STR() decimal derived keys");
    }
    if (seek_fn_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn_rec->second) == "1", "SEEK() should land on requested STR() decimal match");
    }

    fs::remove_all(temp_root, ignored);
}

void test_set_near_changes_seek_failure_position() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_set_near";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "CHARLIE", "ECHO"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "set_near.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO TAG NAME\n"
        "SET NEAR ON\n"
        "SEEK 'BRAVO'\n"
        "lNearFound = FOUND()\n"
        "lNearEof = EOF()\n"
        "nNearRec = RECNO()\n"
        "SET NEAR OFF\n"
        "SEEK 'BRAVO'\n"
        "lFarFound = FOUND()\n"
        "lFarEof = EOF()\n"
        "nFarRec = RECNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SET NEAR seek script should complete");

    const auto near_found = state.globals.find("lnearfound");
    const auto near_eof = state.globals.find("lneareof");
    const auto near_rec = state.globals.find("nnearrec");
    const auto far_found = state.globals.find("lfarfound");
    const auto far_eof = state.globals.find("lfareof");
    const auto far_rec = state.globals.find("nfarrec");

    expect(near_found != state.globals.end(), "FOUND() after SET NEAR ON should be captured");
    expect(near_eof != state.globals.end(), "EOF() after SET NEAR ON should be captured");
    expect(near_rec != state.globals.end(), "RECNO() after SET NEAR ON should be captured");
    expect(far_found != state.globals.end(), "FOUND() after SET NEAR OFF should be captured");
    expect(far_eof != state.globals.end(), "EOF() after SET NEAR OFF should be captured");
    expect(far_rec != state.globals.end(), "RECNO() after SET NEAR OFF should be captured");

    if (near_found != state.globals.end()) {
        expect(copperfin::runtime::format_value(near_found->second) == "false", "SET NEAR ON should keep FOUND() false when SEEK misses");
    }
    if (near_eof != state.globals.end()) {
        expect(copperfin::runtime::format_value(near_eof->second) == "false", "SET NEAR ON should position to the nearest record instead of EOF");
    }
    if (near_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(near_rec->second) == "2", "SET NEAR ON should position to the next ordered record");
    }
    if (far_found != state.globals.end()) {
        expect(copperfin::runtime::format_value(far_found->second) == "false", "SET NEAR OFF should still report a failed seek");
    }
    if (far_eof != state.globals.end()) {
        expect(copperfin::runtime::format_value(far_eof->second) == "true", "SET NEAR OFF should leave the cursor at EOF after a missed seek");
    }
    if (far_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(far_rec->second) == "4", "SET NEAR OFF should place RECNO() at record_count + 1 after a missed seek");
    }

    expect(
        has_runtime_event(state.events, "runtime.set", "NEAR ON") &&
        has_runtime_event(state.events, "runtime.set", "NEAR OFF"),
        "SET NEAR changes should emit runtime.set events");

    fs::remove_all(temp_root, ignored);
}

void test_set_order_descending_changes_seek_ordering() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_set_order_descending";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "CHARLIE", "ECHO"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "set_order_descending.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO TAG NAME DESCENDING\n"
        "cOrder = ORDER()\n"
        "SEEK 'CHARLIE'\n"
        "lExactFound = FOUND()\n"
        "nExactRec = RECNO()\n"
        "SET NEAR ON\n"
        "SEEK 'BRAVO'\n"
        "lNearFound = FOUND()\n"
        "lNearEof = EOF()\n"
        "nNearRec = RECNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "descending SET ORDER script should complete");

    const auto order = state.globals.find("corder");
    const auto exact_found = state.globals.find("lexactfound");
    const auto exact_rec = state.globals.find("nexactrec");
    const auto near_found = state.globals.find("lnearfound");
    const auto near_eof = state.globals.find("lneareof");
    const auto near_rec = state.globals.find("nnearrec");

    expect(order != state.globals.end(), "ORDER() after descending SET ORDER should be captured");
    expect(exact_found != state.globals.end(), "FOUND() after exact descending SEEK should be captured");
    expect(exact_rec != state.globals.end(), "RECNO() after exact descending SEEK should be captured");
    expect(near_found != state.globals.end(), "FOUND() after descending SET NEAR seek should be captured");
    expect(near_eof != state.globals.end(), "EOF() after descending SET NEAR seek should be captured");
    expect(near_rec != state.globals.end(), "RECNO() after descending SET NEAR seek should be captured");

    if (order != state.globals.end()) {
        expect(copperfin::runtime::format_value(order->second) == "NAME", "descending SET ORDER should still expose the controlling tag name");
    }
    if (exact_found != state.globals.end()) {
        expect(copperfin::runtime::format_value(exact_found->second) == "true", "descending exact SEEK should still report FOUND()");
    }
    if (exact_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(exact_rec->second) == "2", "descending exact SEEK should still land on the matching row");
    }
    if (near_found != state.globals.end()) {
        expect(copperfin::runtime::format_value(near_found->second) == "false", "descending SET NEAR SEEK should still report a miss");
    }
    if (near_eof != state.globals.end()) {
        expect(copperfin::runtime::format_value(near_eof->second) == "false", "descending SET NEAR SEEK should stay off EOF when a nearby key exists");
    }
    if (near_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(near_rec->second) == "1", "descending SET NEAR SEEK should move to the next row in descending order");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.order" &&
                event.detail.find("NAME [norm=upper, coll=case-folded, dir=descending]") != std::string::npos;
        }) &&
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.seek" &&
                event.detail.find("NAME [norm=upper, coll=case-folded, dir=descending]: BRAVO -> not found") != std::string::npos;
        }),
        "descending SET ORDER and SEEK should emit order-direction metadata");

    fs::remove_all(temp_root, ignored);
}

void test_seek_command_accepts_tag_override_without_set_order() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_seek_tag_override";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "seek_tag_override.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SEEK 'BRAVO' TAG NAME\n"
        "lFound = FOUND()\n"
        "nRec = RECNO()\n"
        "cOrderAfter = ORDER()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SEEK ... TAG script should complete");

    const auto found = state.globals.find("lfound");
    const auto rec = state.globals.find("nrec");
    const auto order_after = state.globals.find("corderafter");

    expect(found != state.globals.end(), "SEEK ... TAG should expose FOUND()");
    expect(rec != state.globals.end(), "SEEK ... TAG should expose RECNO()");
    expect(order_after != state.globals.end(), "SEEK ... TAG should leave ORDER() observable");

    if (found != state.globals.end()) {
        expect(copperfin::runtime::format_value(found->second) == "true", "SEEK ... TAG should find matches using the named tag");
    }
    if (rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(rec->second) == "2", "SEEK ... TAG should position the cursor on the matching row");
    }
    if (order_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(order_after->second).empty(), "SEEK ... TAG should not permanently change the controlling order");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.seek" &&
                event.detail.find("NAME [norm=upper, coll=case-folded]: BRAVO -> found") != std::string::npos;
        }),
        "SEEK ... TAG should expose the temporary order metadata in runtime.seek events");

    fs::remove_all(temp_root, ignored);
}

void test_seek_command_accepts_descending_tag_override_without_set_order() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_seek_descending_tag_override";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "CHARLIE", "ECHO"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "seek_descending_tag_override.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET NEAR ON\n"
        "SEEK 'BRAVO' TAG NAME DESCENDING\n"
        "lFound = FOUND()\n"
        "lEof = EOF()\n"
        "nRec = RECNO()\n"
        "cOrderAfter = ORDER()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SEEK ... TAG DESCENDING script should complete");

    const auto found = state.globals.find("lfound");
    const auto eof = state.globals.find("leof");
    const auto rec = state.globals.find("nrec");
    const auto order_after = state.globals.find("corderafter");

    expect(found != state.globals.end(), "SEEK ... TAG DESCENDING should expose FOUND()");
    expect(eof != state.globals.end(), "SEEK ... TAG DESCENDING should expose EOF()");
    expect(rec != state.globals.end(), "SEEK ... TAG DESCENDING should expose RECNO()");
    expect(order_after != state.globals.end(), "SEEK ... TAG DESCENDING should leave ORDER() observable");

    if (found != state.globals.end()) {
        expect(copperfin::runtime::format_value(found->second) == "false", "descending tag override should still report a miss for an in-between key");
    }
    if (eof != state.globals.end()) {
        expect(copperfin::runtime::format_value(eof->second) == "false", "descending tag override should honor SET NEAR and stay off EOF");
    }
    if (rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(rec->second) == "1", "descending tag override should position to the next row in descending order");
    }
    if (order_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(order_after->second).empty(), "descending tag override should not permanently change the controlling order");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.seek" &&
                event.detail.find("NAME [norm=upper, coll=case-folded, dir=descending]: BRAVO -> not found") != std::string::npos;
        }),
        "SEEK ... TAG DESCENDING should expose the temporary descending metadata in runtime.seek events");

    fs::remove_all(temp_root, ignored);
}

void test_seek_related_index_functions() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_seek_functions";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "seek_functions.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO TAG NAME\n"
        "cOrder1 = ORDER()\n"
        "cOrder2 = ORDER('People', 1)\n"
        "cTag1 = TAG(1, 'People')\n"
        "lSeekFn = SEEK('BRAVO', 'People', 'NAME')\n"
        "nSeekRec = RECNO()\n"
        "GO TOP\n"
        "lIndexNoMove = INDEXSEEK('CHARLIE', .F., 'People', 'NAME')\n"
        "nAfterNoMove = RECNO()\n"
        "lIndexMove = INDEXSEEK('CHARLIE', .T., 'People', 'NAME')\n"
        "nAfterMove = RECNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "seek/index helper script should complete");

    const auto order1 = state.globals.find("corder1");
    const auto order2 = state.globals.find("corder2");
    const auto tag1 = state.globals.find("ctag1");
    const auto seek_fn = state.globals.find("lseekfn");
    const auto seek_rec = state.globals.find("nseekrec");
    const auto index_no_move = state.globals.find("lindexnomove");
    const auto after_no_move = state.globals.find("nafternomove");
    const auto index_move = state.globals.find("lindexmove");
    const auto after_move = state.globals.find("naftermove");

    expect(order1 != state.globals.end(), "ORDER() should be captured");
    expect(order2 != state.globals.end(), "ORDER(alias, pathFlag) should be captured");
    expect(tag1 != state.globals.end(), "TAG() should be captured");
    expect(seek_fn != state.globals.end(), "SEEK() should be captured");
    expect(seek_rec != state.globals.end(), "RECNO() after SEEK() should be captured");
    expect(index_no_move != state.globals.end(), "INDEXSEEK(.F.) should be captured");
    expect(after_no_move != state.globals.end(), "RECNO() after INDEXSEEK(.F.) should be captured");
    expect(index_move != state.globals.end(), "INDEXSEEK(.T.) should be captured");
    expect(after_move != state.globals.end(), "RECNO() after INDEXSEEK(.T.) should be captured");

    if (order1 != state.globals.end()) {
        expect(copperfin::runtime::format_value(order1->second) == "NAME", "ORDER() should expose the controlling tag");
    }
    if (order2 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(order2->second).find("PEOPLE.CDX") != std::string::npos,
            "ORDER(alias, pathFlag) should expose the controlling index path");
    }
    if (tag1 != state.globals.end()) {
        expect(copperfin::runtime::format_value(tag1->second) == "NAME", "TAG() should expose the first open tag");
    }
    if (seek_fn != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn->second) == "true", "SEEK() should return true for a match");
    }
    if (seek_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_rec->second) == "2", "SEEK() should move the record pointer to the matching row");
    }
    if (index_no_move != state.globals.end()) {
        expect(copperfin::runtime::format_value(index_no_move->second) == "true", "INDEXSEEK(.F.) should report matches");
    }
    if (after_no_move != state.globals.end()) {
        expect(copperfin::runtime::format_value(after_no_move->second) == "1", "INDEXSEEK(.F.) should not move the record pointer");
    }
    if (index_move != state.globals.end()) {
        expect(copperfin::runtime::format_value(index_move->second) == "true", "INDEXSEEK(.T.) should report matches");
    }
    if (after_move != state.globals.end()) {
        expect(copperfin::runtime::format_value(after_move->second) == "3", "INDEXSEEK(.T.) should move the record pointer to the match");
    }

    fs::remove_all(temp_root, ignored);
}

void test_key_and_tagcount_functions() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_key_tagcount";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    const fs::path idx_path = temp_root / "people.idx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");
    write_synthetic_idx(idx_path, "SUBSTR(NAME,1,3)");

    const fs::path main_path = temp_root / "key_tagcount.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "nTagCountAll = TAGCOUNT('People')\n"
        "cTag1 = TAG(1, 'People')\n"
        "cTag2 = TAG(2, 'People')\n"
        "cKey1 = KEY(1, 'People')\n"
        "cKey2 = KEY(2, 'People')\n"
        "cKeyMissing = KEY(99, 'People')\n"
        // RQ-CF-PRG-KEY-ORDINAL-NUMERIC-001: native Numeric admission,
        // with catchability allowing the remaining index controls to execute.
        "cKeyZero = 'unassigned'\nTRY\n"
        "cKeyZero = KEY(0, 'People')\nCATCH TO oEx\n"
        "cKeyZero = ALLTRIM(STR(oEx.ErrorNo))\nENDTRY\n"
        "cKeyNegative = 'unassigned'\nTRY\n"
        "cKeyNegative = KEY(-1, 'People')\nCATCH TO oEx\n"
        "cKeyNegative = ALLTRIM(STR(oEx.ErrorNo))\nENDTRY\n"
        "nTagCountMissingFile = TAGCOUNT('nosuchfile.cdx', 'People')\n"
        "nTagCountCdxOnly = TAGCOUNT('" + cdx_path.string() + "', 'People')\n"
        "cKeyCdxOnly = KEY('" + cdx_path.string() + "', 1, 'People')\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "KEY()/TAGCOUNT() script should complete");

    const auto tag_count_all = state.globals.find("ntagcountall");
    const auto tag1 = state.globals.find("ctag1");
    const auto tag2 = state.globals.find("ctag2");
    const auto key1 = state.globals.find("ckey1");
    const auto key2 = state.globals.find("ckey2");
    const auto key_missing = state.globals.find("ckeymissing");
    const auto key_zero = state.globals.find("ckeyzero");
    const auto key_negative = state.globals.find("ckeynegative");
    const auto tag_count_missing_file = state.globals.find("ntagcountmissingfile");
    const auto tag_count_cdx_only = state.globals.find("ntagcountcdxonly");
    const auto key_cdx_only = state.globals.find("ckeycdxonly");

    expect(tag_count_all != state.globals.end(), "TAGCOUNT('People') should be captured");
    expect(tag1 != state.globals.end(), "TAG(1, 'People') should be captured");
    expect(tag2 != state.globals.end(), "TAG(2, 'People') should be captured");
    expect(key1 != state.globals.end(), "KEY(1, 'People') should be captured");
    expect(key2 != state.globals.end(), "KEY(2, 'People') should be captured");
    expect(key_missing != state.globals.end(), "KEY(99, 'People') should be captured");
    expect(key_zero != state.globals.end(), "KEY(0, 'People') should be captured");
    expect(key_negative != state.globals.end(), "KEY(-1, 'People') should be captured");
    expect(tag_count_missing_file != state.globals.end(), "TAGCOUNT(missingFile, 'People') should be captured");
    expect(tag_count_cdx_only != state.globals.end(), "TAGCOUNT(cdxPath, 'People') should be captured");
    expect(key_cdx_only != state.globals.end(), "KEY(cdxPath, 1, 'People') should be captured");

    if (tag_count_all != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag_count_all->second) == "2",
            "TAGCOUNT('People') should count both the structural CDX tag and the companion IDX file");
    }
    if (tag1 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag1->second) == "PEOPLE",
            "TAG(1) should resolve the single-entry IDX file first, per RQ-CF-PRG-010's documented VFP9 "
            "ordinal order (open IDX files before structural CDX tags)");
    }
    if (tag2 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag2->second) == "NAME",
            "TAG(2) should resolve the structural CDX tag second");
    }
    if (key1 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key1->second) == "SUBSTR(NAME,1,3)",
            "KEY(1) should resolve the single-entry IDX file's key expression first, per RQ-CF-PRG-010's "
            "documented VFP9 ordinal order (open IDX files before structural CDX tags)");
    }
    if (key2 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key2->second) == "UPPER(NAME)",
            "KEY(2) should resolve the structural CDX tag's key expression second");
    }
    if (key_missing != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key_missing->second).empty(),
            "KEY() should return the empty string when nIndexNumber exceeds the open index count");
    }
    if (key_zero != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key_zero->second) == "11",
            "KEY(0, ...) should raise catchable argument error 11 before index lookup");
    }
    if (key_negative != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key_negative->second) == "11",
            "KEY(-1, ...) should raise catchable argument error 11 before index lookup");
    }
    if (tag_count_missing_file != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag_count_missing_file->second) == "0",
            "TAGCOUNT() should return zero for a CDXFileName that isn't open");
    }
    if (tag_count_cdx_only != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag_count_cdx_only->second) == "1",
            "TAGCOUNT(CDXFileName) should count only tags from the named compound index file");
    }
    if (key_cdx_only != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key_cdx_only->second) == "UPPER(NAME)",
            "KEY(CDXFileName, nIndexNumber) should resolve the key expression from the named compound index file");
    }

    fs::remove_all(temp_root, ignored);
}

void test_tagno_function() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_tagno";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    const fs::path idx_path = temp_root / "people.idx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");
    write_synthetic_idx(idx_path, "SUBSTR(NAME,1,3)");

    const fs::path main_path = temp_root / "tagno.prg";
    write_text(main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "nNatural = TAGNO()\n"
        "SET ORDER TO EXPRESSION UPPER(NAME)\n"
        "nTemporary = TAGNO()\n"
        "SET ORDER TO TAG NAME\n"
        "nActive = TAGNO()\n"
        "nTag = TAGNO('NAME')\n"
        "nCdxTag = TAGNO('NAME', '" + cdx_path.string() + "')\n"
        "nIdx = TAGNO('" + idx_path.filename().string() + "')\n"
        "nIdxPath = TAGNO('" + idx_path.string() + "')\n"
        "nAlias = TAGNO('NAME', '" + cdx_path.string() + "', 'People')\n"
        "nMissing = TAGNO('MISSING')\n"
        "SET ORDER TO 0\n"
        "nCleared = TAGNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "TAGNO() script should complete");
    const auto expect_number = [&](const char *name, const char *expected)
    {
        const auto found = state.globals.find(name);
        expect(found != state.globals.end(), std::string{"TAGNO() fixture should define "} + name);
        if (found != state.globals.end())
        {
            expect(copperfin::runtime::format_value(found->second) == expected,
                std::string{"TAGNO() "} + name + " should be " + expected);
        }
    };
    expect_number("nnatural", "0");
    expect_number("ntemporary", "0");
    expect_number("nactive", "2");
    expect_number("ntag", "2");
    expect_number("ncdxtag", "2");
    expect_number("nidx", "1");
    expect_number("nidxpath", "1");
    expect_number("nalias", "2");
    expect_number("nmissing", "0");
    expect_number("ncleared", "0");
    fs::remove_all(temp_root, ignored);
}

void test_key_and_tag_ordinal_order_across_companion_naming_styles() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_key_tag_naming_styles";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    // Deliberately mix companion_index_paths_for()'s two naming styles: the CDX uses
    // the "path + .cdx" style (people.dbf.cdx) while the IDX uses the ordinary
    // extension-replacing style (people.idx). RQ-CF-PRG-010 requires every open IDX
    // file to precede every CDX tag regardless of which naming style each one uses.
    const fs::path cdx_path = temp_root / "people.dbf.cdx";
    const fs::path idx_path = temp_root / "people.idx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");
    write_synthetic_idx(idx_path, "SUBSTR(NAME,1,3)");

    const fs::path main_path = temp_root / "key_tag_naming_styles.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "cTag1 = TAG(1, 'People')\n"
        "cTag2 = TAG(2, 'People')\n"
        "cKey1 = KEY(1, 'People')\n"
        "cKey2 = KEY(2, 'People')\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "cross-naming-style KEY()/TAG() script should complete");

    const auto tag1 = state.globals.find("ctag1");
    const auto tag2 = state.globals.find("ctag2");
    const auto key1 = state.globals.find("ckey1");
    const auto key2 = state.globals.find("ckey2");

    expect(tag1 != state.globals.end(), "TAG(1, 'People') should be captured");
    expect(tag2 != state.globals.end(), "TAG(2, 'People') should be captured");
    expect(key1 != state.globals.end(), "KEY(1, 'People') should be captured");
    expect(key2 != state.globals.end(), "KEY(2, 'People') should be captured");

    if (tag1 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag1->second) == "PEOPLE",
            "TAG(1) should resolve the extension-replacing-style IDX file first even though the "
            "path-appending-style CDX was probed earlier by companion_index_paths_for()");
    }
    if (tag2 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag2->second) == "NAME",
            "TAG(2) should resolve the path-appending-style CDX tag second");
    }
    if (key1 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key1->second) == "SUBSTR(NAME,1,3)",
            "KEY(1) should resolve the IDX file's key expression first regardless of companion naming style");
    }
    if (key2 != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(key2->second) == "UPPER(NAME)",
            "KEY(2) should resolve the CDX tag's key expression second regardless of companion naming style");
    }

    fs::remove_all(temp_root, ignored);
}

void test_seek_function_accepts_direction_suffix_in_order_designator() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_seek_direction_suffix";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "CHARLIE", "ECHO"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "seek_direction_suffix.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET NEAR ON\n"
        "GO TOP\n"
        "lAscFound = SEEK('BRAVO', 'People', 'NAME')\n"
        "nAscRec = RECNO()\n"
        "GO TOP\n"
        "lDescFound = SEEK('BRAVO', 'People', 'NAME DESCENDING')\n"
        "nDescRec = RECNO()\n"
        "cOrderAfter = ORDER()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SEEK() direction-suffix script should complete");

    const auto asc_found = state.globals.find("lascfound");
    const auto asc_rec = state.globals.find("nascrec");
    const auto desc_found = state.globals.find("ldescfound");
    const auto desc_rec = state.globals.find("ndescrec");
    const auto order_after = state.globals.find("corderafter");

    expect(asc_found != state.globals.end(), "ascending SEEK() result should be captured");
    expect(asc_rec != state.globals.end(), "ascending SEEK() RECNO() should be captured");
    expect(desc_found != state.globals.end(), "descending SEEK() result should be captured");
    expect(desc_rec != state.globals.end(), "descending SEEK() RECNO() should be captured");
    expect(order_after != state.globals.end(), "ORDER() after SEEK() probes should be captured");

    if (asc_found != state.globals.end()) {
        expect(copperfin::runtime::format_value(asc_found->second) == "false", "ascending SEEK() should report a miss for an in-between key");
    }
    if (asc_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(asc_rec->second) == "2", "ascending SEEK() should move to the next row in ascending order");
    }
    if (desc_found != state.globals.end()) {
        expect(copperfin::runtime::format_value(desc_found->second) == "false", "descending SEEK() should report a miss for an in-between key");
    }
    if (desc_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(desc_rec->second) == "1", "descending SEEK() should move to the next row in descending order");
    }
    if (order_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(order_after->second).empty(), "SEEK() order-designator override should not permanently change ORDER()");
    }

    fs::remove_all(temp_root, ignored);
}

void test_local_table_temporary_order_expression_parity() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_local_temp_order_parity";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "NAME", "NAME");

    const fs::path main_path = temp_root / "local_temp_order_parity.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "lSeekFn = SEEK('bravo', 'People', 'UPPER(NAME)')\n"
        "nSeekFnRec = RECNO('People')\n"
        "GO TOP IN People\n"
        "SET ORDER TO EXPRESSION UPPER(NAME)\n"
        "SEEK 'charlie'\n"
        "lFoundCmd = FOUND('People')\n"
        "nSeekCmdRec = RECNO('People')\n"
        "SET NEAR ON\n"
        "GO TOP IN People\n"
        "lSeekNearDesc = SEEK('beta', 'People', 'UPPER(NAME) DESCENDING')\n"
        "nSeekNearDescRec = RECNO('People')\n"
        "cOrderAfter = ORDER('People')\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "local temporary-order normalization parity script should complete");

    const auto seek_fn = state.globals.find("lseekfn");
    const auto seek_fn_rec = state.globals.find("nseekfnrec");
    const auto found_cmd = state.globals.find("lfoundcmd");
    const auto seek_cmd_rec = state.globals.find("nseekcmdrec");
    const auto seek_near_desc = state.globals.find("lseekneardesc");
    const auto seek_near_desc_rec = state.globals.find("nseekneardescrec");
    const auto order_after = state.globals.find("corderafter");

    expect(seek_fn != state.globals.end(), "SEEK() with UPPER(NAME) should be captured for a local table");
    expect(seek_fn_rec != state.globals.end(), "RECNO() after local SEEK() with UPPER(NAME) should be captured");
    expect(found_cmd != state.globals.end(), "FOUND() after command SEEK with local UPPER(NAME) order should be captured");
    expect(seek_cmd_rec != state.globals.end(), "RECNO() after command SEEK with local UPPER(NAME) order should be captured");
    expect(seek_near_desc != state.globals.end(), "descending local SEEK() with UPPER(NAME) should be captured");
    expect(seek_near_desc_rec != state.globals.end(), "RECNO() after descending local SEEK() with UPPER(NAME) should be captured");
    expect(order_after != state.globals.end(), "ORDER() after local temporary-order probes should be captured");

    if (seek_fn != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn->second) == "true", "SEEK() should case-fold search keys for local UPPER(NAME) temporary orders");
    }
    if (seek_fn_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_fn_rec->second) == "2", "SEEK() should position the local cursor on the normalized match");
    }
    if (found_cmd != state.globals.end()) {
        expect(copperfin::runtime::format_value(found_cmd->second) == "true", "command SEEK should case-fold search keys for local UPPER(NAME) orders");
    }
    if (seek_cmd_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_cmd_rec->second) == "3", "command SEEK should position the local cursor on the normalized match");
    }
    if (seek_near_desc != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_near_desc->second) == "false", "descending local SEEK() should still report a miss for an in-between key");
    }
    if (seek_near_desc_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_near_desc_rec->second) == "1", "descending local SEEK() should near-position to the next row in descending order after case-folding");
    }
    if (order_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(order_after->second) == "UPPER(NAME)", "SET ORDER TO EXPRESSION UPPER(NAME) should preserve the local temporary order expression as ORDER()");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.order" &&
                event.detail.find("UPPER(NAME) [norm=upper, coll=case-folded]") != std::string::npos;
        }) &&
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.seek" &&
                event.detail.find("UPPER(NAME) [norm=upper, coll=case-folded]: charlie -> found") != std::string::npos;
        }),
        "local temporary-order normalization should emit runtime.order and runtime.seek metadata");

    fs::remove_all(temp_root, ignored);
}

void test_set_order_missing_designator_is_rejected_and_expression_extension_is_explicit() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
                               ("copperfin_prg_engine_set_order_missing_designator_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "NAME", "UPPER(NAME)");

    const fs::path main_path = temp_root / "set_order_missing_designator.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO TAG NAME IN People\n"
        "GO 2 IN People\n"
        "cBeforeOrder = ORDER('People')\n"
        "nBeforeRecno = RECNO('People')\n"
        "TRY\n"
        "  SET ORDER TO TotallyMissing IN People\n"
        "CATCH TO oOrderError\n"
        "  cOrderError = oOrderError.Message\n"
        "ENDTRY\n"
        "cAfterOrder = ORDER('People')\n"
        "nAfterRecno = RECNO('People')\n"
        "SET ORDER TO EXPRESSION UPPER(NAME) IN People DESCENDING\n"
        "cExpressionOrder = ORDER('People')\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SET ORDER missing-designator recovery script should complete: " + state.message);

    const auto before_order = state.globals.find("cbeforeorder");
    const auto before_recno = state.globals.find("nbeforerecno");
    const auto order_error = state.globals.find("cordererror");
    const auto after_order = state.globals.find("cafterorder");
    const auto after_recno = state.globals.find("nafterrecno");
    const auto expression_order = state.globals.find("cexpressionorder");
    expect(before_order != state.globals.end(), "the initial verified tag order should be observable");
    expect(before_recno != state.globals.end(), "the cursor position before the missing order should be observable");
    expect(order_error != state.globals.end(), "a missing VFP order designator should raise a catchable error");
    expect(after_order != state.globals.end(), "the active order after catching a missing order should be observable");
    expect(after_recno != state.globals.end(), "the cursor position after catching a missing order should be observable");
    expect(expression_order != state.globals.end(), "the explicitly opted-in expression order should remain available");
    if (before_order != state.globals.end() && after_order != state.globals.end()) {
        expect(copperfin::runtime::format_value(before_order->second) == "NAME" &&
                   copperfin::runtime::format_value(after_order->second) == "NAME",
               "a missing bare designator must not replace the active verified tag");
    }
    if (before_recno != state.globals.end() && after_recno != state.globals.end()) {
        expect(copperfin::runtime::format_value(before_recno->second) == "2" &&
                   copperfin::runtime::format_value(after_recno->second) == "2",
               "a missing bare designator must not reposition its target cursor");
    }
    if (order_error != state.globals.end()) {
        expect(copperfin::runtime::format_value(order_error->second).find("order") != std::string::npos,
               "the missing-order error should identify the invalid order selection");
    }
    if (expression_order != state.globals.end()) {
        expect(copperfin::runtime::format_value(expression_order->second) == "UPPER(NAME)",
               "the Copperfin-only expression-order extension should retain ORDER() metadata");
    }

    fs::remove_all(temp_root, ignored);
}

void test_set_order_tag_named_expression_accepts_standard_clauses() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
                               ("copperfin_prg_engine_expression_tag_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "EXPRESSION", "UPPER(NAME)");

    const fs::path main_path = temp_root / "expression_tag_order.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO EXPRESSION IN People DESCENDING\n"
        "cDescendingTag = ORDER('People')\n"
        "GO TOP IN People\n"
        "cDescendingTop = NAME\n"
        "SET ORDER TO EXPRESSION IN People\n"
        "cAscendingTag = ORDER('People')\n"
        "GO TOP IN People\n"
        "cAscendingTop = NAME\n"
        "nBeforeUnsupportedOf = RECNO('People')\n"
        "lUnsupportedOfCaught = .F.\n"
        "TRY\n"
        "    SET ORDER TO EXPRESSION OF People.cdx\n"
        "CATCH\n"
        "    lUnsupportedOfCaught = .T.\n"
        "ENDTRY\n"
        "nAfterUnsupportedOf = RECNO('People')\n"
        "cOrderAfterUnsupportedOf = ORDER('People')\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "a real tag named EXPRESSION should accept standard SET ORDER clauses: " + state.message);

    const auto expect_global = [&](const std::string& name, const std::string& expected) {
        const auto found = state.globals.find(name);
        expect(found != state.globals.end(), "the EXPRESSION tag probe should produce " + name);
        if (found != state.globals.end()) {
            expect(copperfin::runtime::format_value(found->second) == expected,
                   name + " should be " + expected + ", got " + copperfin::runtime::format_value(found->second));
        }
    };
    expect_global("cdescendingtag", "EXPRESSION");
    expect_global("cdescendingtop", "CHARLIE");
    expect_global("cascendingtag", "EXPRESSION");
    expect_global("cascendingtop", "ALPHA");
    expect_global("lunsupportedofcaught", "true");
    expect_global("nbeforeunsupportedof", "1");
    expect_global("nafterunsupportedof", "1");
    expect_global("corderafterunsupportedof", "EXPRESSION");

    fs::remove_all(temp_root, ignored);
}

void test_seek_explicit_missing_tag_does_not_fall_back_to_temporary_expression() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() /
                               ("copperfin_prg_engine_seek_missing_explicit_tag_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path cdx_path = temp_root / "people.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(cdx_path, "OTHER", "UPPER(NAME)");

    const fs::path main_path = temp_root / "seek_missing_explicit_tag.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "GO 2 IN People\n"
        "nBefore = RECNO('People')\n"
        "lCaught = .F.\n"
        "TRY\n"
        "    SEEK 'BRAVO' TAG NAME\n"
        "CATCH\n"
        "    lCaught = .T.\n"
        "ENDTRY\n"
        "lOrderCaught = .F.\n"
        "TRY\n"
        "    SEEK 'BRAVO' ORDER NAME\n"
        "CATCH\n"
        "    lOrderCaught = .T.\n"
        "ENDTRY\n"
        "nAfter = RECNO('People')\n"
        "cOrderAfter = ORDER('People')\n"
        "SEEK 'ZZZZ' ORDER OTHER\n"
        "lFoundAfterPriorOrderError = FOUND()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "SEEK with a missing explicit TAG should be catchable: " + state.message);

    const auto expect_global = [&](const std::string& name, const std::string& expected) {
        const auto found = state.globals.find(name);
        expect(found != state.globals.end(), "the missing explicit TAG probe should produce " + name);
        if (found != state.globals.end()) {
            expect(copperfin::runtime::format_value(found->second) == expected,
                   name + " should be " + expected + ", got " + copperfin::runtime::format_value(found->second));
        }
    };
    expect_global("lcaught", "true");
    expect_global("lordercaught", "true");
    expect_global("nbefore", "2");
    expect_global("nafter", "2");
    expect_global("corderafter", "");
    expect_global("lfoundafterpriorordererror", "false");

    fs::remove_all(temp_root, ignored);
}

void test_vfp9_cdx_order_fixture_navigation_and_seek_match_native_observations() {
    namespace fs = std::filesystem;
    const fs::path fixture_dir = fs::path(COPPERFIN_TEST_SOURCE_ROOT) /
                                 "tests/fixtures/vfp9-cdx-order-seek-6334";
    const fs::path temp_root = fs::temp_directory_path() /
                               ("copperfin_vfp9_cdx_order_fixture_6334_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path main_path = temp_root / "native_cdx_order_fixture.prg";
    std::ostringstream script;
    script << "USE '" << (fixture_dir / "cdx6334.dbf").string() << "' ALIAS Indexed IN 0\n";
    struct NativeScanExpectation {
        const char* tag;
        int first_id;
        int last_id;
    };
    const NativeScanExpectation scans[] = {
        {"NAMEASC", 4, 4094},
        {"NAMEDESC", 4094, 4},
        {"GROUPDUP", 1184, 415},
        {"IDASC", 1, 4096},
        {"BALASC", 2250, 2277},
        {"DATEASC", 3650, 3649},
    };
    for (const auto& scan : scans) {
        std::string suffix = scan.tag;
        std::transform(suffix.begin(), suffix.end(), suffix.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
        script << "SET ORDER TO TAG " << scan.tag << " IN Indexed\n"
               << "GO TOP IN Indexed\n"
               << "nFirst" << suffix << " = id\n"
               << "nCount" << suffix << " = RECCOUNT('Indexed')\n"
               << "GO BOTTOM IN Indexed\n"
               << "nLast" << suffix << " = id\n";
    }
    script << "SET ORDER TO TAG NAMEASC IN Indexed\n"
           << "lSeekName = SEEK('ACCOUNT-000001', 'Indexed')\n"
           << "nSeekNameRecno = RECNO('Indexed')\n"
           << "nSeekNameId = id\n"
           << "SET ORDER TO TAG NAMEDESC IN Indexed\n"
           << "lSeekDescending = SEEK('A-002048', 'Indexed')\n"
           << "nSeekDescendingRecno = RECNO('Indexed')\n"
           << "nSeekDescendingId = id\n"
           << "SET ORDER TO TAG GROUPDUP IN Indexed\n"
           << "lSeekDuplicate = SEEK('G00', 'Indexed')\n"
           << "nSeekDuplicateRecno = RECNO('Indexed')\n"
           << "nSeekDuplicateId = id\n"
           << "SET ORDER TO TAG IDASC IN Indexed\n"
           << "lSeekIDFirst = SEEK(1, 'Indexed')\n"
           << "nSeekIDFirstRecno = RECNO('Indexed')\n"
           << "nSeekIDFirstId = id\n"
           << "lSeekIDPastEnd = SEEK(4097, 'Indexed')\n"
           << "nSeekIDPastEndRecno = RECNO('Indexed')\n"
           << "lSeekIDPastEndEOF = EOF('Indexed')\n"
           << "SET ORDER TO TAG BALASC IN Indexed\n"
           << "lSeekZeroBalance = SEEK(0, 'Indexed')\n"
           << "nSeekZeroBalanceRecno = RECNO('Indexed')\n"
           << "nSeekZeroBalanceId = id\n"
           << "SET ORDER TO TAG NAMEASC IN Indexed\n"
           << "GO 1772 IN Indexed\n"
           << "cBeforeMissingOrder = ORDER('Indexed')\n"
           << "nBeforeMissingOrder = RECNO('Indexed')\n"
           << "TRY\n"
           << "  SET ORDER TO TotallyMissing IN Indexed\n"
           << "CATCH TO oMissingOrder\n"
           << "  cMissingOrderError = oMissingOrder.Message\n"
           << "ENDTRY\n"
           << "cAfterMissingOrder = ORDER('Indexed')\n"
           << "nAfterMissingOrder = RECNO('Indexed')\n"
           << "RETURN\n";
    write_text(main_path, script.str());

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "the captured VFP9 4,096-row CDX order probe should complete: " + state.message);

    const auto expect_global = [&](const std::string& name, const std::string& expected, const std::string& why) {
        const auto found = state.globals.find(name);
        expect(found != state.globals.end(), why + " (global missing: " + name + ")");
        if (found != state.globals.end()) {
            expect(copperfin::runtime::format_value(found->second) == expected,
                   why + " (expected " + expected + ", got " + copperfin::runtime::format_value(found->second) + ")");
        }
    };
    for (const auto& scan : scans) {
        std::string suffix = scan.tag;
        std::transform(suffix.begin(), suffix.end(), suffix.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
        expect_global("nfirst" + suffix, std::to_string(scan.first_id),
                      std::string("the ") + scan.tag + " top row should match VFP9's captured first row");
        expect_global("ncount" + suffix, "4096",
                      std::string("the ") + scan.tag + " should be selected on the full native fixture");
        expect_global("nlast" + suffix, std::to_string(scan.last_id),
                      std::string("the ") + scan.tag + " final row should match VFP9's captured last row");
    }
    expect_global("lseekname", "true", "the native NAMEASC exact-key SEEK should succeed");
    expect_global("nseeknamerecno", "1", "the native NAMEASC exact-key SEEK should land at RECNO 1");
    expect_global("nseeknameid", "1", "the native NAMEASC exact-key SEEK should return ID 1");
    expect_global("lseekdescending", "true", "the native NAMEDESC exact-key SEEK should succeed");
    expect_global("nseekdescendingrecno", "1772", "the native NAMEDESC exact-key SEEK should land at RECNO 1772");
    expect_global("nseekdescendingid", "2048", "the native NAMEDESC exact-key SEEK should return ID 2048");
    expect_global("lseekduplicate", "true", "the native duplicate-key SEEK should succeed");
    expect_global("nseekduplicaterecno", "12", "the duplicate-key SEEK should choose VFP9's first tied RECNO");
    expect_global("nseekduplicateid", "1184", "the duplicate-key SEEK should choose VFP9's first tied row");
    expect_global("lseekidfirst", "true", "the native numeric IDASC SEEK should find the first key");
    expect_global("nseekidfirstrecno", "1", "the native numeric IDASC SEEK should land at RECNO 1");
    expect_global("nseekidfirstid", "1", "the native numeric IDASC SEEK should return ID 1");
    expect_global("lseekidpastend", "false", "the native IDASC SEEK above the key range should miss");
    expect_global("nseekidpastendrecno", "4097", "the native out-of-range IDASC SEEK should move to EOF position");
    expect_global("lseekidpastendeof", "true", "the native out-of-range IDASC SEEK should report EOF");
    expect_global("lseekzerobalance", "true", "the native numeric BALASC SEEK should find the first balance key");
    expect_global("nseekzerobalancerecno", "382", "the native numeric BALASC SEEK should land at RECNO 382");
    expect_global("nseekzerobalanceid", "2250", "the native numeric BALASC SEEK should return ID 2250");
    expect_global("cbeforemissingorder", "NAMEASC", "the known tag should be active before the missing-order probe");
    expect_global("nbeforemissingorder", "1772", "the target cursor should be at RECNO 1772 before the missing-order probe");
    expect_global("cmissingordererror", "Requested order does not exist",
                  "a missing bare designator should raise the localized catchable order error");
    expect_global("caftermissingorder", "NAMEASC", "failure should preserve the prior active order");
    expect_global("naftermissingorder", "1772", "failure should preserve the target cursor position");

    fs::remove_all(temp_root, ignored);
}

void test_promo_vfp9_index_order_fixture_prints_native_order_and_seek_results() {
    namespace fs = std::filesystem;
    const fs::path fixture_dir = fs::path(COPPERFIN_TEST_SOURCE_ROOT) /
                                 "tests/fixtures/vfp9-index-order-recovery";
    const fs::path temp_root = fs::temp_directory_path() /
                               ("copperfin_promo_index_order_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "indexed_demo.dbf";
    const fs::path cdx_path = temp_root / "indexed_demo.cdx";
    fs::copy_file(fixture_dir / "indexed_demo.dbf", table_path);
    fs::copy_file(fixture_dir / "indexed_demo.cdx", cdx_path);

    const fs::path main_path = temp_root / "promo_index_order.prg";
    write_text(
        main_path,
        "USE 'indexed_demo.dbf'\n"
        "? \"Table records: \" + LTRIM(STR(RECCOUNT()))\n"
        "? \"Stored order:\"\n"
        "SCAN\n"
        "  ? \"  \" + ALLTRIM(name)\n"
        "ENDSCAN\n"
        "SET ORDER TO TAG DESCTAG\n"
        "? \"Order \" + ORDER() + \":\"\n"
        "GO TOP\n"
        "SCAN\n"
        "  ? \"  \" + ALLTRIM(name)\n"
        "ENDSCAN\n"
        "SET ORDER TO TAG ASCTAG\n"
        "GO TOP\n"
        "? \"Order \" + ORDER() + \", first: \" + ALLTRIM(name)\n"
        "SEEK \"CHARLIE\"\n"
        "? \"Seek CHARLIE: \" + IIF(FOUND(), \"found\", \"not found\") + \", record \" + LTRIM(STR(RECNO()))\n"
        "USE\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "the promo fixture's native-order replay should complete: " + state.message);

    std::vector<std::string> printed_lines;
    for (const auto& event : state.events) {
        if (event.category == "runtime.print") {
            printed_lines.push_back(event.detail);
        }
    }
    const std::vector<std::string> expected_lines = {
        "Table records: 3",
        "Stored order:",
        "  ALPHA",
        "  CHARLIE",
        "  BRAVO",
        "Order DESCTAG:",
        "  CHARLIE",
        "  BRAVO",
        "  ALPHA",
        "Order ASCTAG, first: ALPHA",
        "Seek CHARLIE: found, record 2",
    };
    std::ostringstream printed_output;
    for (const auto& line : printed_lines) {
        printed_output << "\n  [" << line << "]";
    }
    expect(printed_lines == expected_lines,
           "the copied real-VFP9 fixture must print its captured ordered-scan and SEEK results in order; got:" +
               printed_output.str());

    fs::remove_all(temp_root, ignored);
}

void test_vfp9_repeat_scan_after_eof_restarts_at_selected_order_top() {
    namespace fs = std::filesystem;
    const fs::path fixture_dir = fs::path(COPPERFIN_TEST_SOURCE_ROOT) /
                                 "tests/fixtures/vfp9-index-order-recovery";
    const fs::path temp_root = fs::temp_directory_path() /
                               ("copperfin_vfp9_repeat_scan_7358_" + std::to_string(_getpid()));
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    for (const char* name : {"indexed_demo.dbf", "indexed_demo.cdx"}) {
        std::error_code copy_error;
        fs::copy_file(fixture_dir / name, temp_root / name,
                      fs::copy_options::overwrite_existing, copy_error);
        expect(!copy_error,
               std::string("#7358: failed to copy isolated VFP9 fixture ") + name +
                   (copy_error ? ": " + copy_error.message() : std::string{}));
        if (copy_error) {
            fs::remove_all(temp_root, ignored);
            return;
        }
    }

    const fs::path main_path = temp_root / "repeat_scan.prg";
    write_text(
        main_path,
        "USE indexed_demo\n"
        "SET ORDER TO TAG DESCTAG\n"
        "GO TOP\n"
        "cFirstDescending = ''\n"
        "SCAN\n"
        "  cFirstDescending = cFirstDescending + ALLTRIM(name) + ','\n"
        "ENDSCAN\n"
        "lEofAfterFirst = EOF()\n"
        "cRepeatDescending = ''\n"
        "SCAN\n"
        "  cRepeatDescending = cRepeatDescending + ALLTRIM(name) + ','\n"
        "ENDSCAN\n"
        "lEofAfterRepeat = EOF()\n"
        "SET ORDER TO TAG ASCTAG\n"
        "lEofAfterOrderChange = EOF()\n"
        "cRepeatAscending = ''\n"
        "SCAN\n"
        "  cRepeatAscending = cRepeatAscending + ALLTRIM(name) + ','\n"
        "ENDSCAN\n"
        "GO TOP\n"
        "cAscendingGoTopControl = ''\n"
        "SCAN\n"
        "  cAscendingGoTopControl = cAscendingGoTopControl + ALLTRIM(name) + ','\n"
        "ENDSCAN\n"
        "lEofBeforeNextScope = EOF()\n"
        "SCAN NEXT 1\n"
        "  REPLACE name WITH 'MUTATED'\n"
        "ENDSCAN\n"
        "lEofAfterNextScope = EOF()\n"
        "lEofBeforeRecordScope = EOF()\n"
        "SCAN RECORD 1\n"
        "  REPLACE name WITH 'MUTATED'\n"
        "ENDSCAN\n"
        "lEofAfterRecordScope = EOF()\n"
        "GO TOP\n"
        "cNamesAfterScope = ''\n"
        "SCAN\n"
        "  cNamesAfterScope = cNamesAfterScope + ALLTRIM(name) + ','\n"
        "ENDSCAN\n"
        "RETURN\n");

    auto session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));
    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed,
           "#7358: the isolated VFP9 repeat-SCAN fixture should complete: " + state.message);

    const auto expect_global = [&](const char* name, const char* expected, const char* behavior) {
        const auto found = state.globals.find(name);
        expect(found != state.globals.end(), std::string("#7358: missing ") + name);
        if (found != state.globals.end()) {
            const std::string actual = copperfin::runtime::format_value(found->second);
            expect(actual == expected,
                   std::string("#7358: ") + behavior + " (expected '" + expected + "', got '" + actual + "')");
        }
    };
    expect_global("cfirstdescending", "CHARLIE,BRAVO,ALPHA,",
                  "the initial descending scan should match the retained VFP9 row sequence");
    expect_global("leofafterfirst", "true", "the initial descending scan should leave EOF true");
    expect_global("crepeatdescending", "CHARLIE,BRAVO,ALPHA,",
                  "a same-order SCAN after ENDSCAN should restart at the top without GO TOP");
    expect_global("leofafterrepeat", "true", "the repeated descending scan should leave EOF true");
    expect_global("leofafterorderchange", "true", "changing order at EOF should preserve the pre-scan EOF state");
    expect_global("crepeatascending", "ALPHA,BRAVO,CHARLIE,",
                  "a SCAN after changing to ASCTAG should restart at its top without GO TOP");
    expect_global("cascendinggotopcontrol", "ALPHA,BRAVO,CHARLIE,",
                  "the explicit GO TOP control should still scan the ascending order");
    expect_global("leofbeforenextscope", "true", "the NEXT scope control should begin at EOF");
    expect_global("leofafternextscope", "true", "the EOF NEXT scope must not restart an unbounded scan");
    expect_global("leofbeforerecordscope", "true", "the RECORD scope control should begin at EOF");
    expect_global("leofafterrecordscope", "true", "the EOF RECORD scope must not restart an unbounded scan");
    expect_global("cnamesafterscope", "ALPHA,BRAVO,CHARLIE,",
                  "bounded scans at EOF must not replay a mutating body over the whole table");

    fs::remove_all(temp_root, ignored);
}

void test_order_and_tag_preserve_index_file_identity() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_idx_identity";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path idx_path = temp_root / "people.idx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_idx(idx_path, "UPPER(NAME)");

    const fs::path main_path = temp_root / "idx_identity.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "SET ORDER TO 1\n"
        "cOrderPath = ORDER('People', 1)\n"
        "cTagFromIdx = TAG('" + idx_path.string() + "', 1, 'People')\n"
        "lSeek = SEEK('CHARLIE', 'People')\n"
        "nSeekRec = RECNO()\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "idx identity script should complete");

    const auto order_path = state.globals.find("corderpath");
    const auto tag_from_idx = state.globals.find("ctagfromidx");
    const auto seek_value = state.globals.find("lseek");
    const auto seek_rec = state.globals.find("nseekrec");

    expect(order_path != state.globals.end(), "ORDER(alias, pathFlag) should be captured for IDX-backed orders");
    expect(tag_from_idx != state.globals.end(), "TAG(indexFile, tagNumber, alias) should be captured for IDX-backed orders");
    expect(seek_value != state.globals.end(), "SEEK() should be captured for IDX-backed orders");
    expect(seek_rec != state.globals.end(), "RECNO() after IDX-backed SEEK() should be captured");

    if (order_path != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(order_path->second).find("PEOPLE.IDX") != std::string::npos,
            "ORDER(alias, pathFlag) should preserve the actual IDX file identity");
    }
    if (tag_from_idx != state.globals.end()) {
        expect(
            copperfin::runtime::format_value(tag_from_idx->second) == "PEOPLE",
            "TAG(indexFile, tagNumber, alias) should resolve the order from the actual IDX file");
    }
    if (seek_value != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_value->second) == "true", "SEEK() should work with the loaded IDX order");
    }
    if (seek_rec != state.globals.end()) {
        expect(copperfin::runtime::format_value(seek_rec->second) == "3", "SEEK() should move to the matching record when using the IDX order");
    }

    fs::remove_all(temp_root, ignored);
}

void test_local_command_seek_in_target_with_temporary_order_expression() {
    namespace fs = std::filesystem;
    const fs::path temp_root = fs::temp_directory_path() / "copperfin_prg_engine_local_command_seek_in_target_temp_order";
    std::error_code ignored;
    fs::remove_all(temp_root, ignored);
    fs::create_directories(temp_root);

    const fs::path table_path = temp_root / "people.dbf";
    const fs::path people_cdx_path = temp_root / "people.cdx";
    const fs::path other_cdx_path = temp_root / "other.cdx";
    write_simple_dbf(table_path, {"ALPHA", "BRAVO", "CHARLIE"});
    write_synthetic_cdx(people_cdx_path, "NAME", "NAME");
    write_synthetic_cdx(other_cdx_path, "NAME", "NAME");

    const fs::path main_path = temp_root / "local_command_seek_in_target_temp_order.prg";
    write_text(
        main_path,
        "USE '" + table_path.string() + "' ALIAS People IN 0\n"
        "USE '" + table_path.string() + "' ALIAS Other AGAIN IN 0\n"
        "SELECT Other\n"
        "nOtherRecBefore = RECNO()\n"
        "SET ORDER TO EXPRESSION UPPER(NAME) IN People\n"
        "cPeopleOrder = ORDER('People')\n"
        "cOtherOrder = ORDER('Other')\n"
        "SEEK 'CHARLIE' IN People\n"
        "cAliasAfterSeek = ALIAS()\n"
        "nOtherRecAfter = RECNO()\n"
        "nPeopleRecAfterSeek = RECNO('People')\n"
        "SELECT People\n"
        "cPeopleNameAfterSeek = NAME\n"
        "RETURN\n");

    copperfin::runtime::PrgRuntimeSession session = copperfin::runtime::PrgRuntimeSession::create(
        make_runtime_session_options(main_path.string(), temp_root.string()));

    const auto state = session.run(copperfin::runtime::DebugResumeAction::continue_run);
    expect(state.completed, "local command-path SEEK IN target temporary-order script should complete");

    const auto other_rec_before = state.globals.find("notherrecbefore");
    const auto people_order = state.globals.find("cpeopleorder");
    const auto other_order = state.globals.find("cotherorder");
    const auto alias_after_seek = state.globals.find("caliasafterseek");
    const auto other_rec_after = state.globals.find("notherrecafter");
    const auto people_rec_after_seek = state.globals.find("npeoplerecafterseek");
    const auto people_name_after_seek = state.globals.find("cpeoplenameafterseek");

    expect(other_rec_before != state.globals.end(), "RECNO() before targeted local SEEK should be captured");
    expect(people_order != state.globals.end(), "ORDER('People') after targeted local SET ORDER should be captured");
    expect(other_order != state.globals.end(), "ORDER('Other') after targeted local SET ORDER should be captured");
    expect(alias_after_seek != state.globals.end(), "ALIAS() after targeted local SEEK should be captured");
    expect(other_rec_after != state.globals.end(), "RECNO() on selected local cursor after targeted SEEK should be captured");
    expect(people_rec_after_seek != state.globals.end(), "RECNO() on targeted local cursor after targeted SEEK should be captured");
    expect(people_name_after_seek != state.globals.end(), "NAME on targeted local cursor after targeted SEEK should be captured");

    if (other_rec_before != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_before->second) == "1", "selected local cursor should begin at first record");
    }
    if (people_order != state.globals.end()) {
        expect(copperfin::runtime::format_value(people_order->second) == "UPPER(NAME)", "SET ORDER TO EXPRESSION UPPER(NAME) IN People should affect the targeted local cursor");
    }
    if (other_order != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_order->second).empty(), "SET ORDER TO ... IN People should not alter the selected non-target local cursor");
    }
    if (alias_after_seek != state.globals.end()) {
        expect(uppercase_ascii(copperfin::runtime::format_value(alias_after_seek->second)) == "OTHER", "SEEK ... IN People should preserve the current selected alias");
    }
    if (other_rec_after != state.globals.end()) {
        expect(copperfin::runtime::format_value(other_rec_after->second) == "1", "SEEK ... IN People should not move the selected non-target local cursor pointer");
    }
    if (people_rec_after_seek != state.globals.end()) {
        expect(copperfin::runtime::format_value(people_rec_after_seek->second) == "3", "SEEK ... IN People should move the targeted local cursor pointer to the match");
    }
    if (people_name_after_seek != state.globals.end()) {
        expect(copperfin::runtime::format_value(people_name_after_seek->second) == "CHARLIE", "SEEK ... IN People should expose the targeted local row values");
    }

    expect(
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.order" &&
                event.detail.find("UPPER(NAME) [norm=upper, coll=case-folded]") != std::string::npos;
        }) &&
        std::any_of(state.events.begin(), state.events.end(), [](const auto& event) {
            return event.category == "runtime.seek" &&
                event.detail.find("UPPER(NAME) [norm=upper, coll=case-folded]: CHARLIE -> found") != std::string::npos;
        }),
        "local command-path SET ORDER ... IN and SEEK ... IN should emit runtime.order and runtime.seek events for targeted local cursors");

    fs::remove_all(temp_root, ignored);
}


}
