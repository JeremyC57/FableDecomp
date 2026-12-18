# Kit P1_HTHIN_1: owner rule 3 home change, in-place form, 3 homes become Option S thin rows of the copy row that now defines the body inline, 3 strong duplicates cleared, 0 tracker moves

Gated at f164ee5f52: `KIT_P1_HTHIN_1_GATES_PASS`, 127 s (`logs/gate_P1_HTHIN_1.log`). Built by pipeline5 `pl_decl.sh` with an HTHIN.tsv (new `pl_hthin.py` edit step; respell_batch `build --decl --hthin`).

**Form.** The owner described the header-body form of rule 3 (the body moves to the class header as an opt-in and the home becomes an Option S thin row, as for 0x004FB310). This kit is the in-place equivalent the 20-home pilot tested (coordinator ruling 2026-12-18): the body stays in the copy row's own source, marked `inline`, so that row's TU emits it as a pick-any COMDAT, and the home becomes an Option S thin row of that copy row with no code of its own.

**Rows (6).** Homes made thin rows (OPTION_S.tsv, HTHIN.tsv):
- 0x00C1B1E0 CMapNodeAllocator::Release (`?Release@CMapNodeAllocator@@QAEXPAPAUPKCTRRedblackNode@@@Z`), thin row of 0x00C1B7D0 PKCTRRedblackMap::Remove.
- 0x00B3F5E0 CEngineMap::PeekMapNormal (`?PeekMapNormal@CEngineMap@@QBE?AVC3DVector@@JJ@Z`), thin row of 0x00B3FC40.
- 0x00B10360 NParticleEngine::CPSCEmitterGeneric::ChangeOrientation (`?ChangeOrientation@CPSCEmitterGeneric@NParticleEngine@@AAE?AVC3DVector@@ABV3@@Z`), thin row of 0x00B10B10.

Copy rows (their own strong copy becomes `inline`): 0x00C1B7D0, 0x00B3FC40, 0x00B10B10. No name changes: every spelling is the landed one.

**Symbols cleared: 3** (gate step 7b owner link: HEAD owner objects LNK2005/LNK1169 lines 4, kit owner objects 0; LNK2005 symbols or definers gained 0). The 4 HEAD lines are the 3 LNK2005 on Release, PeekMapNormal and ChangeOrientation plus the LNK1169 summary.

**Home change, owner rule 3 (2026-12-18), in-place form.** The owner described the header-body form (the body moves to the class header as an opt-in and the home becomes an Option S thin row); this kit uses the in-place equivalent the 20-home pilot tested: 3 homes become Option S thin rows (the 0x004FB310 form, OPTION_S.tsv) of a copy row whose own definition is now `inline`, and 3 copy rows mark their copy `inline` (or drop it for the class declaration). Per copy row: the leaf is leafeq-equal, the rest of the object is unchanged except that copy (strong to pick-any, or gone), pk_all gains no NEQ. The parent emits the symbol as a pick-any COMDAT, comdat_cmp IDENTICAL (selection aside) to the HEAD home's strong copy (HTHIN.tsv). Each thin home, compiled at its own path with its flags, has its leaf leafeq-equal, still defines every other external the HEAD home defined, and no landed row includes it; the copy rows link without /FORCE:MULTIPLE with no LNK2005 on the symbol (logs/checks).

The thin homes' leaf COMDAT is byte- and relocation-identical to the HEAD home's strong copy; the only difference is the COMDAT selection (pick-any instead of NODUPLICATES), which is what clears the duplicate.

Rows proven: 6; lines left: 0 (LEFT.tsv); predicted moves: 0; tracker check: matches (0 moves; gate step 8 moves 0 expected 0).

**Addresses taken.** None claimed (no rename, no move). No other producer's queue (plan6/queue) holds the 6 rows and none is in the pause list.

**Purity grade.** The thin home 0x00B3F5E0 keeps its own `// Retail-asm:` line and now compiles through the owner TU 0x00B3FC40, which calls the GFFloatToLongNear helper, so crawl/purity.py grades it retail_asm instead of genuine (the retail function does run those fistp roundings). The thin rows' TU comment is the route's boilerplate.

## Landing
- Queue subject: `land: owner rule 3 home change in the in-place form, 3 homes (CMapNodeAllocator::Release, CEngineMap::PeekMapNormal, CPSCEmitterGeneric::ChangeOrientation) become Option S thin rows of the copy row that now defines the body inline, leaves unchanged, 3 strong duplicates cleared, 0 tracker moves (pipeline kit P1_HTHIN_1)`
- Body: `Owner rule 3 (2026-12-18, strong local copies) in the in-place form the 20-home pilot tested; the owner described the header-body form and this is its in-place equivalent (coordinator ruling 2026-12-18). Homes 0x00C1B1E0, 0x00B3F5E0 and 0x00B10360 each include their copy row 0x00C1B7D0, 0x00B3FC40, 0x00B10B10 with no code of their own (the 0x004FB310 form); each copy row marks its own copy inline, so its TU emits the body as a pick-any COMDAT, comdat_cmp identical to the HEAD home copy apart from the selection. Every leaf leafeq-equal, the copy rows otherwise object-equal, pk_all NEQ 0. Gate 7b owner link LNK2005/LNK1169 lines 4 -> 0 (3 symbols cleared). New tool step pipeline5 pl_hthin.py with respell_batch build --hthin.`
