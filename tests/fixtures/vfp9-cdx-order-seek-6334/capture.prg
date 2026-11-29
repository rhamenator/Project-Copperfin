* Reproducible multi-level CDX fixture and native order/SEEK observations.
* Run only in a disposable directory on the installed VFP9 test VM.
LOCAL lcRoot, lnScan, lnSeek
LOCAL lnInsert, lnID, lnRows, lnWritten, lcName, lcGroup
LOCAL lcRegion, lnBalance, ldOpened, llActive, lcProbe, llFound

lcRoot = SYS(5) + CURDIR()
IF NOT DIRECTORY(lcRoot)
    MD (lcRoot)
ENDIF
SET DEFAULT TO (lcRoot)
SET SAFETY OFF
SET COLLATE TO "MACHINE"
SET DATE YMD
SET CENTURY ON
SET DELETED OFF
SET EXACT OFF
SET NEAR OFF

IF USED("cdx6334")
    USE IN cdx6334
ENDIF
IF FILE("cdx6334.dbf")
    ERASE cdx6334.dbf
ENDIF
IF FILE("cdx6334.cdx")
    ERASE cdx6334.cdx
ENDIF
IF FILE("order-scan.tsv")
    ERASE order-scan.tsv
ENDIF
IF FILE("seek.tsv")
    ERASE seek.tsv
ENDIF
IF FILE("environment.txt")
    ERASE environment.txt
ENDIF

lnRows = 4096
CREATE TABLE cdx6334 (id I, region C(6), acct_name C(40), group_code C(3), ;
    balance N(10,2), opened D, active L)

* A coprime stride makes physical insertion order deterministic but distinct
* from ID order. The generated tags therefore require real B-tree traversal.
FOR lnInsert = 1 TO lnRows
    lnID = MOD((lnInsert - 1) * 1597, lnRows) + 1
    DO CASE
    CASE MOD(lnID, 4) = 0
        lcName = "A-" + PADL(ALLTRIM(STR(lnID, 6, 0)), 6, "0")
    CASE MOD(lnID, 4) = 1
        lcName = "ACCOUNT-" + PADL(ALLTRIM(STR(lnID, 6, 0)), 6, "0")
    CASE MOD(lnID, 4) = 2
        lcName = "CLIENT-REFERENCE-" + PADL(ALLTRIM(STR(lnID, 6, 0)), 6, "0")
    OTHERWISE
        lcName = "CLIENT-PORTFOLIO-" + PADL(ALLTRIM(STR(lnID, 6, 0)), 6, "0")
    ENDCASE
    lcGroup = "G" + PADL(ALLTRIM(STR(MOD(lnID, 32), 2, 0)), 2, "0")
    DO CASE
    CASE MOD(lnID, 5) = 0
        lcRegion = "APAC"
    CASE MOD(lnID, 5) = 1
        lcRegion = "EMEA"
    CASE MOD(lnID, 5) = 2
        lcRegion = "LATAM"
    CASE MOD(lnID, 5) = 3
        lcRegion = "NA"
    OTHERWISE
        lcRegion = "PAC"
    ENDCASE
    lnBalance = MOD(lnID * 37, 250) / 100
    ldOpened = {^2020-01-01} + MOD(lnID, 3650)
    llActive = MOD(lnID, 2) = 0
    INSERT INTO cdx6334 (id, region, acct_name, group_code, balance, opened, active) ;
        VALUES (lnID, lcRegion, lcName, lcGroup, lnBalance, ldOpened, llActive)
ENDFOR

INDEX ON acct_name TAG NAMEASC
INDEX ON acct_name TAG NAMEDESC DESCENDING
INDEX ON group_code TAG GROUPDUP
INDEX ON id TAG IDASC
INDEX ON balance TAG BALASC
INDEX ON opened TAG DATEASC

STRTOFILE("VFP_VERSION=" + VERSION() + CHR(13) + CHR(10) + ;
    "rows=" + ALLTRIM(STR(RECCOUNT(), 10, 0)) + CHR(13) + CHR(10) + ;
    "tags=" + ALLTRIM(STR(TAGCOUNT(), 4, 0)) + CHR(13) + CHR(10) + ;
    "collate=MACHINE" + CHR(13) + CHR(10), "environment.txt")

lnScan = FCREATE("order-scan.tsv")
IF lnScan < 0
    ERROR 1098
ENDIF
=FPUTS(lnScan, "tag" + CHR(9) + "recno" + CHR(9) + "id" + CHR(9) + ;
    "region" + CHR(9) + "acct_name" + CHR(9) + "group_code" + CHR(9) + ;
    "balance" + CHR(9) + "opened" + CHR(9) + "active")

SET ORDER TO NAMEASC
GO TOP
lnWritten = 0
SCAN
    lnWritten = lnWritten + 1
    =FPUTS(lnScan, "NAMEASC" + CHR(9) + ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + ;
        ALLTRIM(STR(id, 6, 0)) + CHR(9) + ALLTRIM(region) + CHR(9) + ;
        ALLTRIM(acct_name) + CHR(9) + ALLTRIM(group_code) + CHR(9) + ;
        ALLTRIM(STR(balance, 10, 2)) + CHR(9) + DTOC(opened, 1) + CHR(9) + ;
        IIF(active, "T", "F"))
ENDSCAN
IF lnWritten <> lnRows
    ERROR 1098
ENDIF

SET ORDER TO NAMEDESC
GO TOP
lnWritten = 0
SCAN
    lnWritten = lnWritten + 1
    =FPUTS(lnScan, "NAMEDESC" + CHR(9) + ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + ;
        ALLTRIM(STR(id, 6, 0)) + CHR(9) + ALLTRIM(region) + CHR(9) + ;
        ALLTRIM(acct_name) + CHR(9) + ALLTRIM(group_code) + CHR(9) + ;
        ALLTRIM(STR(balance, 10, 2)) + CHR(9) + DTOC(opened, 1) + CHR(9) + ;
        IIF(active, "T", "F"))
