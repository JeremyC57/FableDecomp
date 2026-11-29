# pk_all leaf audit (coordinator, 2026-11-29; R508-5)

`pkaudit.py` reads every saved pk_all TSV in the scratch lane, the hand-backs and the batch dirs. For each, it compares the `# leaf`
line with the row's own Leaf and the tracker's self. 771 rows mismatch.
- **Different function only:** after keeping only the files whose leaf is a different function rather than an older spelling of the
  same one, 331 remain.
- **New side only:** after dropping HEAD-side files (H_, _head, planted controls), 29 remain (`NEWSIDE_MISMATCH.tsv`).
  - Most are NF499's unlanded attempts: the row's current Leaf is still the stand-in, so the file is about a source that never landed.
  - Rows that had landed and been judged on a wrong leaf:
    - 0x00415CF0, 0x005EA1A0, 0x005EA250 and 0x00728470 (the R506-4 retro pass);
    - 0x009F2E20 (hp12);
    - 0x004AAB30 (the MsgIsHitBy unit);
    - 0x009BCF70 / 0x009BCFC0 and 0x00414C90 / 0x00634510 (rerun in the NF507 landing).
  - They were compiled at HEAD (6544c79e47) and rerun with `--leaf` (`pkL_*.tsv` here). There are 0 leaf-referenced NEQ copies, so no
    landed row reverts.
- **Not covered:** agent gates that ran pk_all without saving a TSV. The briefs now require `--leaf` and the `# leaf` check.
