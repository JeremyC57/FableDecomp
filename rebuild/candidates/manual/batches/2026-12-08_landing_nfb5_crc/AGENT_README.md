# crc (NFB5) -- 0x0129A168 is CRC32TAB (`const unsigned long CRC32TAB[256]`, `?CRC32TAB@@3QBKB`); g_CRCTable respelt in A's 10 users

**B rows:** none touched. B's landed 0x006B97E0 (main, b12b7) is now the only object naming `?g_CRCTable@@3PAKA`; its respell is B's
(R-NFB5-1: one `#define FABLE_RETAIL_CRC32TAB_PASS29` line), after which the last g_CRCTable table line is deleted. B's note "faction_manager's
TU would need two CRC Calc bodies" is unchanged by this run (0x006B9610 stays on CCRC_PASS22_BODY, now with the PDB table name).

## The name (decided: CRC32TAB)
- `?CRC32TAB@@3QBKB` is in all three PDBs (raw PDB records: Ego_r.pdb, FableWin.pdb and Ego_d.pdb each hold the S_PUB32 `?CRC32TAB@@3QBKB`
  and S_GDATA32 `CRC32TAB` records; ghidra_out/egod_carved_names.tsv line 28779 has it; the egor / fablewin name tsvs list functions and do not
  carry it). `g_CRCTable` is in no PDB (0 hits in any of the three raw PDBs). engine/CCRC.h's FABLE_RETAIL_CRC32TAB_PASS29 comment already
  says "Ego_r and FableWin ?CRC32TAB@@3QBKB; all 256 values agree with retail 0129A168"; the tracker's pdb_spelling for 0x0129A168 is the same.
- Retail: .rdata 0x0129A168, the reflected CRC-32 table (0x00000000, 0x77073096, ...); read by 0x004014A0 CCRC::Calc and its expanded
  copies (79 .text references in 23 functions).
- Before this run: 12 landed objects referenced CRC32TAB (the ORIGINAL_TYPED_LOOP + CRC32TAB_PASS29 users), 10 A objects + B's 0x006B97E0
  referenced g_CRCTable (evidence/CENSUS_crc.txt: clang -E over all 58,322 landed sources, then a VC7.1 compile census of the 22 TUs that
  name the table). Bindings: `?CRC32TAB@@3QBKB 0129a168 007c60a0`, `?g_CRCTable@@3PAKA 0129a168 00409fd0`.

## Port
| address | row | how its 0x0129A168 reference is respelt |
|---|---|---|
| 00409fd0 | CUserProfileManager::SaveGameState | + `#define FABLE_RETAIL_CRC32TAB_PASS29` (CCRC_PASS22_BODY) |
| 006b9610 | CFactionManager::LoadGameState | + define (CCRC_PASS22_BODY, reached through fable_string.h GETCRC_INLINE) |
| 0078ecd0 | CTCDivineWrath::CTCDivineWrath | + define (CCRC_ORIGINAL_TYPED_LOOP_PASS27: existing arm) |
| 007a7d20 | CTCBattleCharge::CreateHitEffect | + define (CCRC_ORIGINAL_TYPED_LOOP_PASS27: existing arm) |
| 008ddad0 | CModeThunderLightningStorm::CreateLightningBeams | + define (CCRC_PASS22_BODY) |
| 008e18d0 | CModeThunderLightningStorm::UpdateLightningBeams | + define (CCRC_PASS22_BODY) |
| 009ad410 | CDefinitionManager::GetDefGlobalIndexFromName | row-local `extern const unsigned long CRC32TAB[256];` + its same-TU Calc body read CRC32TAB |
| 009cec60 | CBankFile::Update | + define (CCRC_BANK_STATEMENTS_PASS27) |
| 00af4900 | CParticleSystem::DatabaseSerialise | + define (CCRC_CALC_BODY, through fable_string.h GETCRC_INLINE) |
| 00b21a50 | CSplinePosParamData::DatabaseSerialise | + define (CCRC_CALC_BODY, through fable_string.h GETCRC_INLINE) |

