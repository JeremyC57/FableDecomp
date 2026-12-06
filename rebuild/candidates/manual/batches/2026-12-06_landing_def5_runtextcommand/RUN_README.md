# runs/runtextcommand (agent DEF, 2026-12-06): 0x009EC710 respelt to CConsole::RunTextCommand (NAME_FIXES_QUEUE PRIORITY def3)

land_scripted run dir, 1 row, port_onto_header. Worktree 3006a707b0 for compiles.
- **Row:** HEAD defined `?RunTextCommand@CConsole_Retail@@QAEXABVCCharString@@@Z` on row-local CConsole_Retail / CBaseClassLine /
  CStringParser / CParsedItem / CCharString models. rows/009ec710.cpp defines `?RunTextCommand@CConsole@@QAEXABVCCharString@@@Z` on:
  engine/CConsole.h (_STRINGBINDINGS declares it; new `_RUNCOMMANDLINE`: private RunCommandLine 0x009EB430, both PDBs),
  engine/CConsoleCommandLine.h (new `_SETSTRING`: the private SetString / Reset of both PDBs as inline bodies, CConsole a friend; retail
  expands both), engine/CStringParser.h (retail class; new `_ISINQUOTES`: FableWin.pdb 0x030573E0 ?IsInQuotes@CStringParser@@QAE_NXZ,
  ONE PDB, inline), engine/CParsedItem.h (retail class), fable_string.h (retail CCharString). The three edited headers ship in headers/
  (HEADERS.txt); all three opt-ins are add-only (hdrcheck2: default and every existing macro =same).
- **pk:** the gained inline Reset copy reads EQ at 0x009EA4F0 (the landed ?Reset@CConsoleCommandLine@@AAEXXZ row: same name),
  GetLength EQ at 0x00403A00, IsInQuotes / SetString / CParsedItem ctor-dtor NOADDR (leafref n, reach n); the ~list NEQ at 0x004046B0
  (reach n) is in HEAD's object too.
- **Table:** no change. The one line this row witnesses (`?RunCommandLine@CConsole@@AAEXXZ` 0x009EB430) is reproduced; every other
  callee is bound; the two literals ("" 0x0122D70E, ";" 0x0123542C) are string COMDATs, as in HEAD.
- **Binders:** RunScript 0x009EC890's table line already binds the new spelling.
- **Test:** tests/009ec710_test.cpp = HEAD's behaviour test with SetString / IsInQuotes (PassPattern kept).
- **Catalog:** unchanged. **Tracker:** split_fixable -> agree_pdb.
- **.drectve:** head and new equal (evidence/drectve_*.txt).
