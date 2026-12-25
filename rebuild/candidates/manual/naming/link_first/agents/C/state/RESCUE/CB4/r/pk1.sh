L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; source $L/cb.sh; cd /tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t
for w in h n; do echo "-- $1 $w"; python3 -I -B $LT/pk_all/pk_all.py $L/q/$1.$w.obj $1 "--leaf=$2" --tsv --nohome=rebuild/oracles/nohome_copies.tsv --reach-vtables --class-tables | grep "NEQ\|$3" | cut -c1-200; done
