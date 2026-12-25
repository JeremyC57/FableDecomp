# since.sh KIT.. : files of the kit (rows, headers) that changed between the draft base 459f40936f and origin/FullDecomp-C
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; G="git -C $S/wt_cb2_g"; $G diff --name-only ${B:-459f40936f} origin/FullDecomp-C -- rebuild/include rebuild/src/compiled rebuild/tests > $L/r/since.txt
for K in "$@"; do R=$L/r/$K; { for a in $(cat $R/in.txt); do grep "_$a\(_test\)\?.cpp$" $L/r/since.txt; done; for h in $(cd $R/inc && ls */*.h); do grep "include/$h$" $L/r/since.txt; done; } | sed "s/^/$K /"; done; echo "changed files $(wc -l < $L/r/since.txt)"
