# hm.sh VAR ROW...: neqx on renamed copies
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/u4/w7; v=$1; shift; mkdir -p $X/n$v; for a in "$@"; do cp $X/o/$a.$v.obj $X/n$v/$a.obj; done; cd $L/t; python3 $L/t/neqx.py $X/n$v "$@"
