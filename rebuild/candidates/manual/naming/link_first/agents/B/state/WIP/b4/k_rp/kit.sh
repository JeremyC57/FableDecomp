cd /opt/fable_lane/p9_b4; exec 8>w2.lock; flock 8; source ../p9_b4.env; export S W FABLE_ROOT=$PWD/w2; bash tools/throw.sh | tail -1
python3 x/hg.py $(cat k10/rows_rp.txt)
( cd w2; python3 ../tools/apply.py ../k10/rows_rp.txt ); python3 k10/fin1.py $(cat k10/rows_rp.txt); git -C w2 checkout -q -- rebuild
python3 tools/mkkit.py k_rp k10/rows_rp.txt k_rp/homes.txt B4RP; python3 k_rp/mk.py; cut -c1-200 k_rp/HAND.tsv
