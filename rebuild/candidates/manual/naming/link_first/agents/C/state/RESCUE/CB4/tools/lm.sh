# lm.sh KIT...: local_models.py on in/KIT/src before a build (throw-away stage tree)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; source $L/cb.sh; source $L/n.sh; cd $S/wt_cb4_t
for K in "$@"; do D=$L/r/lm_$K; rm -rf $D; for r in $(cat $L/in/$K/rows.txt); do f=$(git ls-files "rebuild/src/compiled/*_$r.cpp"); mkdir -p $D/stage/$(dirname $f); cp $L/in/$K/src/$r.cpp $D/stage/$f; done; python3 $LT/coordinator/kit/local_models.py $D | grep -v "^REVIEW.*also in *$" | cut -c1-230; rm -rf $D; done
