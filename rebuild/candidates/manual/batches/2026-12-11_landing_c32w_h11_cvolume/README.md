# Landing c32w_h11_cvolume (2026-12-11): C32W in-place unit h11_cvolume: CVolume / CVolumeTexture members

Agent C32W (Codex pass 32 return, ruling R-LNK2005-HEADER: port the landed strong definers onto their headers so the held Codex rows link),
coordinator account A, landing group C32WH2 (session_kit run_template: land_check pre / land / post). Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | old leaf | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x009FCCF0 | `??1CVolume@@UAE@XZ` | `??1CVolume@@UAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00A68370 | `?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z` | `?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00A685E0 | `?Lock@CVolumeTexture@@QAE?AVCVolumeLockedBox@@KK@Z` | `?Lock@CVolumeTexture@@QAE?AVCVolumeLockedBox@@KK@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Form
The nf86 / nf88 / nf387 pick-any form (GOTCHAS): the owner row includes the shared header body the held Codex rows use and emits it
out of line as a pick-any COMDAT through an anonymous-namespace helper marked `Fidelity: scaffolding, not retail`, so the held rows' own
pick-any copies no longer collide with a strong definition (LNK2005). No header changed.

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/land/C32WH2/h11_cvolume): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32WH2 done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; no table step
- pk_all --leaf on all 3 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 3 rows): rows with a missing pair 0 of 3; control 3 of 3 table lines reproduced (1 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34442, agree_std 5659

T3_PORT_QUEUE lines naming a row were set aside for the land and restored byte-identically (R47-2 / R58-2; group's aside.json).
