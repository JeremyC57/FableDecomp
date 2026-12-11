# Landing c32x_h12r (2026-12-11): respell the last stand-in callers of ~CInitBaseClass and its counter (unit H12R)

Agent C32X, coordinator account A, landing group C32XB (session_kit run_template: land_check pre / land / post). Agent README: AGENT_README.md.
It carries out C32W's NAME_FIXES from unit h12 (`batches/2026-12-11_landing_c32w_h12_cbaseclass`): the last stand-in spellings of
0x0099A410 (`~CInitBaseClass`) and of the counter 0x013BCA14. No bytes change and no matrix row is cleared: this is naming.

| address | change | plain HEAD -> new | strict HEAD -> new | test |
|---|---|---|---|---|
| 0x0099A490 | counter declared `extern unsigned long GNoInitClassesInitialised` (`?GNoInitClassesInitialised@@3KA`, Ego_d: one PDB set; as landed 0x0099A360) | RELOCATION_MATCH -> RELOCATION_MATCH | HEADER_POLICY -> HEADER_POLICY | PASS |
| 0x004E59E1 | CInitBaseClass from engine/CInitBaseClass.h; calls the virtual `??1CInitBaseClass@@UAE@XZ` (Ego_r + FableWin) | RELOCATION_MATCH -> RELOCATION_MATCH | HEADER_POLICY -> HEADER_POLICY | PASS |
| 0x00419352 | as above, qualified call (was `?Release_0099a410@Part@@QAEXXZ`) | RELOCATION_MATCH -> RELOCATION_MATCH | RELOCATION_MATCH -> RELOCATION_MATCH | PASS |
| 0x004E0A1F | as above, qualified call (was `?outer@FableDestVal_004e0a1f_t@@QAIXXZ`) | RELOCATION_MATCH -> RELOCATION_MATCH | RELOCATION_MATCH -> RELOCATION_MATCH | PASS |

The two HEADER_POLICY strict grades are HEAD's (local class models in those rows); the landing converter accepted them because they did
not change (ALLOW_HEAD_POLICY). Diffs: evidence/RESPELL_<addr>.diff. Tests: 0x004E59E1's and 0x004E0A1F's local CInitBaseClass stand-ins
now have a virtual destructor and the header's 8-byte layout; 0x004E0A1F's test counts the destructor call where it counted `outer`;
PassPatterns unchanged. Side effect: 0x004E59E1's implicit pick-any `~CFireEffectCreationSet` copy is now spelled `UAE` and reads EQ at
0x004E0A1F (was NOADDR); no landed row defines it strongly; no new `??_7` / `??_G`.

## Table
Four `delete` lines, each stand-in witnessed only by its own row; the PDB spellings were already bound (witnesses 0x009A5800, 0x0099A360):
`?Release_0099a410@Part@@QAEXXZ`, `?outer@FableDestVal_004e0a1f_t@@QAIXXZ`, `??1CInitBaseClass@@QAE@XZ` (all 0x0099A410) and
`?g_initialisedCount_013bca14@@3JA` (0x013BCA14).

## Coordinator's checks (land_check reports)
- holds: claim C32XB done; no T3 line, live lock or open claim names any of the 4 rows
- results: RESULTS.tsv has one header and one line per row (4)
- stale: orig/ equals HEAD (8 files); head/payload.json equals a fresh payload for all 4 rows
- stale: HEAD graded into headwd/ and pk_all run on all 4 HEAD objects (pk_head_<addr>.tsv)
- lander: 4 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 4 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 1 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 4 rows): rows with a missing pair 0 of 4; control 5 of 5 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 2 expected moves; agree_pdb 34452, agree_std 5659
- Tracker moves: 0x0099A410 split_fixable -> agree_pdb, 0x013BCA14 split_fixable -> agree_pdb (both splits closed). T3_PORT_QUEUE: the
  nf303 line on 0x004E0A1F (its self and `_Destruct` binding) is untouched by this unit; it was set aside for the land and restored.
