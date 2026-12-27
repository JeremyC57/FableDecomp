# apply.sh : all edits of E4_STATICS_1 in the current tree (cwd = tree, BASE = commit of the texts)
E=$KEEP/STATICS_1; python3 $E/hdr.py CTexture.h && for s in s1 s2 s3 hov k5 hdrs; do python3 $E/$s.py || { echo "FAILED $s"; exit 1; }; done
