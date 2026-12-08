# runs/fist (T1B10): the three CV_FisticuffsClubScript selves the b1 caller 0x00E83D50 binds, 3 rows

Both PDB name sets (Ego_r.pdb, FableWin.pdb; Ego_d carves none of them) name these members in namespace NScript, in the same order as retail:
| retail | Ego_r.pdb | FableWin.pdb | landed self (HEAD) | new self |
|---|---|---|---|---|
| 0x00E848E0 | 0x00EE2F10 | 0x039F3FD0 | `?GetFighterName@CV_FisticuffsClubScript@@QAE?AVCCharString@@XZ` | `?GetFighterName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ` |
| 0x00E84980 | 0x00EE2FF0 | 0x039F41B0 | `?GetChampionName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ` (descriptive) | `?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ` |
| 0x00E84A20 | 0x00EE3260 | 0x039F4390 | `?IsKnotholeGladeNotAPunchClub@CV_FisticuffsClubScript@@QAE_NXZ` | `?IsKnotholeGladeNotAPunchClub@CV_FisticuffsClubScript@NScript@@QAE_NXZ` |

GetLeaderName: in both PDB orders it directly follows GetFighterName (Ego_r: SetFightCount, GetFighterName, GetLeaderName,
KeepVariablesUpToDate, IsKnotholeGladeNotAPunchClub), as 0x00E84980 follows 0x00E848E0; both are same-size region switches returning a
CCharString definition name, and the class header (engine/NScript_CV_FisticuffsClubScript.h) declares exactly these two no-argument
CCharString members. GetChampionName is in no PDB set.

## Changes
- All three rows move from row-local class models onto the shared engine/NScript_CV_FisticuffsClubScript.h (existing opt-ins only:
  FABLE_RETAIL_NSCRIPT / CLEVELSCRIPTBASE / BASE_OBJECT / CCHARSTRING / DEF_CLASS_BASE / CDEFSTRINGTABLE); the switch cases use the header's
  REGION_* enumerators. Same bytes. Strict grade: HEADER_POLICY (HEAD) -> RELOCATION_MATCH.
- `// Leaf:` lines are the full PDB spellings. 0x00E84980's header comment is rewritten with the name evidence.
- tests/00e84980_test.cpp: the comment names GetLeaderName (pass pattern unchanged). The other two tests are unchanged.
- relabel.tsv: 3 lines (class NScript::CV_FisticuffsClubScript; 0x00E84980 name GetLeaderName).
- DESCRIPTIVE_REMOVES.tsv: descriptive_names.tsv line 982 (0x00E84980 GetChampionName) is removed; the main repo's line 982 is that line.
- No header change, no `// Flags:` change, no T3 line.

## Table (TABLE_CHANGES.tsv): none
No reloc_bindings line names any of the three addresses (main and worktree checked): no landed binder exists yet. The first binder is b1
(0x00E83D50), whose vland adds the three NScript spellings; land fist first, then b1. 0 lines added / deleted / respelt by this run.

## Gates (evidence/)
- Grades: HEAD non-strict 3/3 RELOCATION_MATCH, HEAD strict 3 HEADER_POLICY; new non-strict 3/3 and new strict 3/3 RELOCATION_MATCH
  (0x00E84980 WARN STANDIN_LEAF until relabel.tsv applies).
- relsym: 3 objects, 0 problems.
- pk_all new v HEAD: one NOADDR in 0x00E848E0 / 0x00E84980 each (the inline helper `MakeString`, as in HEAD); no NEQ, no gained symbol.
- Tracker (worktree sandbox with relabel / SELF_SYMBOLS / rows / descriptive_names after): exactly the 3 moves of EXPECTED_MOVES.tsv.
- Witness stage (witness501s compile-only on the sandbox): 3 rows RELOCATION_MATCH, 0 rows with a missing pair, 0 add lines.
- lcrest (land_check pre after the claim check): PASS; orig/ equals HEAD and the main repo's current files.
- Test 00e84980 built and run on the host: `00e84980_TEST PASS`.

## Debt
- `MakeString` (rows 0x00E848E0 / 0x00E84980) is a pre-existing made-up inline helper name (NOADDR, inlined); left as landed.
- The landed file name of 0x00E84980 still reads `..._GetChampionName_00e84980.cpp`; rename at landing if the coordinator wishes.
