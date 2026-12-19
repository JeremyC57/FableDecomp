# LF4_PICKANY_1: CTCRegionDisplay::IsDrawing and CFadeInFadeOutBase::IsOpen take their PDB spellings as pick-any homes

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_PICKANY_1.tsv`, `logs/edits.patch`). Built at 13a2acfcc4. Gated at 13a2acfcc4: `KIT_LF4_PICKANY_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00639B70 `?IsDrawing@CTCRegionDisplay@@QBE_NXZ` (was `?IsDrawing@CTCRegionDisplay@@QBEJXZ`), 0x0048DA30 `?IsOpen@CFadeInFadeOutBase@@QBE_NXZ` (was `?IsOpen@CFadeInFadeOutBase_Methods@@QAEJXZ`).

**Headers.** None changed. Each row emits a body the shared header (or, for IsCore, the landed IsOptional row's scoped-rename view of engine/CTCQuestCard.h) already has.

**Rule 3 pilot homes 10-15 of 20** (coordinator allotment, 2026-12-19): this kit uses 2 of them (10-11). Each home changes from a strong definition to pick-any selection with the anonymous-namespace address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", the r16 / 0x008C3510 form, as LF2_CRATE_1 0x00660848 and LF4_BOASTUI_1).
**Copies (comdat_cmp on the kit objects against the link-probe objects; all IDENTICAL: selection 2, bytes, relocation names).** IsDrawing: 0x00639E40. IsOpen: 0x0082B7E0. No other definer of these spellings in the link probe (55,636 objects).
**Retail references.** Only direct calls (rel32); a 4-byte absolute search of Fable.exe finds no address reference to any of the two homes.
**Old views.** Both rows dropped their made-up `long` result views. Dropped from this kit at build (respell_batch LEFT): 0x007660C0 / 0x00766050 (OBJEQ_RENAME fails: the port also drops HEAD's row-local stand-in GetSubDef body) and 0x00702280 (header policy: its card-def view is local while engine/CQuestCardDef.h exists).
**Tests.** Both rows keep their HEAD tests.

**Link items cleared (2).** the two rows now define the spellings their callers bind (group 2 wrong bindings W_nonrow_copy_pickany): 0x00639B70, 0x0048DA30.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00639b70 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCRegionDisplay::IsDrawing and CFadeInFadeOutBase::IsOpen take their PDB spellings as pick-any homes, 2 rows, 1 tracker moves (LF4 kit LF4_PICKANY_1)`
- Body: `Link-first group 2: 0x00639B70 and 0x0048DA30 defined made-up long-result views, so their callers bound pick-any copies in 0x00639E40 / 0x0082B7E0. Each now emits its Ego_r/FableWin spelling from the shared header as a pick-any home (scaffolding helper; rule 3 pilot homes 10-11 of 20); both caller copies are comdat_cmp IDENTICAL. Built at 13a2acfcc4: 1 moves expected (split_fixable -> agree_pdb).`
