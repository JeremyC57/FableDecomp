# Pool (3) identity table (agent B, PLAN4 round 3; no build). Tip 4edda0ff0a.
Tool: p3_identity.py WT ../scr/REPOOL.tsv OUT, with DPANCH=out_excl/ANCHORS.tsv (anchor502's DP with every P3 key removed: EXCL=excl.txt).
Placement: anchors = non-P3 initializer rows whose datum key names one Ego_r proc (plus DP KEY_MATCH rows); BRACKET = gap-free equal
count between two anchors, every pair in the 0.67-1.5x size band (order only); NEAR = one step from an anchor, same object, exact size
(order only); KEYED_IN_BRACKET / KEYED_ORDER_IN_BRACKET = the current name's proc lies inside the bracket (key assisted; x_vs_cur=same is
by construction). PROVEN = FableWin has the proc in the same object basename at the same ordinal, and the place is pinned (BRACKET, or X
unique in Ego_r and FableWin, or keyed order). REVERSED_BRACKET (jL > jR) and far walks are open.
Counts (197): PROVEN 112 (order_only 30, key_assisted 82); PLACED_UNPINNED 7; UNPLACED 77 (GAP 40, REVERSED 29, KEYED_AMBIG 8);
NOT_IN_RUN 2 (function-local statics 0x006B3E60 ThemeWeights, 0x0070D940 sorted_combination_anims: out of pool).
Outcome of the PROVEN: named_no_pdb_symbol 100 (no name set holds a data symbol for X: anonymous-namespace and std-typed statics;
egod_names() drops @std@@), respell_to_pdb_symbol 10 (all egod-only, one-PDB), pdb_symbol_other_anon_hash 2 (hit_pos, hit_dir).

## R10 rerun (own name withheld; P3_IDENTITY.tsv columns r10_status, name_source, name_basis)
WITHHOLD=1: a row is pinned only by order (BRACKET / NEAR); passes that add order-proven rows as anchors converge at once (28 + 4).
r10_status: proven_order_only 32, consistent_key_assisted 79, open 86. name_source (descriptive_names basis): of the 32 proven, 6 names
came from the Ego_r proc list (one source counted twice before R10), 14 style guesses, 12 with no descriptive line.
Proven 32 by shape: 17 anonymous with X unique in both PDBs and X == current name; 8 anonymous, X not unique; 3 class statics and
2 anonymous with an egod data symbol; 2 globals whose current name differs (HACK_GameInfoString, GVertexShaderConstantLayoutEmpty).
