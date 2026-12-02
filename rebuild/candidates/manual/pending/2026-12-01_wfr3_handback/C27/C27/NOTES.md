# C27 (wfr3 closure pool, porter W3C27): notes

## For the coordinator
1. No rows are handed to land. `batches/C27/` is an empty shell; its `head/payload.json` is a hand-made placeholder (no authored rows).
2. T3_PULL.tsv is empty because nothing is handed. The u6 proposal's scan is in `proposals/u6/evidence/T3_SCAN_full.txt` (T3 807 would
   close if u6 lands).
3. If C27-R1 says land, `proposals/u6/` still needs: locks retaken on 0x008D99B0 / 0x00972340, an `orig/` staleness check against the repo,
   the tracker dry run (EXPECTED_MOVES: 0x008C33E0 split_fixable -> agree_pdb), `apply_table --dry` and laymove.

## What each verdict rests on
- Compile probes (vland grade): u6 (three probes, proposals/u6/evidence/probes/).
- Clang syntax probe: u25 (drafts/held_u25/clang.txt).
- File reads with line numbers: the T3 / HEADER_QUEUE / claim holds (u3, u8, u9, u12-u16, u18-u22, u24), the owners' `template <>` grep
  (u1, u2, u4, u5, u6), and the header declarations for u11 / u17 / u23.
- Inference from u6 plus the rows' own Shape comments: that the u1, u2, u4 and u5 binders depend on a visible GetSubDef body (not graded).

## Result
- 25 units, each with one verdict in VERDICTS.tsv: **0 ported**, 22 held, 3 header_lane (u11, u17, u23), 0 not_naming.
- `batches/C27/` is an empty land_scripted shell (rows.txt empty, header-only tables). Nothing is handed to land.
- The one unit that passes every byte gate, u6 (0x008C33E0; binders 0x008D99B0 / 0x00972340), is gated and parked in `proposals/u6/`
  (land_scripted shape). It is held on the definer link, RULINGS_NEEDED C27-R1.

## u6 (the GetSubDef family finding)
- Not folded. The made-up CJackOfBladesDeathDef / the CAICreatureWillPowerIndicatorDef stand-in read CJackOfBladesBattleDef fields
  (+0x40 NumGetHitsBeforeRush, +0x60 / +0x64 DeathScreamTime / DeathHeight; Ego_r.pdb +4). Of the "other" def types in the pool, only
  CAICreatureWillPowerIndicatorDef is a PDB class at all.
- Probe 1, declaration only: DIFFER (326v326, 168v142). The bytes depend on a visible body.
- Probe 2, header body (engine/CDefClassBase_GetSubDef.h, NOINLINE, as the landed 0x00973DC0): RELOCATION_MATCH, but the gained copy read
  NEQ 171v182 at 0x008C33E0.
- Probe 3, the same plus FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26 (inline StatGetTypeName): RELOCATION_MATCH / PASS on both rows.
  - Leaves RAW_EQUAL, .drectve equal, name_gate better, strict not worse.
  - pk 0 NEQ; the copy reads EQ 182/182 at 0x008C33E0.
- The block: the target row defines its self as a STRONG `template <>` explicit specialization, so the rows' pick-any copy is a duplicate
  definition. The definer link with the target reads HEAD 0 / new 1. NF531-3 / NF530-6 hold it.
  - The landed 0x00973DC0 already has the same duplicate (C27def2 reads HEAD 1 / new 1).
- All six GetSubDef targets of this pool are strong specializations (0x00669580, 0x00696130, 0x007510D0, 0x00751190, 0x007E5820,
  0x008C33E0). So the same answer decides u1, u2, u4 and u5, whose binders also carry same-TU bodies. FOLLOWUPS C27-F5 has the owner-side
  fix.

## Other holds (one reason each in VERDICTS.tsv)
- Binder in T3 column 2 / 3 or HEADER_QUEUE: u3, u12, u15, u18, u19, u20, u21, u22.
- LSocket FAMILY UNIT (T3 1015, all-or-nothing): u13, u14, u15, u16.
- T3 515 stay-off: u8, u9 (u9 also HQ 156).
- u7: 0x008C74F0 defines a same-TU copy of the target body under a stand-in name (NF517 route b).
- u10: same-TU IS_THING_ALIVE body (T3 949), plus a stand-in class (T3 2807).
- u24: the old pair is also emitted by three more landed rows, two in T3 column 3 and one under an open claim. A lone respell would only
  rewitness the line (FOLLOWUPS C27-F4).
- u25: a whole-row migration. The clang probe is in drafts/held_u25/clang.txt.

## Process
- Tools are C25's, copied with the folder name changed. Added tools/link27.sh and tools/t3full_p.py.
- LANDING_IN_PROGRESS was absent at every check: setup, locks, each probe, runpair, hobj, link and chain.
- At most two compile jobs ran at once (the paired probes and runpair + hobj).
- Locks: 0x008D99B0 and 0x00972340 were taken before their drafts and released at the end (LOCKS.txt).
- No tracker base was taken, since no row is handed. The proposal's README lists the gates still to run if C27-R1 says land.
- Compile dirs and the rsroot sandbox were cleaned with clean.py.
- No rm, rmdir, sleep, kill, git, or writes outside this folder.
