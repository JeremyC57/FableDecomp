# kitrows.sh KIT: rows of in/KIT that stand in another kit of this lane that is built, gated or in the line too (run before each build), then overlap.py
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; K=$1; n=0
for k in $(cut -f1 $L/line2.txt; ls $L/ready $L/gated); do [ "$k" = "$K" ] || [ ! -f $L/in/$k/rows.txt ] && continue; for r in $(comm -12 <(sort -u $L/in/$K/rows.txt) <(sort -u $L/in/$k/rows.txt)); do
 [ -f $L/in/$k/src/$r.cpp ] && cmp -s $L/in/$k/src/$r.cpp $L/in/$K/src/$r.cpp && s="same text" || s="OTHER TEXT"; echo "$r also in $k: $s"; n=1; done; done | sort -u
