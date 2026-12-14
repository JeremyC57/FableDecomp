# Pass 33 rows kit g40: PDB respell of landed 0x00A86100 (vtgate2 blocker of held row 0x00A86B10) (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 5635ac8a16. Gated by `land_check.sh` (g16's script, unchanged) on a clean worktree at that
HEAD (log `logs/land_check.log`). In-place kit: no new row; one landed row changes (OWNERS.tsv). No script from the Codex package was run.

## Why
Held Codex pass 33 row 0x00A86B10 (the CPhysicsFacesSegmentLeaf constructor) emits the leaf vftable 0x0129DEA4. vtgate2 reads its slot 1
as `?Sizeof@CPhysicsFacesSegmentLeaf@@MBEJXZ` at 0x00A86100, where the landed row is the stand-in free function
`?CPhysicsFacesSegmentLeaf_Sizeof@@YIHPAUS@@@Z` over a row-local `struct S` (pass 33 RECONCILE: "vtgate2 BAD slot 1"). The PDB name is
Ego_r `?Sizeof@CPhysicsFacesSegmentLeaf@@MBEJXZ` (protected virtual), and RTTI puts it in slot 1 of the leaf vftable; the shared
engine/CPhysicsFacesSegmentLeaf.h already declares that slot. PDB spelling wins (names rule).

## What this kit does
- 0x00A86100 (replace source + test): the source is now on the shared header (`FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL` +
  `FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33`, whose inline `Sizeof` is the one 0x00A86B10 also emits). The row emits that body as a
  **pick-any** COMDAT through an anonymous-namespace helper (`Fidelity: scaffolding, not retail`) that calls it qualified (a protected
  virtual: taking its address names the vcall thunk `??_9`, not the function; measured). A strong definition here would give 0x00A86B10
  an LNK2005. Measured: selection 2, 13 B, body hash `fde5ca8834e8`, the same as in the Codex 0x00A86B10 object (`c32x/work/comdat.py`);
  the two objects link with 0 LNK2005 (`c32x/work/lnk.py`). `FABLE_RETAIL_FACE_LEAF_CTOR_PASS33` keeps the constructor declaration-only,
  so this object emits neither the constructor nor the vftable nor the CArray copy (no pk NEQ).
- The test links the row object (the grader's fallback link): HasChildren / GetNoFaces / GetPossibleCollisionSet / the destructor are
  fixtures, Sizeof is reached by a qualified call from a derived class, and 300 trials check `12 + 2 * capacity()` (odd trials grow the
  array so capacity exceeds size). The old test was a self-contained copy of the stand-in body.
- Tables: one self_symbols line (0x00A86100 had none); labels file `ghidra_out/labels_pass33_rows_g40_<day>.tsv`. The catalog Module,
  oracle name and manifest already read `CPhysicsFacesSegmentLeaf::Sizeof`. No reloc_bindings line names 0x00A86100.
- The file keeps its name (`CPhysicsFacesSegmentLeaf_Sizeof_00a86100.*`).

0x00A86B10 itself is held in kit g49 (FINDINGS.tsv; its 0x00A86B30 probe still DIFFs), not in g41.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1: 0x00A86100 MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 0, NOADDR 2, NEQ 0 gained |
| vtgate2 | no vftable in the object |
| Owner link (7b) | new owner object: 0 LNK2005 lines; HEAD: 0; gained 0 |
| Tracker | 1 move == `EXPECTED_MOVES.tsv` (0x00A86100 rtti_identified -> agree_pdb) |
| Booking | nothing to drop (landed row) |

Last line of a passing run: `P33_G40_GATES_PASS`.
