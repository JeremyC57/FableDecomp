#!/bin/bash
# F6 test runner (TH1). Scratch only: kit inputs f6/ki, outputs f6/out (patched tool) and f6/out_stock (stock tool); wt_mc1 is reset by each build.
# C: an existing --hthin kit (TH1_THIN_1's 24 homes, no HAND file) built by the stock and the patched tool: identical output.
# A: the F6 homes (43 TH1 rows + P3's 008fe93b): pass 1 stock, no HAND (leaf equality fails), relpair_th1.py -> HAND.tsv, pass 2 patched.
# B: wrong pairs on homes that A proved: (1) a wrong new name, (2) a wrong address target, (3) a new name the callee would gain.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; F=$S/th1/f6; T=$S/th1/tools; cd $F
export TH1_KI=$F/ki
b() { # NAME stock|f6 -> log
  if [ $2 = f6 ]; then TH1_RB=$F/naming_batch/respell_batch.py TH1_OUT=$F/out bash $T/hthin_x.sh $1 > logs/$1.$2.log 2>&1
  else TH1_OUT=$F/out_stock bash $T/hthin_x.sh $1 > logs/$1.$2.log 2>&1; fi
  grep -E "^AT=|^build:|LEFT lines|BUILD_FAILED" logs/$1.$2.log | cut -c1-300; }
fr=$(df --output=avail -BM / | tail -1 | tr -dc 0-9); [ $fr -lt 4400 ] && { echo DISK_STOP; exit 1; }
case $1 in
C) rm -rf ki/TH1_F6T_C; mkdir -p ki/TH1_F6T_C; cp $S/th1/kits_in/TH1_THIN_1/{HTHIN.tsv,DECL.tsv,DESCRIPTIVE.add,POST_BUILD.sh} ki/TH1_F6T_C/
   b TH1_F6T_C stock; rm -rf ki/TH1_F6T_C/_work; b TH1_F6T_C f6; rm -rf ki/TH1_F6T_C/_work
   diff -r out_stock/TH1_F6T_C out/TH1_F6T_C > logs/C.diff; echo "TEST_C diff lines: $(wc -l < logs/C.diff) (0 = identical kit output)";;
A1) b TH1_F6T_A stock; python3 $T/relpair_th1.py ki/TH1_F6T_A > ki/TH1_F6T_A/relpair.out 2> logs/A.relpair.err
   { printf 'owner\told\tnew\ttarget\n'; grep -v '^#' ki/TH1_F6T_A/relpair.out; } > ki/TH1_F6T_A/HAND.tsv
   cp out_stock/TH1_F6T_A/LEFT.tsv logs/A1.LEFT.tsv; echo "TEST_A1 stock: proven $(grep -c . out_stock/TH1_F6T_A/SELF_SYMBOLS.tsv), HAND lines $(($(wc -l < ki/TH1_F6T_A/HAND.tsv)-1)), notes $(grep -c '^#' ki/TH1_F6T_A/relpair.out)";;
A2) rm -rf ki/TH1_F6T_A/_work.p1; mv ki/TH1_F6T_A/_work ki/TH1_F6T_A/_work.p1; b TH1_F6T_A f6; cp out/TH1_F6T_A/LEFT.tsv logs/A2.LEFT.tsv
   echo "TEST_A2 patched: proven $(grep -c . out/TH1_F6T_A/SELF_SYMBOLS.tsv)";;
B) b TH1_F6T_B f6; cp out/TH1_F6T_B/LEFT.tsv logs/B.LEFT.tsv; echo "TEST_B patched: proven $(grep -c . out/TH1_F6T_B/SELF_SYMBOLS.tsv 2>/dev/null)"; cut -f1,5 logs/B.LEFT.tsv | cut -c1-260;;
esac
echo "F6_TEST_$1_DONE $(date -u +%T) tree lines $(git -C $S/wt_mc1 status --porcelain | wc -l)"
