# Name review: renames where Codex replaces one PDB name by another, or a PDB name by a non-PDB one (2026-12-14)

`tools/plan.py` flags every renamed address whose old spellings include a PDB name different from the new one. Each was read against the
PDB name sets, the tracker's RTTI column and, where two PDB names compete for two neighbouring bodies, the bodies themselves.

## Accepted (the group rows carry them)
| Address | Old -> new | Evidence |
|---|---|---|
| 0x00AED140 / 0x00AED1E0 | landed code bound `ClearAllDecals` at 0x00AED140 and `ClearAllParticles` at 0x00AED1E0; Codex swaps them | **HEAD's code spellings were crossed** (the catalog names were already right). Retail 0x00AED140 tests and sets flag bit 0x08 of the emitter byte, 0x00AED1E0 bit 0x10. Ego_r `ClearAllParticles` (ego_r.exe 0x00AB2700) uses bit 0x08 and `ClearAllDecals` (0x00AB2790) bit 0x10; same instruction sequence otherwise. The Ego_r object order (ClearAllParticles idx 13, ClearAllDecals idx 16) equals the retail address order. |
| 0x00447A20, 0x00447AB0, 0x00447AD0, 0x00447AF0, 0x00447B10, 0x00447B30, 0x00447B50, 0x00447B70, 0x00447B90 | `??_GCInputTypeBase` -> `??_GCInputType<Keyboard / Mouse / XboxPad ...>Event` | the tracker's RTTI column names the derived class at each slot (status `rtti_conflict` at HEAD); each new name is in FableWin or Ego_d |
| 0x00550820, 0x005508B0, 0x0070FE30 | `??_GCIVCountedPointeeBase` -> `??_GC3DAnimationStateBase` / `C3DAnimationState` / `C3DAnimationStateAlpha` | RTTI column, as above |
| 0x00A3A360 | `??_GCBankStateBlock` -> `??_GCWADBankStateBlock` | RTTI column |
| 0x009E6530 | `??MCCharString@@QBE_NABV0@@Z` (FableWin only) -> `?FastCompare@CCharString@@QBE_NABV1@@Z` (Ego_r + FableWin) | the release build has only `FastCompare` as a function (operator< is its inline caller); a landed binder (0x00CBB4D0) already uses it |
| 0x00CBD510 | `??1?$CLevelScriptBase@...`, stand-ins -> `??1CScriptBase@@UAE@XZ` | the base destructor the derived ones fold onto; both PDBs; README_CLAUDE "existing CScriptBase identity at 00cbd510" |
| 0x006C5920 | `RemoveDeed` -> `RemoveDeedStillSearchingForWitnesses` | landed with g01 (`RemoveDeed` is 0x006C59E0) |

## One address, one name
- 0x0099A300: units propose `??1CAFile@@UAE@XZ` (FableWin only) and `??1CBaseClassNonCopyable@@MAE@XZ` (Ego_r + FableWin, already the row's
  own symbol and four landed binders' spelling). The address keeps **`??1CBaseClassNonCopyable@@MAE@XZ`**; a unit that binds `??1CAFile`
  there is not applied (a folded body has one name in the table).

## Held (rows not applied, `NOT_APPLIED.tsv` reason NAME_REVIEW)
| Address | Why |
|---|---|
| 0x004046B0 | `??1?$list@VCStringParserCommentBoundaries...` (FableWin) would become `??1?$_List_base@...` (no PDB): a PDB name is never replaced by a non-PDB one |
| 0x00448450 | `??$iter_swap@...` (FableWin) -> `??$swap@...` (no PDB): same rule |
| 0x00AF5090, 0x00AF5330 | `ClearParticle` / `DeleteParticle` with the PDB's iterator spelling -> an STLport iterator spelling in no PDB: same rule |
| 0x00C34320 | `??0CEnginePrimitiveOcclusionManager@@QAE@XZ` (both PDBs) -> `??0CQuadHolder@@QAE@XZ` (no PDB): same rule |
| 0x00448380, 0x00655180 | one PDB template instance replaced by another PDB instance of the same template on a folded body (`pair<...>::operator=`, `CIntelligentPointer<...>::operator=`): needs a ruling on which instance names the address (split_pdb_multi), not a respell |

## Anonymous-namespace names
A `?A0x<hash>` symbol read from an object compiled in scratch carries the hash of the scratch directory. Every table line, self_symbols line
and `// Leaf:` line a group writes uses retail's hash, taken from a PDB spelling of the same name or from the single existing table spelling
at the address (`data/anon_map.tsv`); a row whose anonymous name has no such source is not applied (ANON_HASH).
