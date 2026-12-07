# Agent BEH57 (2026-12-07): the 54 remaining tier-1 rows (worktree wt_BEH57)
Tools: BEH56's tools/ copied and repointed (agentBEH57 / wt_BEH57 / --claim BEH57); new: vtlist.py (retail vftable dwords + landed names),
gen_b1.py, mkbrun.py (nS1-form run files from a graded batch). Shared vtgate2 / vtnortti / symeq from $S/w23/tools, unpatched.
No git; every grade / compile / pk / vtgate waited on $S/LANDING_IN_PROGRESS. No background job left.

## Running count (of 54)
| state | n | rows |
|---|---:|---|
| landed-ready | 17 | nB1 (8): 00ee90a0 00eea3e0 00eea740 00eeae70 00eebd70 00eec390 00eec750 00eecea0; nS2 (4): 00d2f5f0 00dcbfd0 00e54260 00e62730; nS3 (2): 00d84af0 00ea8690; nM3 (3): 00742730 00742850 007430a0 |
| held (reason) | 3 | 00ee9450 (R52-1 vs the strong 0x00CDD2F0); 00742710 / 00744250 (ctor selves lack the NCreatureMode namespace: class-unit respell) |
| not attempted | 34 | 0073a250 0073a2e0 00743cc0 00743f90 (ctor respell needs landed callers respelt too / IceTroll header chain), CModeNull / CModeBlock / CModeWalkInAllDirections, 25 CAIStateGroup (slot stand-ins, aitri.py), 00cd4a60, 009d8690 |
Ports (not counted in the 54): rS2 = 6 script ctor respells, rM3 = 3 mode ctor respells (R56-3, narrow; RULINGS_NEEDED 3).

## Landing order
1. nB1 (batch form; independent).
2. rS2 (land_scripted), then nS2 and nS3 (batch form; their TABLE_CHANGES bind rS2's new selves). nS2 / nS3 are independent of each other.
3. rM3 (land_scripted; with its T3 re-key, RULINGS_NEEDED 4), then nM3 (batch form).
Every new row needs its manifest line added first (landed-pool format; GOTCHAS beh39). EXPECTED_MOVES_ALL.tsv: rS2 6 + rM3 3 moves, all
agree_unverified -> agree_pdb; the batch runs move nothing.

## Headers
- nS2: CQ_EndGameFocalSitesScript.h, CQ_OpeningGraveyardSecretPassageScript.h, CV_BeardyBaldyScript.h (BEH56's add-only `_ALLOC_DECLS`; NScript
  script headers, BEH set; none in BRIEF_DEF49's set). nS3: none (classes declared in the rows; NEW headers were dropped: they would flag the landed ctor rows under strict headers).
- held/b1_debugcycle: add-only opt-ins on CLevelScriptNoMasterBase.h (NScript base; not in DEF49's set) and CGlobal_DebugCycleThroughSpeechScript.h.

## Findings
- Ego_r gives every CGlobal_ / CExpression_ script class (88 bytes) no member of its own, so Game is CLevelScriptNoMasterBase's (FableWin
  names its ctor; 0x00CDD2F0 is the out-of-line copy every derived Alloc inlines). The landed rows of these classes (ctor, slots, ??_G,
  CExpression_StealScript.h) model CScriptBase + own Game: same bytes. Moving the family to the PDB base needs 0x00CDD2F0 (strong today)
  re-landed as a pick-any COMDAT first; the three landed Allocs that already use the base form (0x00EE9F00 / 0x00EEB730 / 0x00EED060) fail
  a VC7.1 link with 0x00CDD2F0 at HEAD (LNK2005 on ??0CLevelScriptNoMasterBase). Lead in RULINGS_NEEDED.
- VC7.1 /O2 emits the COMDAT of an inline ctor even when every call is inlined; an Alloc that inlines its class ctor therefore defines ??0X.
  For script classes the ctor row and the ??_G row (same retail compiland) already both define it strongly at HEAD; the Option S form
  (owner ctor out of line in the Alloc TU, /Ob2 inlines it) keeps the same LNK2005 set and is the compiland's own form.
- pk_all reports NOADDR for every copy of a new row (no catalog length): use --row-length and --addrs (the landed leaves) to compare.
- The witness / tracker sims matched NEWFILES rows with awk `$1==a`: 00e54260 and 00e62730 both read as the number 0 (scientific notation),
  so two new rows got merged paths and graded NOPRECHECK. Use a string compare (`$1""==a""`); fixed in this workspace's witsim.sh / trksim2.sh.
- Script and mode ctor respells (R56-3) are signature-only: the PDB parameter types, `&thing` / `&game` to the local base, the full Leaf. Each
  ctor's only retail caller was its Alloc (xrefs.py), except 4 mode ctors with landed second callers (NAME_FIXES).
- vtnortti's RETAIL_LONGER at vt+0x14 on the CGlobal_ / CExpression_ tables is the next bound vftable ??_7?$CSpawnedFunc<class> (R56-1).
