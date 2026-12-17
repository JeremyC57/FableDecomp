# Agent B (PLAN5 round 19): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-19 work in `$S/p4b/r19/`. Earlier notes: PAUSE_STATE_round18.md .. _round1.
Round-19 scripts: gate19.sh / dry19.sh / reset19.sh / dry_check19.sh (worktree wt_p4b19, removed at the pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b19 origin/FullDecomp`, or sed to wt_p4b20). Probe worktree wt_p4b19p (removed;
r19/d/probe19.py hardcodes it). Agents never commit or push (owner rule).

## This round: two kits handed to main (not committed by me)
- **P4B_R18C** (gated at 65164e7d8c, 5 moves split_unknown -> agree_std): caller binders 0x0045BCF2 -> 0x0045BCC1 and 0x00462F50 -> 0x00462F1F
  (declaration respelt to the std template; 00462f50 test supplies an explicit specialization; Leaf line added), `hdr` 0x008B24F0
  (gen r19/gen19.py), `ccp` 0x00B82DF0 (gen18) + 0x00B83C30 pointee CUnprovenPointee_00b83c30 -> CEngineSimulationBase (HAND map-only lines
  r19/c/HAND.tsv). Files r19/c (plan*.tsv, mk19c.py, ed19c.py, build19c.sh).
- **P4B_R19A** (gated at 2754b8e4b9, 6 moves): C6 `pair` kind (gen r19/gen19p.py; plan r19/e/plan.tsv; mk19e.py; build19e.sh):
  0x00673D30 0x00A5AD80 0x00CBA460 0x00CB60F0 0x00A31FD0 0x00A6ED80.
- C6 kit count: R18B 15, R18C 5, R19A 6 (reported to main: all under 30).

## Lessons (cheap checks before a gate)
- Gate 6b: a landed caller that DEFINES its own same-name pick-any copy must be comdat-identical. Precheck: compile the caller (cc14) and
  comdat.py both copies before building. Failed this round: 0x008B2580 (caller 0x008B3180), 0x00A11210 (0x00A13650), 0x00673CF0 (0x00674400).
- RESIDUAL_OK lines are needed for every self respell whose old spelling's text hits other sources (R18B comments, unqualified std text).
- A header that gives T a vptr (CBaseClass) gains vftable / ??_G copies: step 5 / C's vft records (0x00BEDB60, 0x006E1F80, 0x00B0F670).

## C6 LEFT, by reason (no T3 lines)
- 6b caller copy differs: 0x008B2580, 0x00A11210, 0x00673CF0 (caller-unit fix first).
- vft / shared with C: 0x006E1F80, 0x00B0F670 (C's B7 0x0125FEE4); 0x00BEDB60 (no-home ??_G).
- ICF fold, two std names: 0x009B2620.
- Shared caller: 0x005654B0 (0x00568D40 is C's B6c + Codex C10; 0x00566CD0 also binds).
- Caller defines callee in-TU over local element (needs caller-unit kit): 0x006D3770 0x006FB1C0 0x0085DB50 0x0086D530 0x009CA190 0x009E11A0
  0x009EE0A0 0x00AD1990 0x00A95820.
- Header gaps: 0x004B8210 0x005E16F0 0x006FBAE0 0x009E6270 0x00720270 0x0081A1B0 0x00B8EED0 0x0071F180; slow header (>150 s)
  0x00673C60 0x00673CA0 0x0086ABF0 (CRandomAppearanceMorph.h); NEQ 0x006A31D0 0x006EFEC0; plus the r18 list (0x008AC140, 0x00B6BAB0,
  0x00CD25E8 NEQ; 0x00513500 0x005790C3 0x00B31A30 0x007770C0 0x00786E40 0x0050D600 compile errors); 0x007F37E0; CCountedPointer callers
  not agree (0x00534760 0x006EFE10 0x006EFE80 0x0098BFF0 0x00AA8F00 0x00AF0A60 0x00B82CC0).

## Coordinator ruling at the end of round 19 (binding)
- P4B_R19A committed 69c788502b and queued (R18C handed over earlier). The 0x00A31FD0 / 0x00A6ED80 evidence is accepted as two sources;
  if a later census respells their callers to a different T, they follow.
- **Stop opening new C6 T groups.** Keep the byte-equal probed C6 rows (0x00673CF0, 0x008B2580, 0x00A11210 once callers are fixed; 0x009B2620)
  and bundle them into later kits when they fit. 0x006E1F80 / 0x00B0F670 stay LEFT (the coordinator raises them with C).

## Exact next steps
1. **D5b** (862 records; 660 are one family: `CCountedPointer<>` identify_template_argument, the `CUnprovenPointee_<addr>` placeholders,
   e.g. 0x00403CB0 / 0x00405900 / 0x00413310):
   a. Scope how T is identified: the caller's member type (owning class field in ghidra_out/struct_layouts_egor.tsv / the PDB), the PDB
      function list for that class, or a call from a row whose class is agree_pdb.
   b. Identical-COMDAT folding: where one retail body serves several T, the name follows the PDB / caller evidence for that address; two
      equally supported T -> placement_guesses line or LEFT.
   c. One generator, then a pilot kit of >= 15 rows. **Report the pilot's yield to main before scaling.**
   (Precedent: 0x00B83C30 in P4B_R18C: rename the placeholder class in the TU, HAND map-only lines for every inline COMDAT carrying it,
   K lines for each helper binder; the RESIDUAL_OK / 6b lessons above apply.)
2. Then brief item 4: 0x006F5C10 STL-R2, `_M_create_node` 0x005F9E60 / 0x005F9EA5, AddRef opt-in rows 0x006B0780 / 0x00780D20 / 0x007A0630;
   then C5, D7, B8. (C6 containers `list<>` / `_List_base<>` / `__copy<>()` are off per the ruling.)
