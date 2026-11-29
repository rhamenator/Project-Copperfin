* Record VFP9's native resolution, rollback, and OF-clause observations.
LOCAL lcRoot, lnOut, lcOutcome, lcBeforeOrder, lcAfterOrder
LOCAL lnBeforeRecno, lnAfterRecno, lcErrorNo, lcErrorMessage, loError

lcRoot = SYS(5) + CURDIR()
SET DEFAULT TO (lcRoot)
SET SAFETY OFF
SET DELETED OFF
SET EXACT OFF
SET NEAR OFF

IF USED("Indexed")
    USE IN Indexed
ENDIF
USE cdx6334.dbf ALIAS Indexed IN 0
SELECT Indexed
SET ORDER TO TAG NAMEASC IN Indexed
GO 1772

lnOut = FCREATE("set-order.tsv")
IF lnOut < 0
    ERROR 1098
ENDIF
=FPUTS(lnOut, "case" + CHR(9) + "result" + CHR(9) + "before_order" + CHR(9) + ;
    "after_order" + CHR(9) + "before_recno" + CHR(9) + "after_recno" + CHR(9) + ;
    "error_no" + CHR(9) + "error_message")

lcBeforeOrder = ORDER("Indexed")
lnBeforeRecno = RECNO("Indexed")
lcOutcome = "SUCCESS"
lcErrorNo = ""
lcErrorMessage = ""
TRY
    SET ORDER TO TotallyMissing IN Indexed
CATCH TO loError
    lcOutcome = "ERROR"
    lcErrorNo = ALLTRIM(STR(loError.ErrorNo, 8, 0))
    lcErrorMessage = STRTRAN(STRTRAN(loError.Message, CHR(13), ""), CHR(10), " ")
ENDTRY
lcAfterOrder = ORDER("Indexed")
lnAfterRecno = RECNO("Indexed")
=FPUTS(lnOut, "bare-missing" + CHR(9) + lcOutcome + CHR(9) + lcBeforeOrder + CHR(9) + ;
    lcAfterOrder + CHR(9) + ALLTRIM(STR(lnBeforeRecno, 8, 0)) + CHR(9) + ;
    ALLTRIM(STR(lnAfterRecno, 8, 0)) + CHR(9) + lcErrorNo + CHR(9) + lcErrorMessage)

SET ORDER TO TAG NAMEASC IN Indexed
GO 1772
lcBeforeOrder = ORDER("Indexed")
lnBeforeRecno = RECNO("Indexed")
lcOutcome = "SUCCESS"
lcErrorNo = ""
lcErrorMessage = ""
TRY
    SET ORDER TO TAG TotallyMissing IN Indexed
CATCH TO loError
    lcOutcome = "ERROR"
    lcErrorNo = ALLTRIM(STR(loError.ErrorNo, 8, 0))
    lcErrorMessage = STRTRAN(STRTRAN(loError.Message, CHR(13), ""), CHR(10), " ")
ENDTRY
lcAfterOrder = ORDER("Indexed")
lnAfterRecno = RECNO("Indexed")
=FPUTS(lnOut, "tag-missing" + CHR(9) + lcOutcome + CHR(9) + lcBeforeOrder + CHR(9) + ;
    lcAfterOrder + CHR(9) + ALLTRIM(STR(lnBeforeRecno, 8, 0)) + CHR(9) + ;
    ALLTRIM(STR(lnAfterRecno, 8, 0)) + CHR(9) + lcErrorNo + CHR(9) + lcErrorMessage)

SET ORDER TO TAG NAMEASC IN Indexed
GO 1772
lcBeforeOrder = ORDER("Indexed")
lnBeforeRecno = RECNO("Indexed")
lcOutcome = "SUCCESS"
lcErrorNo = ""
lcErrorMessage = ""
TRY
    SET ORDER TO 7 IN Indexed
CATCH TO loError
    lcOutcome = "ERROR"
    lcErrorNo = ALLTRIM(STR(loError.ErrorNo, 8, 0))
    lcErrorMessage = STRTRAN(STRTRAN(loError.Message, CHR(13), ""), CHR(10), " ")
ENDTRY
lcAfterOrder = ORDER("Indexed")
lnAfterRecno = RECNO("Indexed")
=FPUTS(lnOut, "numeric-out-of-range" + CHR(9) + lcOutcome + CHR(9) + lcBeforeOrder + CHR(9) + ;
    lcAfterOrder + CHR(9) + ALLTRIM(STR(lnBeforeRecno, 8, 0)) + CHR(9) + ;
    ALLTRIM(STR(lnAfterRecno, 8, 0)) + CHR(9) + lcErrorNo + CHR(9) + lcErrorMessage)

lcBeforeOrder = ORDER("Indexed")
lnBeforeRecno = RECNO("Indexed")
lcOutcome = "SUCCESS"
lcErrorNo = ""
lcErrorMessage = ""
TRY
    SET ORDER TO TAG NAMEDESC OF cdx6334.cdx IN Indexed
CATCH TO loError
    lcOutcome = "ERROR"
    lcErrorNo = ALLTRIM(STR(loError.ErrorNo, 8, 0))
    lcErrorMessage = STRTRAN(STRTRAN(loError.Message, CHR(13), ""), CHR(10), " ")
ENDTRY
lcAfterOrder = ORDER("Indexed")
lnAfterRecno = RECNO("Indexed")
=FPUTS(lnOut, "same-cdx-of" + CHR(9) + lcOutcome + CHR(9) + lcBeforeOrder + CHR(9) + ;
    lcAfterOrder + CHR(9) + ALLTRIM(STR(lnBeforeRecno, 8, 0)) + CHR(9) + ;
    ALLTRIM(STR(lnAfterRecno, 8, 0)) + CHR(9) + lcErrorNo + CHR(9) + lcErrorMessage)
=FCLOSE(lnOut)

USE IN Indexed
RETURN
