# NF538 landing (2026-11-30): R1 in NF532-1's form, the 0x00B2AE60 unit, ClearPrimitiveHandles, and twelve P6 singles (R1, U2, F3, P5, P4)

The hand-back is in `pending/2026-11-30_nf538_handback/`, and rulings NF538-1..3 are in BRIEF_NF_BATCH.md. The batches are `_r1/`
(this one) and `../2026-11-30_landing_nf538_{u2,f3,p5,p4}/`.
- **Result:** 18 rows. agree_pdb 32,241 -> 32,256. Landed with `land_all.sh`; P4's witness was run by hand after its pk stop
  (HP31-1).

## The runs
- **R1 (1 row, NF538-2):** 0x00761F40, the NShape::CTrack ctor.
  - The row carries the inline `~CShape` body, as 0x00764F70 does. land_all's pk reads `??_GCShape` as NOADDR (it is not in the table),
    so the coordinator re-ran pk `--addrs` on the landed object: `??_GCShape` EQ at 0x00764FC0 (63 B), `??1CShape` EQ at 0x00764F70 (43 B),
    `??_GCTrack` EQ at 0x007650D0 (36 B).
  - TABLE_CHANGES adds slot 0 `??_ECTrack@NShape@@UAEPAXI@Z -> 007650d0`.
  - Debt: the landed 0x007634E0 still emits a 30-byte NEQ `??_GCShape`. R1 neither makes that name a self nor edits 0x007634E0 (NF532-3),
    so it goes to NF540 item 1.
  - Closes HOLDS line 145.
- **U2 (2 rows, one unit):** 0x00B2AE60 lands. 0x00B2B9B0's EQ pick-any copy of the new self is removed, so the header declaration
  stands; its leaf stays raw-equal. Closes HOLDS line 148.
- **F3 (2 rows, NF538-3):** 0x00645F8D and binder 0x0065431D move to `?ClearPrimitiveHandles@CStatBar@NPlayerGui@@UAEXXZ` (Ego_r +
  FableWin, the spelling `engine/NPlayerGui_CStatBar.h` declares).
  - The table line is replaced (witness 0x0065431D). descriptive_names.tsv line 251 (`ClearGraphics`, a registered guess over a
    PDB name) is removed.
  - T3_PORT_QUEUE line 795 was pulled for the landing and restored byte-for-byte; HEADER_QUEUE line 72 (F536-7) stays queued.
- **P5 (3 rows):** 0x00945B10, 0x009CD850 and 0x0070C590.
- **P4 (10 rows):** 0x00643EB2, 0x006EABB0, 0x00A361A0, 0x00A4DF10, 0x00A896A0, 0x00AA7950 + 0x00AA8830 (one unit), 0x00B59C70,
  0x00B67780 and 0x00B81AD0.
  - **0x00AA7950 unit (NF538-1):** 0x00AA8830 (catalog `/GS`) defined 0x00AA7950's new self strongly; its copy is demoted to the header's
    declaration. The coordinator compared the object HEAD against new: one symbol goes from DEF to UND, and four pick-any helpers that only
    the removed body used are dropped. None of the four is in the binding table. Both sides reference the `/GS` security cookie.
    T3_PORT_QUEUE line 317 (about 0x00A98AF0's ReadFromFile) was pulled and restored. TABLE_CHANGES adds four
    CChunkedFileRawDataChunk slot pairs that 0x00AA8830 emits.
  - **0x00B59C70 (HP31-1):** it keeps HEAD's leaf-referenced NEQ InsertGrow copy (0x00B59F60). The coordinator compared the object
    with llvm-objdump: disassembly with relocations and the symbol set are identical HEAD against new except the self's name, and only
    `.debug$S` (the build path) differs. pk stopped on it by design.

## Before landing
- **Census re-run** (the agent's gates ran while the disk was full), by source text and not by compile: `ClearGraphics` is named outside the unit only in three
  comments, and `FindRegisteredSubChunkType` only in its two rows and a declaration in `engine/CChunkedFileSuperChunk.h`.
- No NF538 row names a spelling NF537 changed, and the reverse also holds.

## Checks
- **land_all.sh:** pre OK on all five runs; land 1 + 2 + 2 + 3 + 10, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF537's post rec dump. Exactly the 15 expected moves (14 split_fixable and 0x00645F8D agree_descriptive ->
  agree_pdb), giving agree_pdb 32,256.
- **pk:**
  - 0 leaf-referenced NEQ, except 0x00B59C70's HP31-1 copy.
  - Reach-only NEQ copies that are NEQ in HEAD too, so debt: 0x00645F8D, 0x0065431D and 0x00A4DF10.
  - R1 gains only `leafref n, reach n` NOADDR copies.
- **Re-witness (slot reader):** 0 missing pairs in all five runs. The controls are 2 of 2, 1 of 1, 5 of 5, 4 of 4 and 16 of 16; P4's
  was run by hand.
- **Derived slot adds:** 10, all other-spelling pairs, unapplied (RHP25-5).
