# linecheck.sh: every file that the build line names, looked up in the trees of CB3 (read only)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; K=${1:-C_CTCPHYS_1}; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
echo "W=$W RS=$RS N=$N S=$S EXE=$FABLE_EXE FC=$FC KITS=$KITS"
O=$(git show origin/FullDecomp-C --no-patch --format=%h); echo "origin/FullDecomp-C $O, wt_cb3 $(git rev-parse --short=10 HEAD), wt_cb3_t $(git -C ${W}_t rev-parse --short=10 HEAD)"
cd $L/tools; seen=" "; todo="chain_hdr.sh mk.sh preb.sh sd_cb.sh finkit.sh"
while [ -n "$todo" ]; do n=; for f in $todo; do case "$seen" in *" $f "*) continue;; esac; seen="$seen$f "
  [ -f $f ] || { echo "MISSING tools/$f"; continue; }
  for p in $(grep -v '^ *#' $f | grep -oE '(\$[A-Z]+|/tmp/claude-0)[A-Za-z0-9_./-]*\.(py|sh|tsv|json|pkl|env)|\$(S|RS|N|LT|LC|KT)/[A-Za-z0-9_./-]+' | sort -u); do q=$(eval echo "$p" 2>/dev/null); case "$p" in *'$K'*|*'$D'*|*'$I'*|*'$O'*|*'$V'*|*'$T'*|*'$X'*|*'$G'*) continue;; esac; case "$q" in "$L"/tools/*) n="$n $(basename $q)";; esac; [ -e "$q" ] || [ -e "$W/$q" ] || echo "NOT THERE  $f: $p -> $q"; done
  grep -noE '(CB[124]|CD2|wt_cb[0-9a-z_]*|wt_coord|wt_gen|wt_cd2[a-z_]*)[^ ]{0,40}' $f | grep -v "CB3\|wt_cb3" | sed "s/^/OTHER LANE $f:/"
done; todo="$n"; done; echo "read:$seen"
