NF504 tracker/ (git-free dry runs on the working tree; nothing here writes the repo)
- ns504.py: mkns502.py copy of the tree's naming_status.py (git stubbed, NS_ROOT / NS_OVERLAY); regenerate before each compare.
- anchor_thunk504.py: the item-4 rule patch (applied to ns504.py -> ns504p.py); trackdry504_anchor.sh: its compares and plants.
- mkovl504.py: overlay with catalog lines first, rows, SELF_SYMBOLS, TABLE_CHANGES + HAND_TABLE_CHANGES, keyed DATUM_WITNESSES / EINIT_THUNKS.
- trackdry504.sh <name> <overlay>: A (tree) v B (overlay) -> compare/trkcmp_<name>.txt. fin2 = every batch with the tp hand line; fin = without it.
- trkcmp.py, run_trk.sh: NF503's.
NF506: ns506.py (mkns502.py of the working tree, regenerated before each compare); trackdry505.sh runs ns506.py; mkovl504.py appends a
SELF_SYMBOLS line for a batch row that has none yet. compare/trkcmp_<batch>.txt for V3 V4 V5 D1 D2 F2 F3.
