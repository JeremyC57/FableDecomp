# nf505 B2 (2026-11-29): the 0x013CA818 binders, 0x00404440 + 0x0042E3CE (one unit)

The two rows' local models spelt CTBaseSingleton<CFileInstaller>'s singleton datum as the stand-in public `Instance`. They now spell it
as the PDB's private static `PClass` (`?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A`, Ego_d
carved). With that, 0x013CA818 and NF504 tp's unit (0x01224090 / 0x0122A740) close. The hand-back is in
`pending/2026-11-29_nf505_handback/batches/B2`. Rulings R505-1 and R504-10.

- **T3 (R505-1):** nf340's line on 0x00404440 is about a NEQ `Get` copy, which the unit does not touch. It was pulled for the run and
  restored, and the queue ends byte-identical (cmp).
- **Census, unscoped (R505-1; NF505's own census was scoped to 22 sources).** The coordinator compiled 258 rows at HEAD (0 missing
  objects): every row whose source or test names FileInstaller, plus the includer closure of engine/CFileInstaller.h,
  engine/CTBaseSingleton.h and fable_file_installer.h.
  - `Instance`, the old spelling: referenced only by the two unit rows.
  - `PClass`, the new spelling: defined only by the owner 0x01224090 and its thin row 0x0122A740 (the Option S form). It is
    referenced, never defined, by 0x00402510, 0x00404490, 0x00599E3F, 0x0059A238, 0x0098E320, 0x0098ECD0 and 0x009C4440. Three of
    those (0x00402510, 0x0098ECD0, 0x009C4440) were outside the scoped census.
- **Table:** one delete, the stand-in `Instance` line at 0x013CA818 (witness 0x00404440).
- **datum_witnesses:** 2 lines, hashes rechecked with `naming_status.row_sha1` on the landed sources.
- **Tracker** (against the run before B2):
  - 0x013CA818 split_fixable -> agree_pdb;
  - 0x01224090 / 0x0122A740 standin -> agree_std;
  - nothing else moves.
- **Re-witness (witness501):** both rows RELOCATION_MATCH; their 3 table lines reproduce; 0 missing.