- **Header (HEADERS/engine/CCRC.h, add-only):** the existing switch FABLE_RETAIL_CRC32TAB_PASS29 now also selects `extern const unsigned long
  CRC32TAB[256]` and the CRC32TAB read in the CCRC_PASS22_BODY, CCRC_BANK_STATEMENTS_PASS27 and CCRC_CALC_BODY arms (it already did in
  ORIGINAL_TYPED_LOOP_PASS27), as `#ifdef ... #else <existing line> #endif` around each table line. No new macro, no rename, no layout or
  virtual change. hdrcheck2 (evidence/HDRCHECK2.txt): default=same and every one of the six FABLE_RETAIL_* macros =same.
  ppid includer proof (evidence/PPID_CCRC.txt): the 22 landed TUs that preprocess to a table reference + B's 0x006B97E0 (main include tree),
  HEAD source with the old v the new header: 23 / 23 byte-identical -E output (no existing TU combines CRC32TAB_PASS29 with the three arms).
- Flags unchanged (no `// Flags:` line touched). Tests unchanged (each is a standalone model that defines its own table and never links the
  row's table reference; no tests/ in this run).
- The const qualifier changes nothing in the code (grades below: bytes as HEAD); retail keeps the table in .rdata.

## Gates (evidence/)
- **Use GRADE_after_*:** sandbox FABLE_ROOT with the run header at rebuild/include/engine/CCRC.h, the rows and the table change. All 10
  RELOCATION_MATCH PASS non-strict; strict: 8 RELOCATION_MATCH PASS, 0x009AD410 / 0x00B21A50 HEADER_POLICY on their pre-existing local models
  (exactly as GRADE_head_st). SYMS_after.txt: all 10 objects reference `?CRC32TAB@@3QBKB`, none `?g_CRCTable@@3PAKA`.
- GRADE_new_* (overlay only) = HEAD verdicts too, but the overlay does not reach the three fable_string.h routes (MSVC searches the including
  header's directory first), so those three objects still named g_CRCTable there (SYMS_overlay_grade.txt). Recorded as a lane gotcha in NOTES.
- RELSYM (after objects): 0 problems. pk_all (pk_new_*.tsv, PK_MAIN.txt with the main checkout's tables): every row's counts identical to
  its HEAD object (no new NEQ, no gained symbol).
- PPCHECK 10 same; VTGATE2 / vtmi OK for 9; 0x0078ECD0 GATE2 BAD in both the new and the HEAD object (pre-existing, not this run).
- PURITY genuine / genuine (10). land_check pre stops at the claim (coordinator's); lcrest **PASS**.
- TRACKER_crc.txt: **0 moves** (0x0129A168 stays split_fixable while the g_CRCTable line remains for B's row). Simulation with that line
  deleted (TRACKER_crc_if_deleted.txt): exactly 1 move, 0x0129A168 split_fixable -> agree_pdb. EXPECTED_MOVES.tsv: header only.

## Tables
- TABLE_CHANGES.tsv: 1 rewitness: `?g_CRCTable@@3PAKA 0129a168` witness 00409fd0 -> 006b97e0 (B's landed row, the last object naming it;
  0x00409FD0 no longer does). **reloc_bindings lines deleted or respelt: none; one line rewitnessed.** When B respells 0x006B97E0
  (R-NFB5-1) the line is deleted (if B does so before this run lands, use `delete ?g_CRCTable@@3PAKA 0129a168 00409fd0` instead).
  `?CRC32TAB@@3QBKB 0129a168 007c60a0` stays as is.
- SELF_SYMBOLS.tsv / relabel.tsv: none (no self changes; 0x0129A168 is data with no self line).
- Main checkout (checked 2026-12-08, end of session): engine/CCRC.h and the 10 row sources are byte-equal to the worktree copies, so HEADERS/engine/CCRC.h and rows/ apply to main without a rebase.
