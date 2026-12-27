# newhdr_local.sh KIT : classes whose shared header is new in the kit and that a text or test of the kit still models itself (header policy of steps 1 to 4; first case C_PGUI_1 0043b570, 2026-12-27)
S=/tmp/claude-0/s/912842151751/scratchpad; R=$S/lanes/CB2/r/$1; n=0
for f in $(ls $R/inc/engine 2>/dev/null | grep '\.h$'); do git -C $S/wt_cb2_h cat-file -e HEAD:rebuild/include/engine/$f 2>/dev/null && continue; x=${f%.h}; c=${x##*_}
  g=$(grep -nE "^ *(class|struct) +$c\b[^;(]*\{" $R/e/*.cpp $R/et/*.cpp 2>/dev/null); [ -z "$g" ] || { echo "NEWHDR_LOCAL $1 $c: $(echo "$g" | cut -c1-200)"; n=$((n+1)); }; done; echo "NEWHDR_LOCAL $1 open $n"
