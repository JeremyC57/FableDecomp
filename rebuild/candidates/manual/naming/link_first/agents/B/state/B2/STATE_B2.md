# STATE_B2 (producer B2, account B link-first: group 2 + group 3 of B_LIST.tsv)
Progress ledger per address: $S/p9_b2/progress.tsv (done / kit / prep / held / defer + reason). Survey: g2_survey.tsv.

## Done (gated, handed back; see HANDBACK.log)
- B_ANONNS_1 (group 3) landed 57863e8cdb. B_WATERBUF_1 (group 3) committed cb921fb88a. B_FRAMEDATA_1 committed a773166e21.
- B_PICKHOME_1 (8 rows, 7 clears) committed d42413bf57 (queued). B_FRAMEDATA_2 (009fdbe0) PASS 74ca15ec99. B_LANDTREE_1 (3 clears) PASS 12a01c1522.
- Group 3: complete (0098eff0 dropped: not group 3 at HEAD).

## In flight (see HANDBACK.log for the passed ones)
- B_LOOKAT_1 (k8) PASS 9e84bc4e2c (4 rows).
- B_SURFLOCK_1 (k9) PASS 2e20e26804 (009f3520 + GetDimensions home 009f2f90).
- 009c6d60 /d2inlT114 follow-up (main's request): source ready in k13/src; blocked (R-B2-2: respell_batch has no flag-change route).

## Method
Self respell onto shared header with PDB spelling; pick-any copies elsewhere => rule-3 home form (a) inline+helper / (b) header inline +
helper; strong home + pick-any copy = LNK2005 (gate 6b catches it). A binder's same-TU stand-in body (IPA) can be replaced by a header
noinline-inline body (the CSurface Lock pattern) when such a body exists.

## Held / deferred (reasons in progress.tsv)
- 009e3800 (R-B2-1 addend; ADDEND_HOLDS.tsv). 00a9b030/00a9b0c0, 00a059e0, 0095d4c0, 00ac0e50/00ac0ee0: same-TU IPA stand-ins in the
  binder (declaration-only DIFFERs); need noinline-inline real bodies on headers + pick-any homes.
- 009fc5c0, 00aa8490, 00929e60: virtual-dtor respells on raw local models; need class ports (vtable/??_G copies).
- ICF-folded template members (00a44930/00a44a70/00a44a80/00a44c20 vector<T*>, fill<T>...): one address, many names; skipped.

## Next
Resume: remaining split_fixable (~85, mostly template/IPA/class-port shapes), then split_unknown (~240).

## Stop point (2026-12-20 ~11:52Z, context nearly full)
INFLIGHT ($INFLIGHT) holds the uncollected kits' addresses (B_FRAMEDATA_2, B_LANDTREE_1, B_LOOKAT_1, B_SURFLOCK_1); clear each once main collects it.
Worktree $W clean at origin/FullDecomp. Parked: 009c6d60 (B_DESTROYAUX_1 hand kit after A lands B_PICKHOME_1; src k13/src).

## Saved to the repo (main, 2026-12-20)
B2 has stopped. Its build trees k1-k12, `x` (a sparse copy of the tree used by cc.sh/try.sh) and `gate` were deleted from scratch after
main collected all 8 kits; k13 (parked 0x009C6D60 source) stays in `$S/p9_b2/k13`. The tools here source `$B_ENV` (the producer env file);
cc.sh/try.sh expect `$S/p9_b2/x`, which must be recreated before use.
