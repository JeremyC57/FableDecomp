# cc.sh SRC OBJ FLAGS..
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; R=$N/w/tw2; s=$1 o=$2; shift 2
cp $s $R/rebuild/src/compiled/00/cb/zz_ime_trial.cpp; cd $R; FABLE_ROOT=$R FABLE_REPO=$R C32X_TOOLSET= nice -n 12 python3 -I -B $W/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/rebuild/src/compiled/00/cb/zz_ime_trial.cpp $N/$o "$@" < /dev/null
