# lm.sh KIT...: local_models.py on the draft (in/KIT/src and in/KIT/hdr), read only, before the build
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_coord
for k in "$@"; do d=$L/tt/lm/$k; rm -rf $d; mkdir -p $d/stage
 for f in $L/in/$k/src/*.cpp; do g=$(ls rebuild/src/compiled/*/*/*_$(basename $f)); mkdir -p $d/stage/$(dirname $g); cp $f $d/stage/$g; done
 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $d origin/FullDecomp-C; rm -rf $d; done
