# run ccsim (agent DEF72, 2026-12-09): CCountedPointer<CScriptInfoManager> DeleteData 0x004A9B70 (self `@OnDie@4`, F-DEF71-1), Reset 0x004AB370 and ~CScriptInfoManager 0x00CB5B90 (self `??1CActiveEntity`)

HAND_TABLE_CHANGES is empty. **One header change** (add-only opt-in + one pinned assert). **One descriptive_names removal** (DESCRIPTIVE_NAMES.tsv: line 00cb5b90).
relabel.tsv: 3 lines. 4 tracker moves. No T3 pull, no catalog-flag or test change. Base wt_T1B2 at 0f5fed3ff6.
HEADERS/ grades through the plain overlay (no GRADE_OVERLAY needed).
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line; 00cb5b90's only claim line is a `done` one of 2026-11-20): 004a9b70 004ab370 00cb5b90.

| row | self old -> new | form |
|---|---|---|
| 0x004A9B70 | `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCScriptInfoManager@@@@SIXPAX@Z` | explicit instantiation of the header DeleteData on engine/CScriptInfoManager.h |
| 0x004AB370 | `?Reset@CCountedPointer_004a9b70@@QAEXPAX@Z` -> `?Reset@?$CCountedPointer@VCScriptInfoManager@@@@QAEXPAVCScriptInfoManager@@@Z` | explicit instantiation of the header Reset, `_DELETEDATA_DECL_ONLY` |
| 0x00CB5B90 | `??1CActiveEntity@@QAE@XZ` -> `??1CScriptInfoManager@@QAE@XZ` | full header port: engine/CScriptInfoManager.h (class, members), engine/CCodeSectionManager.h + engine/CTBaseSingleton.h (`CCodeSectionManager::Get()`, Reset out of line through the existing `FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE`) |

0x00CB5B90 was not in the brief: it is the deleter's callee and carried a catalog-label class name (CActiveEntity) with a `style` descriptive line saying
the name is in no PDB. It is: the row is the destructor of the class whose counted pointer deletes through 0x004A9B70. It is an A row and rides with the family.
Its whole made-up model went with the port: `CParticleMorphManager` / `CParticleMorphManagerPointer` / `g_pParticleMorphManager` / `RemoveMorph` were stand-ins
for CCodeSectionManager, its CTBaseSingleton PClass and the member at 0x009F03B0; `CMorphEntryVector` was `CVectorMap<CCharString, CScriptInfo, ..> Scripts`.

## Header (HEADERS/engine/CCodeSectionManager.h)
- **new macro `FABLE_RETAIL_CCODESECTIONMANAGER_REMOVESECTION`**: declares `void RemoveSection(CCharString name);` (0x009F03B0), +6 lines after UnloadSection.
- The size assert at the end is pinned: `FABLE_STATIC_ASSERT(sizeof(CCodeSectionManager)==0x2c)` -> `FABLE_STATIC_ASSERT_AT(29, ...)` (its old line), so the
  six added lines do not rename the assert typedef (my first ppid pass showed both includers DIFF for that reason only).
- ppid (logs/ppid.txt = evidence/PPID_includers.txt): the 2 landed includers (0x004B3A20, 0x004B5500) same; control 00cb5b90 DIFF, the other two same.

## Table (TABLE_CHANGES, 9 lines)
- delete `?Destroy_004a9b70@@YIXPAX@Z` -> 004a9b70 (witness 004ab370; only binder); add the DeleteData spelling (witness 004ab370).
- add `??1CScriptInfoManager@@QAE@XZ` -> 00cb5b90 (witness 004a9b70): its new self; no line existed at that target.
- delete the four made-up lines witnessed by 00cb5b90: `??0CParticleMorphManager@@QAE@XZ` -> 009f0320, `?RemoveMorph@CParticleMorphManager@@QAEXVCCharString@@@Z`
  -> 009f03b0, `?Reset@CParticleMorphManagerPointer@@QAEXPAUCParticleMorphManager@@@Z` -> 00413590, `?g_pParticleMorphManager@@3UCParticleMorphManagerPointer@@A`
  -> 013caa68. Census (grep over rebuild/src, rebuild/tests, rebuild/include): only this row and its own test name those identifiers. The row now
  references `??0CCodeSectionManager@@QAE@XZ`, `?Reset@?$CCountedPointer@VCCodeSectionManager@@@@QAEXPAVCCodeSectionManager@@@Z` and
  `?PClass@?$CTBaseSingleton@VCCodeSectionManager@@@@0V?$CCountedPointer@VCCodeSectionManager@@@@A`, all three already in the table.
- add `?RemoveSection@CCodeSectionManager@@QAEXVCCharString@@@Z` -> 009f03b0 (witness 00cb5b90).

## Evidence / inference
- The three new selves: Ego_r.pdb + FableWin.pdb S_PUB32. Proven. The Reset spelling is already bound at 0x004AB370 by CWorld::PostInit (CWorld +0x58 PScriptInfoManager).
- 0x00CB5B90 is ~CScriptInfoManager: (1) its only users are the deleter 0x004A9B70 and the scalar deleting destructor 0x004A83A0; (2) it matches byte for byte
  written on engine/CScriptInfoManager.h's members (Scripts +4, CodeSectionNames +0x14); (3) the PDBs have exactly this non-virtual destructor.
- **Inferred / descriptive:** the member name `RemoveSection` at 0x009F03B0. It is in neither PDB. I kept the landed self row's member name but on the
  global class (both PDBs have `??0CCodeSectionManager@@QAE@XZ`, global), so the new binding differs from that row's self
  `?RemoveSection@CCodeSectionManager@CodeSections@@QAEXVCCharString@@@Z` by the made-up namespace only (witness: 1 other_spelling pair, same witness).
  The self respell of 0x009F03B0 needs that row re-ported off its local tree models (NAME_FIXES / DEBT).
- Tests unchanged; the 00cb5b90 test still names the old stand-ins (self-contained model, as F-DEF70-14).
- The scalar deleting destructor 0x004A83A0 still calls 0x00CB5B90 through a made-up `Dtor_00cb5b90@T` (no table line): not touched (DEBT).

## Gates (evidence/)
- Non-strict: 3 x RELOCATION_MATCH PASS at head, new and after. Strict: head 3 x LEAF_MISMATCH; new and after 3 x RELOCATION_MATCH PASS.
- relsym after: 0 problems (HEAD 1). pk (worktree; main + run): 004a9b70 1 NOADDR, 004ab370 2 NOADDR; 00cb5b90 4 EQ, 11 EQ_AMBIG, 29 NOADDR and **1 NEQ that HEAD
  already has** (`?clear@?$vector@VCCharString@@...` at 0x00485FE8: head 1 NEQ, new 1 NEQ; not gained). No gained copy is NEQ; postsim 0 holds.
- purity genuine x3; passchk 0 bad; ppcheck 3 same; vtgate2 / vtmi OK; witness: 3 table lines + 3 leaves reproduced, 0 missing.
- land_check pre PASS, rest PASS (after the claim check).
- Tracker (main, fresh before, descriptive line 00cb5b90 removed): 004a9b70 split_unknown -> agree_pdb; 004ab370 split_fixable -> agree_pdb;
  00cb5b90 agree_descriptive -> agree_pdb; 009f0320 split_fixable -> agree_pdb (not a run row: its made-up binder line goes).
