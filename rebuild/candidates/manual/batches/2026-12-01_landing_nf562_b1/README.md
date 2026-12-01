# NF562 landing (2026-12-01): ten slot-named and placeholder rows, CArray<CDefIndex>::push_back, and CGameScriptInterface::ForceShipsVisible

The hand-back is in `pending/2026-12-01_nf562_handback/`. Rulings NF562-1..8 (with the coordinator's checks) are in BRIEF_NF_BATCH.md.
Batches: `_b1/` (this one), `_b2/`. 11 rows; agree_pdb 32,578 -> 32,587 (9 moves; 0x00744440 4 -> 3 and 0x007CA160 3 -> 2 narrow).
Landed with `land_all.sh` against NF561's post-relabel rec dump; every stage passed on the first run. The landing's relabel.tsv also
repairs NF561's four relabels (doubled class prefixes).

## Runs
- **B1 (10 rows):** 0x00744440 / 0x00744450 (CTCPerceiveThing::GetSoundRadius / GetSmellRadius, placeholder selves respelled; offsets
  +0x3C / +0x48 as in Ego_r), 0x005DBEE0, 0x005DBF50, 0x0069C1B0, 0x0092BF30, 0x00AA7690 (CChunkedFileChunk::InitNewInstance, nf88 form,
  one compile-witnessed slot line), 0x00946F30, 0x004E10A8, 0x007CA160 (CArray<CDefIndex>::push_back, a narrowing).
- **B2 (1 row):** 0x008A7F60 CGameScriptInterface::ForceShipsVisible on the headers, binding the PDB GetAllThings instance at
  0x0048D400 (HP31-2); its stand-in GetAllWithTC line is deleted.

## Pulled at landing
0x009CBC50 with its six slot adds (NF562-5: R527-1) and 0x0048D400 with its rewitness (NF562-6: NF532-3); both are NF564 units. Held at
hand-back: 0x00BD27F0, 0x0067CDB0, 0x008A9020; header lane 0x007712F0, 0x009E4AD0, 0x009D5440, 0x00A5B260, 0x0096A7A0. See HOLDS.tsv.
