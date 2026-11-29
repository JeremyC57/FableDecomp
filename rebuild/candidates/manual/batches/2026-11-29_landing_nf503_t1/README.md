# NF503 t1 + t2 landing (2026-11-29): five atexit-thunk units as `_$E1` / `_$E2` pairs, 10 rows

The hand-back is in `pending/2026-11-29_nf503_handback/` (THUNKS.md). Rulings R503-1..7 in BRIEF_NF_BATCH.md. t2's README points here.

## Landed (land_scripted, Option S, per pair: R503-3)
| Owner (initializer, leaf `_$E1`) | Thin row (thunk, leaf `_$E2`) | Datum | PDB symbol |
|---|---|---|---|
| 0x0121A3A0 | 0x01228BB0 | 0x013B8998 | `?PFont@CProgressDisplay@@0V?$CCountedPointer@VCFontBank@@@@A` |
| 0x012244C0 | 0x0122ABB0 | 0x013D2E1C | `?PEmitterManager@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterManager@NParticleEngine@@@@A` |
| 0x01224080 | 0x0122A700 | 0x013CA7F8 | `?PFont@CMovieSubtitles@@1V?$CCountedPointer@VCFontBank@@@@A` |
| 0x012244B0 | 0x0122AB70 | 0x013D2E14 | `?PEmitterDatabase@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@A` |
| 0x012244D0 | 0x0122ABF0 | 0x013D2E24 | `?PPSCManager@NParticleEngine@@3V?$CCountedPointer@VCPSCManager@NParticleEngine@@@@A` |

The owner defines the datum once under its PDB spelling; the thunk is a thin row that includes the owner (R499-6). Table: the 5
stand-in datum lines (`?g_pointer_<addr>@@3UCCountedPointerStatic@@A`) deleted by land_scripted.

## Records
- `rebuild/oracles/datum_witnesses.tsv`: 5 lines, one per thin row. Each hash is recomputed with `naming_status.row_sha1`, the thin file
  plus its owner (R503-6). NF503's thin-only hashes were the control: with them, the 6 thunk and initializer rows stay open.
- `rebuild/oracles/einit_thunks.tsv`: 5 lines (initializer -> thunk), each re-derived by the coordinator from its own compile. The
  `_$E1` is exactly `push offset _$E2 ; call _atexit ; pop ecx ; ret`, its `_$E2` relocation resolves to the listed thunk, and the hash
  is the owner's.
- Catalog: the 10 rows relabelled to their PDB proc names, character for character, each found once in both PDB object lists. The class
  statics use the PDB's own form, for example `` `dynamic initializer for 'CProgressDisplay::PFont'' `` (as 0x0122A4C0), and the
  namespace globals use `` NParticleEngine::`dynamic initializer for 'PEmitterManager'' ``.

## Gates
**NF503's:** vland HEAD = new (the thin row also under the strict-leaf setting); strict RELOCATION_MATCH both sides; one `_$E1` / `_$E2`
pair per object; the reduced owner objgate (R503-1: the `_$E1` section and `.drectve` equal); the datum symbol equals its PDB spelling;
name_gate like for like; reloc_identity on `_$E2`; definer sets with a planted control; s_unit_check with a planted `_$E9` control.

**The coordinator's:**
- rows.txt = ACCEPT, and `orig/` = HEAD; none of the 10 already had a line in the three hash-keyed lists.
- **pk on the 5 owners:** every copy (the CCountedPointer constructor and destructor) is NOADDR, so R503-1's "EQ or NOADDR" holds.
- **Datum census:** every landed row whose text names one of the 5 members or datum addresses (39) was compiled (39 / 39 MATCH or
  RELOCATION_MATCH), and each one's relocation at the datum was read with reloc_identity.
  - All bind the PDB spelling, except 0x009BD910 (`?g_pSubtitleFont@@3PAVCFontBank@@A` at 0x013CA7F8) and 0x00AEB6D0 / 0x00AEB850 /
    0x00AEB8C0 (`?g_ParticleEmitterDatabase@@3UCEmitterDatabasePointer@@A` at 0x013D2E14).
  - Both stand-in pairs are already in the table, so those two datums stay split (narrowed 3 -> 2). Their respell is NF504's (F503-1;
    0x00AEB6D0 and 0x00AEB8C0 are new to that list).
- **Link:** the 5 owners with the other 29 census rows show only 3 duplicates, all between two unchanged rows (CEmitterPointer, 0x00AEB600 /
  0x00AEB6D0), the same at HEAD. A planted thin object adds exactly 1 (its datum). A thin row and its owner are one retail TU compiled
  twice, so linking both always duplicates the datum: that is the Option S form, not a defect.
- **Tracker** against the pre-landing status, with the catalog and lines applied:
  - 6 stand-in -> agree_std (thunks 0x01228BB0, 0x0122ABB0, 0x0122ABF0; initializers 0x0121A3A0, 0x012244C0, 0x012244D0);
  - 3 split_fixable -> agree_pdb (datums 0x013B8998, 0x013D2E1C, 0x013D2E24);
  - 2 narrowed; 0 new splits.
  - This equals NF503's dry run, address for address.
- **Anchor read (advisor):** NF503 says the anchor's X is wrong at 0x0122A740. That row is GAP_IN_RUN / OPEN in ANCHORS_all.tsv
  (order-only), not KEY_MATCH, so the 15 landed anchor lines stand.
