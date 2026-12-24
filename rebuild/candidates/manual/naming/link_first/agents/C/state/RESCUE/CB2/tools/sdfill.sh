# sdfill.sh KIT BASE : sdcache/KIT_BASE from all caches of older bases and of my other kits (sdcarry.py: only rows whose source, headers and flags did not change); rows that include another row's file are left out,
# because such an object may come from a kit's text. For kits without a header edit.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=${1:?}; B=${2:?}; O=$L/sdcache/${K}_$B; mkdir -p $O
for d in $(ls -d $L/sdcache/*_* | xargs -n1 sh -c 'echo $(ls $0 | wc -l) $0' | sort -n | awk '$1>50{print $2}'); do b=${d##*_}; [ $d = $O ] && continue
  if [ $b = $B ]; then cp -n $d/*.obj $O/ 2>/dev/null; else python3 $L/tools/sdcarry.py $K $d $b $B > /dev/null; fi; done
git -C $S/wt_cb2_g grep -l '#include *"../src/compiled' $B -- rebuild/src/compiled | grep -oE "[0-9a-f]{8}\.cpp" | cut -c1-8 | while read a; do rm -f "${O:?}/$a.obj"; done
echo "sdfill $K $B $(ls $O | wc -l)"
