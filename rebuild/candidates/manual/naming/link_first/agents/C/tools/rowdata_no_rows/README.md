# kit/rowdata.py: a header-only kit has no rows

Step 4d of the gate (new since d017618a07) stops every kit whose rows.txt is empty: `main()` ends with `return 1 if bad or unread or none or not n+lib`. EXTRA_RULES ("Header-only kits") asks for such kits. Step 4c passes them.
The patch lets the step pass only if rows.txt is there and empty. Everything else stays as it was.
Tried (HEAD / with patch, exit code): empty rows.txt 1 / 0; a row without an object 1 / 1; no rows.txt 1 / 1. Not tried: a full gate with the patch.
First kits that need it: C_CREATUREMODEHDR_1, C_SCRIPTHDR_1.
