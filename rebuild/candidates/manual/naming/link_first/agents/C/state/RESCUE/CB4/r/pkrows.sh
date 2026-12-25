# pkrows.sh KIT: pkall of all rows, output r/KIT.pk.tsv
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; : > $L/r/$1.pk.tsv
for r in $(cat $L/in/$1/rows.txt); do while pgrep -f "CB4/tools/(preb|sd_cb|gates_t|post_cb|chain_hdr|presha)" >/dev/null; do sleep 10; done; nice -n 19 bash $L/r/pkall.sh $r | sed "s/^/$r\t/" >> $L/r/$1.pk.tsv; done; echo PKDONE >> $L/r/$1.pk.tsv
