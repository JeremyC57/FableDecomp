# auth11 kit a11_e7b60: the 0x006E7B60 CScriptGameResourceObjectMovieBase ctor moves to the header body as a pick-any COMDAT (HP4 form)

Owner-only kit (no new row). It is the home fix that a11_d9c680 and a11_ddd430 need: both emit a pick-any copy of
`??0CScriptGameResourceObjectMovieBase@@QAE@XZ`, and HEAD's 0x006E7B60 defines that symbol strongly (NODUPLICATES), so they
stopped at gate 6b (S2_SUBDEF-4). Gated on origin/FullDecomp bfb99fba78: `KIT_A11_E7B60_GATES_PASS` (`logs/land_check.log`).

## Owners changed
| address | change | bytes |
|---|---|---|
| 0x006E7B60 `??0CScriptGameResourceObjectMovieBase@@QAE@XZ` | local class model replaced by engine/CScriptGameResourceObjectMovieBase.h; the implicit ctor is emitted pick-any through a TU-local helper (`// Fidelity: scaffolding, not retail:` line, HP4-style header-port note). HEAD test kept, PASS. | 26 |
| 0x00CBF6DC `?GiveGameInfo@@YIXABV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z` | adds the header's existing `..._OUTOFLINE_CTOR` / `..._OUTOFLINE_DTOR` opt-ins, so the TU emits no MovieBase copy. Leaf unchanged; HEAD test kept, PASS. | 290 |

- 0x006E7B60: RELOCATION_MATCH. LEAFEQ v HEAD PASS: the same bytes and relocations; only the selection changes (nodup -> any).
- pk_all: every addressed copy EQ: ??1MovieBase 66, ??_G 87, ??_H, ??_I, ??0GROBase, ??_GGROBase and the CCountedPointer dtor.
  HEAD's object had `??_GCScriptGameResourceObjectMovieBase` as a 30-byte NEQ copy (HEAD debt), and this kit removes it.
- The ctor COMDAT is comdat_cmp IDENTICAL to the copies the D9C680 and DDD430 pass-32 texts emit, and to 224 landed includers'.

## Why the member-array form, not HP4's placement form or `new T[2]`
Three forms were tried. Only the third gives retail's body:
1. HP4's `#pragma inline_depth(0)` + `new (where) T`: DIFFER (26 v 26). The implicit ctor's own body is compiled at depth 0, so it
   calls the CCountedPointer ctor instead of zeroing +8 / +C inline.
2. Array `new (where) T[2]`: RELOCATION_MATCH and ??0 IDENTICAL, but the vtable's slot 0 becomes the vector deleting dtor `??_E`
   (217 B), NEQ against 0x006E7BD0.
3. `struct MovieBasePair { CScriptGameResourceObjectMovieBase Movies[2]; }` + `new (where) MovieBasePair`: VC7.1 builds the member
   array through the eh vector constructor iterator with `&??0`. That forces an out-of-line ctor compiled at normal inline depth, and
   the vtable keeps `??_G`. This form is what the kit uses.
Note to main: earlier I described this as the "array-new" form. The final text is form 3 (a member array), not `new T[2]`.

## Why 0x00CBF6DC is in the kit
- The first gate run stopped at 6b. GiveGameInfo (a `#pragma optimize("s", on)` / `("y", off)` TU) emits its own
  implicit ctor copy in the size form (`and [esi+8],0`). The leaf references that copy, it is comdat_cmp DIFFERENT, and with both
  sides pick-any that would be a silent copy.
- Retail calls 0x006E7B60 / 0x006E7B80 out of line from this body (its header's Callees line, and the leaf's relocations).
- So the header's existing out-of-line opt-ins are the faithful spelling: the TU declares the pair and emits no copy.
- With that change the leaf is still RELOCATION_MATCH (LEAFEQ PASS, 20 relocations) and the test passes.
- Its NEQ copies 0x00CBE09A (28) and 0x0040F110 (15) are HEAD's, unchanged.
- Measured but not used: moving the pragmas after the includes and adding an end-of-TU `#pragma optimize("", on)` would also clear
  those two. I kept the change minimal.

## Listed, not stopping
- 23 landed objects outside the kit carry a pre-existing DIFFERENT pick-any copy of the ctor. None is referenced (OUTSIDE_COPIES.txt
  in the gate output), and the gate lists them as HEAD's.
- No-home gained: the helper's own `??0MovieBasePair` and `??1CScriptGameResourceObjectBase` (11 B). Both are unbooked and
  unreached.

## Landing
- Queue subject: `land: 0x006E7B60 CScriptGameResourceObjectMovieBase ctor on the shared header as a pick-any COMDAT, GiveGameInfo calls it out of line (auth11 kit a11_e7b60)`
- Body: `Owner port (HP4 form) of 0x006E7B60 ??0CScriptGameResourceObjectMovieBase@@QAE@XZ: the local class model is replaced by engine/CScriptGameResourceObjectMovieBase.h and the implicit ctor is emitted pick-any by a TU-local member-array helper (Fidelity: scaffolding), RELOCATION_MATCH, LEAFEQ PASS, every addressed copy EQ (HEAD's NEQ ??_G copy gone). 0x00CBF6DC GiveGameInfo takes the header's OUTOFLINE_CTOR / OUTOFLINE_DTOR opt-ins, as retail calls 0x006E7B60 / 0x006E7B80 there, so its size-mode copy is gone; leaf unchanged. Unblocks the D9C680 / DDD430 rows (S2_SUBDEF-4).`