ENDSCAN
IF lnWritten <> lnRows
    ERROR 1098
ENDIF

SET ORDER TO GROUPDUP
GO TOP
lnWritten = 0
SCAN
    lnWritten = lnWritten + 1
    =FPUTS(lnScan, "GROUPDUP" + CHR(9) + ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + ;
        ALLTRIM(STR(id, 6, 0)) + CHR(9) + ALLTRIM(region) + CHR(9) + ;
        ALLTRIM(acct_name) + CHR(9) + ALLTRIM(group_code) + CHR(9) + ;
        ALLTRIM(STR(balance, 10, 2)) + CHR(9) + DTOC(opened, 1) + CHR(9) + ;
        IIF(active, "T", "F"))
ENDSCAN
IF lnWritten <> lnRows
    ERROR 1098
ENDIF

SET ORDER TO IDASC
GO TOP
lnWritten = 0
SCAN
    lnWritten = lnWritten + 1
    =FPUTS(lnScan, "IDASC" + CHR(9) + ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + ;
        ALLTRIM(STR(id, 6, 0)) + CHR(9) + ALLTRIM(region) + CHR(9) + ;
        ALLTRIM(acct_name) + CHR(9) + ALLTRIM(group_code) + CHR(9) + ;
        ALLTRIM(STR(balance, 10, 2)) + CHR(9) + DTOC(opened, 1) + CHR(9) + ;
        IIF(active, "T", "F"))
ENDSCAN
IF lnWritten <> lnRows
    ERROR 1098
ENDIF

SET ORDER TO BALASC
GO TOP
lnWritten = 0
SCAN
    lnWritten = lnWritten + 1
    =FPUTS(lnScan, "BALASC" + CHR(9) + ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + ;
        ALLTRIM(STR(id, 6, 0)) + CHR(9) + ALLTRIM(region) + CHR(9) + ;
        ALLTRIM(acct_name) + CHR(9) + ALLTRIM(group_code) + CHR(9) + ;
        ALLTRIM(STR(balance, 10, 2)) + CHR(9) + DTOC(opened, 1) + CHR(9) + ;
        IIF(active, "T", "F"))
ENDSCAN
IF lnWritten <> lnRows
    ERROR 1098
ENDIF

SET ORDER TO DATEASC
GO TOP
lnWritten = 0
SCAN
    lnWritten = lnWritten + 1
    =FPUTS(lnScan, "DATEASC" + CHR(9) + ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + ;
        ALLTRIM(STR(id, 6, 0)) + CHR(9) + ALLTRIM(region) + CHR(9) + ;
        ALLTRIM(acct_name) + CHR(9) + ALLTRIM(group_code) + CHR(9) + ;
        ALLTRIM(STR(balance, 10, 2)) + CHR(9) + DTOC(opened, 1) + CHR(9) + ;
        IIF(active, "T", "F"))
ENDSCAN
IF lnWritten <> lnRows
    ERROR 1098
ENDIF
=FCLOSE(lnScan)

lnSeek = FCREATE("seek.tsv")
IF lnSeek < 0
    ERROR 1098
ENDIF
=FPUTS(lnSeek, "tag" + CHR(9) + "probe" + CHR(9) + "found" + CHR(9) + ;
    "recno" + CHR(9) + "id" + CHR(9) + "eof")

SET ORDER TO NAMEASC
lcProbe = "ACCOUNT-000001"
llFound = SEEK(lcProbe)
=FPUTS(lnSeek, "NAMEASC" + CHR(9) + lcProbe + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))
lcProbe = "ACCOUNT-000000"
llFound = SEEK(lcProbe)
=FPUTS(lnSeek, "NAMEASC" + CHR(9) + lcProbe + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))
lcProbe = "ZZZ-999999"
llFound = SEEK(lcProbe)
=FPUTS(lnSeek, "NAMEASC" + CHR(9) + lcProbe + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))

SET ORDER TO NAMEDESC
lcProbe = "A-002048"
llFound = SEEK(lcProbe)
=FPUTS(lnSeek, "NAMEDESC" + CHR(9) + lcProbe + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))

SET ORDER TO GROUPDUP
lcProbe = "G00"
llFound = SEEK(lcProbe)
=FPUTS(lnSeek, "GROUPDUP" + CHR(9) + lcProbe + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))

SET ORDER TO IDASC
llFound = SEEK(1)
=FPUTS(lnSeek, "IDASC" + CHR(9) + "1" + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))
llFound = SEEK(0)
=FPUTS(lnSeek, "IDASC" + CHR(9) + "0" + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))
llFound = SEEK(4097)
=FPUTS(lnSeek, "IDASC" + CHR(9) + "4097" + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))

SET ORDER TO BALASC
llFound = SEEK(0.00)
=FPUTS(lnSeek, "BALASC" + CHR(9) + "0.00" + CHR(9) + IIF(llFound, "T", "F") + CHR(9) + ;
    ALLTRIM(STR(RECNO(), 6, 0)) + CHR(9) + IIF(EOF(), "", ALLTRIM(STR(id, 6, 0))) + CHR(9) + IIF(EOF(), "T", "F"))
=FCLOSE(lnSeek)

USE IN cdx6334
STRTOFILE("complete=TRUE" + CHR(13) + CHR(10) + ;
    "rows_scanned_per_tag=" + ALLTRIM(STR(lnRows, 10, 0)) + CHR(13) + CHR(10), ;
    "environment.txt", 1)
RETURN
