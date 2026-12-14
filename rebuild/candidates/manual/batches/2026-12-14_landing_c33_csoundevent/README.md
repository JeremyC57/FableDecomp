# Landing c33_csoundevent (2026-12-14): the CSoundEvent Option S unit (eventunit63) from the Codex pass 33 held rows

Owner ruling (2026-12-14): "As long as the bytes match and you name consistently and as accurately as you can, non pdb proven names can be
used." The unit has no PDB or name record anywhere (libpk, in-house code, possibly an LTCG build); its membership rests on the retail image
(no forward call edge among its 115 internal edges, the class vftable 0x012B3674 stored by the in-window constructor / destructor, 11 of 12
slots in the window) and on byte match. Prepared and gated by the held-rows agent (`pending/2026-12-14_codex_pass33_return/held5/EVENTUNIT63.md`,
`units/eventunit63/`); landed by the coordinator (account A). Preceded by `tools:` f2d1aa4ae9 (reloc_identity reads the leaf's own COFF
function when objdump picks another one; fixes the false RELOC_CONFLICT on 0x00C20720) and `batches/2026-12-14_landing_c33_evheaders`.

| Set | Rows | What |
|---|---:|---|
| Unit | 26 | owner 0x00C213C0 UpdateTrackedParameters + 25 thin rows; 5 new rows (0x00C20720 CheckState 43 B, 0x00C21010 ResetPlaybackState 43 B, 0x00C212F0 Set3DPosition 22 B, 0x00C21310 SetPositionParameters 27 B, 0x00C213C0 415 B), 21 landed rows replaced (Codex's sources and tests, one `// Descriptive:` line each) |
| Window rows | 23 | landed rows of the window + vftable slot 0 at 0x00C21D50, merge rule (landed text, rename edits); the 14 separate CheckState providers lose their body (declaration only) |
| Callers | 6 | 0x00C10CD0, 0x00C11950, 0x00C12270, 0x00C12300, 0x00C12680, 0x00C239B0: bindings at window addresses only |

Names: every name is best-evidence (descriptive), consistent, one per address (`held5/units/eventunit63/NAMES.tsv`): placeholders replaced
(IsState5/6 -> IsPlayingVirtual / IsPlayingPhysical / IsVirtualPlayback, ActivateThemeDensityDisplay -> ResumeAfterData,
Thiscall_CreatureOpinionUpdate -> UpdateTrackedParameters, SetParam70 -> SetUserPitch, ...), four descriptive renames checked against
strings / callers / slot order; 41 descriptive_names lines added, 6 replaced. The duplicate binding of `?IsPlayingVirtual@CSoundEvent@@QAEJXZ`
at two addresses is gone.

## Steps
Files (85, every SHA-1 as FILES.tsv; the 3 headers equal the evheaders batch); manifest: 3 new starts + 0x00C213C0 renamed; catalog: 5 new
entries + module changes; oracle lines for the 5 new rows (cut from Fable.exe); boundary-starts: the 3 new starts; relabel_tab (18 rows,
`relabel.tsv`) and `ghidra_out/labels_c33_csoundevent_2026-12-14.tsv`; apply_table `TABLE_CHANGES.tsv` (52 deletes, 37 adds; misses 0,
multi-target 20 -> 20); 55 self_symbols lines; descriptive adds / replaces; c32book `book` for 0x00C20720 / 0x00C213C0 (UNMATCHED, pass 32 RESERVED).

## Coordinator's checks
- Regrade on the landed tree, the 55 rows + 12 funclet includers, strict leaf: 67 / 67 MATCH or RELOCATION_MATCH, test PASS
  (`logs/regrade_strict_leaf.log`); the 39 rows not in HDR_AS_HEAD also under strict headers: 39 / 39 (`logs/regrade_strict_headers.log`).
  STANDIN_LEAF warnings: 3, all on callers (0x00C11950, 0x00C12270, 0x00C239B0) whose new `// Leaf:` line spells their existing placeholder
  self (no Leaf line at HEAD); their own names are for the naming pass.
- pk_all --leaf on the 55 objects: 651 EQ, 57 NOADDR, 0 NEQ (`pk/`).
- s_unit_check --objdir: owner 0x00C213C0 with 25 members OK, DEF checked; the 3 FAIL / 2 UNCHK lines are HEAD's own (`logs/s_unit.log`).
- Tracker (naming_status before v after): exactly the 51 moves of `EXPECTED_MOVES.tsv` (40 agree_descriptive, 6 agree_std, 5 agree_unverified), none unexpected.
- Real VC7.1 link (c32x/work/lnk.py) of the owner object + the 29 edited rows: rc 0, no LNK2005 / LNK1169.

## Open
- Four vftable slot functions of 0x012B3674 have no row: 0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000 (named in the tables only).
- Splits left as at HEAD: 0x00C20840 IsActive (eight callers outside), 0x00C21C20 Initialise (caller 0x00C12940), 0x00C13620, 0x00C25C60, 0x0143BB14.
- Better names flagged but kept (shared header / landed callers use them): IsAudible 0x00C20C10, GetGain 0x00C21380; slot 1 ResetLevel, slot 3 SetPlaybackParameter.
