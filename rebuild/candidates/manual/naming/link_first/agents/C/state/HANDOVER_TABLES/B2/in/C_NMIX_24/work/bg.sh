# bg.sh LOG CMD..: in the background, end word BGDONE
S=SCRATCH; cd $S/lanes/CD2/x24; l=$1; shift; nohup bash -c '"$@"; echo BGDONE' x "$@" > $l 2>&1 </dev/null &
