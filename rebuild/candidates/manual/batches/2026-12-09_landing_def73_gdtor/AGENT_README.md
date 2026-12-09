# run gdtor (agent DEF73, 2026-12-09): the two unreferenced scalar deleting destructors 0x004A8380 `??_GCAtmosProcess` and 0x004A83A0 `??_GCScriptInfoManager` (F-DEF72-7)

HAND_TABLE_CHANGES is empty. TABLE_CHANGES is empty. No header, test or catalog-flag change. relabel.tsv: 2 lines. 2 tracker moves. No T3 pull. Base wt_T1B2 at 67fc937ca2.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 004a8380 004a83a0.
**Both names are ONE-PDB names** (FableWin.pdb S_PUB32 only; Ego_r.pdb and Ego_d's carved set do not hold them): used as proven, no descriptive line (owner 2026-11-30).

| row | leaf old -> new self | form |
|---|---|---|
| 0x004A8380 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` -> `??_GCAtmosProcess@@QAEPAXI@Z` | `delete` of engine/CAtmosProcess.h's class in a `Kill_004a8380` helper (the landed 0x00C135B0 / 0x00C13590 form) |
| 0x004A83A0 | `?VecDel@T@@QAEPAXI@Z` -> `??_GCScriptInfoManager@@QAEPAXI@Z` | the same on engine/CScriptInfoManager.h, `Kill_004a83a0` |

Neither row had a self_symbols line: SELF_SYMBOLS.tsv inserts both (RN70-2 form). RESULTS `old` is the HEAD leaf / object symbol.
The stand-in callee spellings (`CLandscapeBackgroundPatch_dtor_006b1550`, `?Dtor_00cb5b90@T@@QAEXXZ`) had no table line; the rows now bind `??1CAtmosProcess@@QAE@XZ` -> 006b1550 and
`??1CScriptInfoManager@@QAE@XZ` -> 00cb5b90, both already in the table (witnesses 004a9b50, 004a9b70). relabel: 004a8380 `_global` -> CAtmosProcess, 004a83a0 CActiveEntity -> CScriptInfoManager.

## Evidence (evidence/SYMEQ.txt)
- Name: FableWin.pdb publics hold both, adjacent and in retail's order (0002:3978832 Atmos, 0002:3978896 ScriptInfoManager; retail 0x004A8380, 0x004A83A0).
- Class: each body is `call <dtor> ; test byte [esp+8],1 ; je ; push esi ; call operator delete`, and the dtor is the landed ~CAtmosProcess 0x006B1550 / ~CScriptInfoManager
  0x00CB5B90 (both PDBs). No retail E8/E9 or absolute reference to either address: unreferenced COMDATs.
- New address for a symbol that had none (DEF71's rule): census over the 1148 landed sources that mention either class (census2.py, catalog flags, 0 compile failures): only
  0x004A9B50 and 0x004A9B70 (both A rows, run ccatm / ccsim) emit a copy; cmpsym of each copy v retail: 30 bytes, 2 relocs, EQ. No B row emits either symbol.
- Inferred: nothing beyond "no other class's deleting destructor is folded onto these addresses" (each has its own destructor callee).
- Tests unchanged (self-contained models, as F-DEF70-14): not shipped.

## Gates (evidence/)
- Non-strict and strict: 2 x RELOCATION_MATCH PASS new and after (head: RELOCATION_MATCH with STANDIN_LEAF / RELOC_NAME warnings; strict head warns SHARED_HEADER_AVAILABLE on 004a8380).
- relsym 0 problems new and after (HEAD 2: the stand-in callees). pk (worktree; main + run): 1 NOADDR per row (the Kill helper), 0 NEQ. postsim 0 holds; purity genuine x2;
  passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; witness 0 missing, 0 other-spelling.
- land_check pre PASS, rest PASS (after the claim check). Tracker (main, fresh before): 004a8380 standin -> agree_pdb, 004a83a0 standin -> agree_pdb.
