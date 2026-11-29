# NF504 d1 landing (2026-11-29): the stand-in binders of two NF503 datums, 4 rows

## Landed
- **0x009BD910** `CMovieSubtitles::Play` binds `?PFont@CMovieSubtitles@@1V?$CCountedPointer@VCFontBank@@@@A` at 0x013CA7F8 (was
  `?g_pSubtitleFont@@3PAVCFontBank@@A`).
  - Its object gains one NOADDR pick-any COMDAT, `??D?$CCountedPointer@VCFontBank@@@@QBEAAVCFontBank@@XZ`, a PDB name, referenced only
    from `.debug$F` (R504-4).
  - Its test changes only on the datum: the declaration, the definition, and a fixture that sets the protected static.
  - land_scripted held it on LINK_FAIL, because it copies rows and not tests. The coordinator copied the row and test, regraded
    (RELOCATION_MATCH PASS), and applied its table delete by hand (`COORD_NOTE.txt`, `HAND_TABLE_CHANGES.tsv`).
- **The 0x013D2E14 unit:** 0x00AEB6D0, 0x00AEB850 and 0x00AEB8C0 bind `?PEmitterDatabase@NParticleEngine@@...` (was
  `?g_ParticleEmitterDatabase@@3UCEmitterDatabasePointer@@A`) and the namespaced
  `?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@...` at 0x00AE89E0. ALL_EQ; the definer link stays 3 -> 3 (the HEAD
  CEmitterPointer pair, nothing added).
- **Table:** 3 deletes (the two stand-in datum lines and the stand-in GetEmitterTemplate line at 0x00AE89E0).
- **Sidecar:** NF504's 4 DATUM_WITNESSES lines name ordinary function rows, not `_$E` rows, so they would do nothing and stay out.

## T3 (R504-3)
nf298's line for 0x00AE89E0 names 0x00AEB8C0 / 0x00AEB6D0 in its unit column. Its reason is the conditional delete of the stand-in
GetEmitterTemplate line, which waits for those rows to bind the PDB spelling. The coordinator compiled the four landed rows with
reloc_identity: each binds only the PDB spellings at 0x00AE89E0, 0x013D2E14 and 0x013CA7F8. So the line is answered and closes into
`T3_CLOSED.tsv`. 0x00AE89E0 itself stays split_fixable: its own self carries the stand-in `JJ` signature.

## Tracker
Against the tp landing, exactly 6:
- 0x013CA7F8 and 0x013D2E14 split_fixable -> agree_pdb;
- NF503's thunks 0x0122A700 / 0x0122AB70 and initializers 0x01224080 / 0x012244B0 stand-in -> agree_std.
