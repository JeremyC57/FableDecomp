# BEH57 run nS2 (batch form, R56-2): 4 new tier-1 level-script Allocs on the respelt ctors (lands AFTER rS2)
Rows (BEH56 held/s1_ctorself, regraded here unchanged): 0x00D2F5F0 CQ_EndGameFocalSitesScript, 0x00DCBFD0 CQ_OpeningGraveyardSecretPassageScript,
0x00E54260 CV_BeardyBaldyScript, 0x00E62730 CV_BodyGuardScript. Each self = the bound PDB spelling (Ego_r + FableWin), witness 0x00CD52D0.
Shape: push size; operator new; null check; push game; push data; call <ctor>; ret (__fastcall: data in ecx, game in edx).
- Headers (BEH56's add-only `_ALLOC_DECLS` opt-ins, the nf88 form; EndGame's two static asserts pinned with FABLE_STATIC_ASSERT_AT): the three
  are byte-identical between the worktree and the repo. hdrcheck2: every pre-existing macro `=same`; the new Graveyard macro reads DIFF (its
  own opt-in). Includer proof: 35 includers, 35 SAME. BodyGuard needs no header change (its header declares Alloc + ctor).
- TABLE_CHANGES: 4 adds, each PDB ctor -> its ctor address, witness = the Alloc. These spellings equal rS2's new selves, so land rS2 first.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 4 / 4 (logs/vland_strict.log).
- Relocation symbols (logs/relocs.txt): operator new 0x00BFEA1A and the PDB ctor (in Ego_r + FableWin; Graveyard FableWin) only.
  objcheck9 (with rS2's SELF_SYMBOLS as extra): bad 0 of 4. vtgate2: GATE2 OK (no vftable emitted).
- pk_all (--row-length): EQ 0 / NEQ 0; the only other defined symbol is the nf88 anonymous-namespace helper GetScriptAlloc (NOADDR, TU-local).
- Link (logs/LINK_R52.txt): the 4 objects with the 6 rS2 objects: 0 LNK2005, and the PDB ctor references resolve to rS2's definitions.
- Tracker + witness simulated on HEAD + rS2 + nS2 (logs/sim_rS2_nS2/): the moves are exactly rS2's 6 (nS2 adds none; EXPECTED_MOVES.tsv
  empty); multi-target 22 -> 22. Witness: 10 / 10 RELOCATION_MATCH; control 6 / 6 table lines reproduced (the 4 adds included), 0
  NOT_REPRODUCED; the 4 rows missing a pair are rS2's ctor rows (their own ??_7, HEAD gap; DERIVED_not_applied.tsv).
- Tool fix (BEH57): witsim.sh / trksim2.sh matched NEWFILES with awk `$1==a`, which compares 00e54260 and 00e62730 as the number 0; now a
  string compare.
