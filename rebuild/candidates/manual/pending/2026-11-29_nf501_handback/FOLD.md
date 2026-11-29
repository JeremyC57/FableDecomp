# NF501 FOLD: 0x00A01C10 `~CBaseIntelligentPointer` as the R498-5 fold pilot

Status: **both PDB-named bodies grade equal at 0x00A01C10: fold accepted by the R498-5 test** (ruling R501-3 asks the coordinator to land
the fold list and its tracker patch).

## The split
0x00A01C10 was `split_pdb_multi` with 14 spellings (tracker baseline after the HP6 landing). Two are PDB names:
| Spelling | PDB sets | Binder |
|---|---|---|
| `??1CBaseIntelligentPointer@@UAE@XZ` | Ego_r + FableWin | the row's own Leaf; 0x00692F30, 0x008FD2CA, 0x008FD544, 0x008FD769 |
| `??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ` | FableWin only (Ego_d: none) | 0x00652FA4 (NPlayerGui::CDrawQuickAccessIcons::Draw) |
The other 12 are stand-ins (`CMember_00a01c10`, `CValue_00a01c10`, `MazePointerBase`, `BaseIntelligentPointer`, ...), not part of the fold.
FableWin (the debug build, no folding) has 35 `??1?$CIntelligentPointer@` instances, each at its own address; Ego_r (release) has 0. One
name per build set, so this is not a cross-build rename of one function: it is a template's destructor whose release body equals its base's.

## What was compiled (tools/witness501.py `grade_src`, VC7.1 13.10.3077 /O2 /Oy /W3, against the retail catalog bytes of 0x00A01C10)
| Body | Source | Grade | Bytes | Relocations (symbol -> retail target, addend subtracted) |
|---|---|---|---|---|
| A `~CBaseIntelligentPointer` | the landed row (HEAD, unchanged) | RELOCATION_MATCH (also under LANDVERIFY_STRICT_LEAF=1) | 52, sha1 ef92c7637412 | `??_7CBaseIntelligentPointer@@6B@` -> 0x0129C95C; `??3@YAXPAX@Z` -> 0x00BFE9BC |
| B `~CIntelligentPointer<CParticleEmitter>` | fold/src/F2_inline_base.cpp (the row's base model with its destructor inline; template with its own empty virtual destructor, explicit instantiation) | RELOCATION_MATCH (also strict leaf) | 52, sha1 ef92c7637412 | the same two, same targets |
| B' (base destructor out of line in the TU) | fold/src/F2_outofline_base.cpp | DIFFER(11v52) | 11 | `??_7?$CIntelligentPointer<..>` store, then `jmp ??1CBaseIntelligentPointer` |
| B'' (implicit destructor, no declaration) | fold/src/F2_implicit.cpp | no out-of-line `??1` emitted (inlined into `??_G`; the grader fell back to the largest function, DIFFER 72v52): not a test | | |

A and B are the same bytes with the same relocation symbols and the same retail targets: VC7.1 drops the template's dead vptr store when the
base destructor is visible, so the template's COMDAT is identical to the base's, which is what the linker folds. The vptr the retail body
stores is the BASE vftable 0x0129C95C (rtti-vtables-full: `CBaseIntelligentPointer` 0x0129C95C slot 0 = 0x00A01C50), not
`CIntelligentPointer<CParticleEmitter>`'s own vftable 0x0125A26C, so relocation masking does not hide a different vftable.

Retail cross-check (no name source, a binding check): the class `CIntelligentPointer<NParticleEngine::CParticleEmitter>` has its own
vftable 0x0125A26C (rtti-vtables-full) whose slot 0, the deleting destructor 0x006548A5, calls 0x00A01C10 as its first call with no vptr
store before it: the retail `??_G` of the template binds its `??1` at 0x00A01C10, i.e. the folded body. B' (11 bytes, its own vptr store)
is not what retail runs.

## Tracker patch and compare (tracker/)
- `fold_list.tsv` (proposed `rebuild/oracles/fold_list.tsv`): one line, `00a01c10  kept ??1CBaseIntelligentPointer@@UAE@XZ  folded
  ??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ  evidence`.
- `naming_status_fold_repo.patch` (unified diff against the working tree's `tools/decomp_pipeline/naming_status.py`; `naming_status_fold.patch`
  is the same two hunks against the git-free copy `ns501.py`; rerun: `tracker/run_trk_fold.sh`):
  read the fold list; per address, a folded spelling counts as the kept one (as `??_E` counts as `??_G`).
- Compare (work/trkcmp_fold.txt, baseline = working tree after HP6): **1 move, 0x00A01C10 split_pdb_multi -> split_fixable (T1, fix
  `other`, PDB spelling `??1CBaseIntelligentPointer@@UAE@XZ`, 13 spellings)**; nothing else moves. Control: the patched tracker with no fold
  list equals the baseline (0 moves, work/trkcmp_foldctl.txt).
- What it unblocks: 0x00A01C10 is now a T1 binder target: its 12 stand-in spellings are caller respells (12 binder rows), and the 48
  constructor-adjacent deleting destructors whose retail callee is 0x00A01C10 (NF500 F500-1, the implicit-destructor vtunit route) get an
  agree-able callee once those respells land. The fold itself closes nothing (the address stays open until the binders are respelled).
