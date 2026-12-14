# Landing nfo_g02 (2026-12-14): seven CSoundEvent / CSoundEventGroup renames from the LHA::CEngine records

Prepared and gated by the follow-on naming agent (`pending/2026-12-14_naming_followon/g02/`, copied here as AGENT_README.md and
NAME_REVIEW.md). Landed by the coordinator (account A) with that folder's `land_check.sh`, run in the shared tree (`land_nfo2.log`).

| Address | Was | Now | Stands for (Ego_r / FableWin LHA::CEngine) |
|---|---|---|---|
| 0x00C21000 (slot 3) | SetPlaybackParameter | SetUserPitch (overload) | EventSetPitch |
| 0x00C21380 (slot 9) | GetGain | GetPosition | EventGetPosition |
| 0x00C20FD0 (slot 1) | ResetLevel | EventStop | EventStop (`Stop` is the landed non-virtual 0x00C21620) |
| 0x00C20DF0 | RestartPlayback | StopPlayback | EventStop, reached through slot 1 |
| 0x00C21010 (slot 4) | ResetPlaybackState | EventRelease | EventRelease (`Release` is CPooledResource's non-virtual) |
| 0x00C20C10 | IsAudible | IsPlaying | none (EventGetState uses it) |
| 0x00C20FE0 (slot 11) | QueryAudible | QueryPlaying | none |

All seven are best-evidence names under the owner's 2026-11-25 rule, each with a `descriptive_names.tsv` line (basis `style`) that
names the PDB method it stands for. The coordinator reviewed the spellings: PDB stems where they do not collide with a landed
symbol, the engine method's full name where they do, one name per address.

## Coordinator's checks
- Regrade of the 74 rows (the edited rows and every landed row whose preprocessed text the header rename changes) plus includers:
  77 / 77 MATCH or RELOCATION_MATCH with test PASS under strict leaf (strict headers except the three in HDR_AS_HEAD.txt). The two
  funclets 0x012114F4 / 0x0121154E read DIFFER exactly as at HEAD (recheck cannot grade them); their tests PASS (`logs/vland_strict.log`, `logs/vland_hdr_as_head.log`).
- Residual-binder census on 79 compiled objects, lane env on: 0 (`logs/CENSUS.txt`).
- pk_all: 875 EQ, 99 NOADDR, 0 NEQ (`logs/pk/`).
- s_unit_check: owner 0x00C213C0 OK (the 3 failed units are the unrelated ones already failing before this landing).
- vftable 0x012B3674: BAD 0. Real VC7.1 link of 35 objects: rc 0, no LNK2005/LNK1169.
- Tracker: 0 status moves, no address gains a spelling (`logs/tracker.txt`).
- Added by the coordinator: the four boundary-starts names (BOUNDARY_RESPELL.tsv), the labels in
  `ghidra_out/labels_naming_followon_2026-12-14.tsv`, and the overload-order line in docs/pipeline/GOTCHAS.md.

## Left open
`CPooledResource` slots 1, 3 and 4 keep their old names (header outside this group's scope); slot 10 / 7 / 5 cosmetic renames and
manager slots 19, 21, 27, 30 need their own groups (`pending/2026-12-14_naming_followon/g02/NAME_FIXES.tsv`).
