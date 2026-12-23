# C_SCRIPTDTOR_1: script classes no longer declare a destructor that retail's class does not have (trial kit, 79 rows)

Account C kit (builder CB3), from plan C1 (group SCRIPTDTOR) and plan C2 (group G1), which name the same edit. 79 rows, no shared header, compiler flag or function name changes. Built with `respell_batch.py prep / build`
(`--model` for the row list, `--hand` for the destructor names). Built at 2d7aae4a1f, gated at bba204a414. It needs no other open kit.

## 1. What changes, and why

**Problem.** Each of these rows creates an entity of a quest script and holds a short local class for it, with the line `virtual ~X();`. Retail's class has no destructor of its own: the compiler made it, and it does the same as the
destructor of the base class `CEntityScriptBase` (0x00F35B40). Because of the extra line the row's own copy of the deleting destructor called `X::~X`, a function that has no landed row and no address in retail.
VC7.1 marks that copy as pick-any, so a link could have taken it in place of the right one.

**Edit.** That one line is deleted in each row (`virtual ~X();`), nothing else. The compiler then makes the destructor itself.

**Effect, measured on the objects before and after** (every section except debug data compared):

| Rows | What changed in the object |
|---|---|
| 77 | only the copy of the deleting destructor: it now calls `CEntityScriptBase::~CEntityScriptBase` (0x00F35B40); bytes the same |
| 2 (0x00D9EA80, 0x00D9EB20, class `CMC_MinionGuard`) | only the copy of the deleting destructor: the class has members to release, so the copy now holds the destructor's body, as the landed 0x00D9FFA0 does |

The row's own function did not change in any of the 79.

## 2. Evidence
- Both PDBs (Ego_r and FableWin) mark these destructors as made by the compiler (plan C2, `REPORT.md`, "What decides"). In retail the deleting destructor in the class table of such a class calls 0x00F35B40.
- Class tables: gate step 6 was run on every row before the kit was closed (RS1 `tools/step6.sh`): 79 of 79 OK, the slot of the deleting destructor included.
- Plan C1 compared the changed copies with their landed rows and with Fable.exe: all equal.
- `NOHOME_BOOK.tsv`, one line: `??_GCMC_MinionGuard@CQ_MinionCampScript@NScript@@UAEPAXI@Z` = `addr:00d9ffa0`, for the copies in 0x00D9EA80 and 0x00D9EB20. Their bytes change (30 to 40 bytes), and gate step 5 then asks for the
  address of the name. The first full gate stopped there. With the line step 5 compares the copy of 0x00D9EA80, which the row's class table reaches, with Fable.exe at 0x00D9FFA0 and grades it EQ.
- Why the landed row gives no address by itself: 0x00D9FFA0 has its true name already (its leaf is this very name). But step 5 looks names up in `reloc_bindings.tsv`, `self_symbols.tsv` and `nohome_copies.tsv`, and the name stands in none
  of them: the row has no line in `self_symbols.tsv`, as 25,440 of the 58,959 landed rows have none. So no later name kit is needed for it.
- Behaviour tests: `logs/kit_tests.log`, 79 rows, 0 not PASS.

## 3. Counts by list entry
- Plan C1, SCRIPTDTOR: **79 of 1,073** copies closed.
- Plan C2, G1 (one entry per class): **45 of 541** entries closed, 3 more half (the second pair of rows of `CGuildmaster_HS`, `CHeroThunder` and `CNostro` is in the next kit). The two `CMC_MinionGuard` rows are in C1's list only.

## 4. Left out, and not checked
- **0x00CE6CB0 is not in this kit.** It has the same edit, but gate step 6 refuses it: its local `CGameflowScript` declares one placeholder function `v00`, so slot 0 of its class table (0x012C3FA4)
  names `v00` where retail has the deleting destructor 0x00CEF9A0, and the table ends there while retail's goes on with 0x00CE75B0. It needs the real virtual functions first (`LEFT.tsv`).
- The other 994 rows of the group follow; 908 of them also get RS1's class table edit and go in one kit with it.
- These 79 rows still keep a local class where a shared header may exist; this kit does not judge that.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 79 script rows no longer declare a destructor that retail's class does not have (C_SCRIPTDTOR_1)`
- Body: `Name-risk work, account C, plans C1 (SCRIPTDTOR) and C2 (G1). The local script classes declared "virtual ~X();", so the rows' copies of the deleting destructor called a function that exists nowhere. Both PDBs mark the destructor as made by the compiler. With the line deleted 77 copies call CEntityScriptBase::~CEntityScriptBase (0x00F35B40) and 2 hold the body of the landed 0x00D9FFA0. No own function changes, tests 79 of 79, class tables 79 of 79.`
