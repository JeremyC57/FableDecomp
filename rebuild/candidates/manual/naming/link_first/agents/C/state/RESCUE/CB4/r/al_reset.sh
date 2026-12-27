# al_reset.sh KIT ROW...: HEAD text of the rows into in/KIT/src, then allocp2.py
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_cb4_t; K=$1; shift
for a in "$@"; do git show HEAD:$(git ls-files "rebuild/src/compiled/*_$a.cpp") > $L/in/$K/src/$a.cpp; python3 $L/tools/allocp2.py $L/in/$K/src/$a.cpp; done
