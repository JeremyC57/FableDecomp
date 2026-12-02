# wfr3 landing (2026-12-02): closure pool C20, 1 binder row, 1 naming move

Hand-back: `pending/2026-12-01_wfr3_handback/C20/` (30 units: 1 ported, 8 header_lane, 21 held; VERDICTS one reason each). No rulings needed.

## Row

0x0046311F (u19): the binder's two copy calls take their PDB spellings (RENAME_MAP.tsv):
- `?Copy@SubVoices@@QAEXPBU1@@Z` -> `??4CSimVoice@@QAEAAV0@ABV0@@Z` (target 0x0046313E);
- `?Copy_00431ed0@CDefClassBase@@QAEXPBV1@@Z` -> `??4CParentDefClassBase@@QAEAAV0@ABV0@@Z` (target 0x00431ED0; the PDB pair is already tabled under 0x00471E17).

Gates: lander 1 landed; tracker exactly the 1 expected move; pk 0 NEQ; witness 1 of 1, control 1 of 1. Purity genuine.

## Moves

0x0046313E `CSimVoice::operator=` split_fixable -> agree_pdb (agree_pdb 32,995). 0x00431ED0 narrows 5 -> 4 spellings and stays split_fixable (binders 0x0045BDB6 / 0x004611A1 / ...). T3 nf303 line 695 closed; nf374 line 2775 stays open.

## Checker note

CSimVoice is modelled two ways: this row uses an opaque class with a made-up `_pad39[3]` that puts Entry at +0x3c; landed 0x00455E72 models `CSimVoice : CInitBaseClass` with Voices (natural alignment, same offset). No engine header serves CSimVoice yet; a shared engine/CSimVoice.h should settle the model (follow-up).
