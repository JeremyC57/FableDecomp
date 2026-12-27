# pkall.sh ROW: NEQ copies of q/ROW.n.obj
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; source $L/cb.sh; cd /tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t
python3 -I -B $LT/pk_all/pk_all.py $L/q/$1.n.obj $1 "--leaf=$(grep "^$1=" $L/in/*/names.txt | head -1 | cut -d= -f2- | grep . || grep "^$1" rebuild/oracles/self_symbols.tsv | cut -f2)" --tsv --nohome=rebuild/oracles/nohome_copies.tsv --reach-vtables --class-tables | grep NEQ | cut -c1-200
