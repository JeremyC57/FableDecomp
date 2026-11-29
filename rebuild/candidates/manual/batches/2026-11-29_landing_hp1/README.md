# Landing hp1 (2026-11-29): the R3 header ports and the 0x008D5AA0 missile unit (agent HP1)

Hand-back: `pending/2026-11-29_hp1_handback/` (NOTES, VERDICTS, RULINGS_NEEDED, NAME_FIXES, HEADERS.diff).

## Headers
- `engine/CQ_BanditCampBossBattleScript.h` and `engine/CQ_BreakSiegeScript.h`: three `#ifdef X` lines became
  `#if defined(X) || defined(X_FACTORY)`. The new opt-ins are HOSTAGE_GUARD / BANDIT_FORGER / SIEGE_LEADER `_FACTORY_PASS31`, which give
  the ctor + Alloc half of an opt-in.
- equiv_check: 0 of 57,409 landed rows differ; a planted control flagged 24 of 24 includers.

## Units (land_scripted; one batch dir each, `2026-11-29_landing_hp1_<unit>/`)
Each definer now compiles its shared header body as a pick-any COMDAT instead of a strong definition (GOTCHAS nf88). Every leaf is
raw-equal HEAD v new, with the same graded symbol and relocation pairs.

| Unit | Rows |
|---|---|
| r3_alloc_bandit | 0x00D014C0, 0x00D07340, 0x00D071F0, 0x00D08E50, 0x00D0C2C0, 0x00D1DCC0 (script Alloc rows, R2 header route) |
| r3_alloc_empty | 0x00EF1B70, 0x00EF1F90 |
| r3_box | 0x00434740, 0x0049C810 |
| r3_persist | 0x004AEF50, 0x00403EB0 |
| r3_string | 0x00411570 |
| r3_defclass | 0x0042D910, 0x00430370 |
| r3_scripthandle | 0x007E72A0, 0x00CD4450, 0x00EBF1E0, 0x00DF06A0 |
| missile | 0x008D5790 (the single ReleaseMissile owner, PDB `AAE` self) + 0x007BED40, 0x007BED50, 0x008D58D0, 0x008D5960, 0x008D61A0, 0x008D62B0 |

- Result: 26 rows landed, 0 held, 0 recheck failures. The missile table changes (2 delete, 3 add) applied with 0 misses.
- Missile catalog edits:
  - CompilerFlags `/O2 /Oy /W3 /Gr` on the 7 rows;
  - PassPatterns `007bed40_TEST PASS` / `007bed50_TEST PASS`;
  - HP1's tests installed for the 7 (land_scripted copies rows only);
  - relabels 0x007BED40 / 0x007BED50 to `NThingShot::CTCShotDefinitionBase::SetDecapitate` / `SetCanBeDeflected`, which are in Ego_r
    and FableWin.
- T3: the 19 header-port lines were retagged `c31p` and released with it, and they close. The binder lines released alongside them
  (nf294 0x00411570, nf303 0x00430370, nf303 / nf326 0x007E72A0) were restored, because the port does not answer them. The c31 line
  for 0x00F3D830 stays.

## Rulings (advisor, as the expert game reverse engineer; journal 2026-11-29)
1. HP1's three scaffolding forms (0x007E72A0 array ctor, 0x00430370 never-instantiated derived class, 0x008D5790
   explicit-instantiation argument) are accepted. 0x008D5790 grades its own leaf under LANDVERIFY_STRICT_LEAF=1.
2. The FACTORY line edits are accepted (add-only in effect).
3. The extra pick-any copies from the header classes are accepted on pk_all 0 NEQ.
4. T3 is handled as above.
5. The 3 remaining whole-set duplicates are queued for HP2. The 0x0042D9E0 AAE name fix is held for a second source.
6. The oracle bytes were cut from Fable.exe at landing.
7. Items 3 and 4 go to HP2.
