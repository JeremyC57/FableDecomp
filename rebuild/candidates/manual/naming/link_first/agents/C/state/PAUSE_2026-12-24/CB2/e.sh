export S=/tmp/claude-0/s/912842151751/scratchpad
source $S/lanes/CB2.env
export S=/tmp/claude-0/s/912842151751/scratchpad PL=/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/plans LT=$W/tools/decomp_pipeline/linux_lane/lane_tools FABLE_EXE=${FABLE_EXE:-}
unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE GIT_OPTIONAL_LOCKS HT   # n.sh and g.sh set them after sourcing this file
export CENSUS_CACHE=$S/lanes/CB2/cens/census/cache   # own copy (hard links to the shared one + rows changed since, tools/cenfill.sh)
export FABLE_CENSUS_CACHE=$CENSUS_CACHE
