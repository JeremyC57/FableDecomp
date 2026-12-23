cd /opt/fable_lane/p9_b4; exec 8>w2.lock; flock 8; source ../p9_b4.env; export S W FABLE_ROOT=$PWD/w2; bash tools/throw.sh | tail -1
( cd w2; python3 ../k_v3/edit.py && python3 ../tools/apply.py ../k10/rows_v3.txt ); python3 k10/fin1.py $(cat k10/rows_v3.txt); git -C w2 checkout -q -- rebuild
python3 x/hg.py $(cat k10/rows_v3.txt)
python3 tools/mkkit.py k_v3 k10/rows_v3.txt k_v3/homes.txt B4V3; python3 k_v3/mk.py; cut -c1-160 k_v3/HAND.tsv
