# draftbase.sh KIT.. : do the draft's header and row patches still apply to HEAD (wt_cb2_h), and is each file they were made from the text of HEAD
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h
for k in "$@"; do R=$L/r/$k; b=""; for f in $(cd $R/hd/a 2>/dev/null && find . -type f); do git show HEAD:${f#./} 2>/dev/null | cmp -s - $R/hd/a/$f || b="$b $(basename $f)"; done
 c=""; for p in $R/patches/*; do [ -f "$p" ] && { git apply --check $p 2>/dev/null || c="$c $(basename $p)"; }; done
 git apply --check $R/more.patch 2>/dev/null && m=ok || m=FAILS
 echo "$k header patch $m; headers changed at HEAD:${b:- none}; row patches that fail:${c:- none}"; done
