# iproof.sh PATCH OUT HEADER.. : inclproof.sh against the HEAD of wt_cb2_g
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/lanes/CB2/n.sh; unset GIT_WORK_TREE GIT_INDEX_FILE GIT_DIR; export GIT_DIR=$(git -C $S/wt_cb2_g rev-parse --absolute-git-dir); echo "HEAD $(git --git-dir=$GIT_DIR log -1 --format=%h)"
exec bash $L/tools/inclproof.sh "$@"
