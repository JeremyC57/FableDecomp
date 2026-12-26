# apply.sh : all edits of E4_STATICS_2 in the current tree (cwd = tree, BASE = commit of the texts)
E=$KEEP/STATICS_2; python3 $E/hdr.py CAFile.h CCRCSymbolMap.h && for s in k1 k2 k3 k4 k6; do python3 $E/$s.py || { echo "FAILED $s"; exit 1; }; done
