# apply.sh : all edits of E4_CALLS_2 in the current tree (BASE = the commit of the texts)
E=$KEEP/CALLS_2; export PYTHONPATH=$E; for s in hdr g1 g2 g3 g4 g5 g6 g7 g8 g9 g10 g11; do python3 $E/$s.py || { echo "FAILED $s"; exit 1; }; done
