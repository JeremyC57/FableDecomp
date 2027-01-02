# mk.sh KIT N : the kit folder from w/UN/KIT (all, MV.tsv, ts3, TESTS.tsv) and the build, log w/T7/runN.log
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP S; k=$1
awk -F'\t' '$2=="unit"&&$6=="new"{print $1 "\tonly its test changes; the source stays; no name of the row changes"}' w/UN/$k/TESTS.tsv > $S/keep/ED6/F7/modelonly_$k.tsv
$PY -B $S/keep/ED6/F7/mkkit.py $k w/UN/$k/MV.tsv w/UN/$k/all w/UN/$k/ts3 | tail -1; : > w/T7/run$2.log; bash w/UN/trun.sh $k $2
