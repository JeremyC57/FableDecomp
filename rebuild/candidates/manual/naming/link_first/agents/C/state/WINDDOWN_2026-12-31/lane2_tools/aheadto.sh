# aheadto.sh FULLSHA : moves the ahead tree to a head and measures it anew (lanes/ahead/README.md "Once for each head"); the caller holds two.lock
A=/tmp/claude-0/s/912842151751/scratchpad/lanes/ahead; S=/tmp/claude-0/s/912842151751/scratchpad; H=${1:?}; cd $A/t || exit 1; . $S/wine/env.sh >/dev/null 2>&1; S=/tmp/claude-0/s/912842151751/scratchpad
git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest ghidra_out tools; cp /home/user/FableDecomp/.git/shallow .git/shallow 2>/dev/null
git checkout -q --detach $H || { echo "AHEADTO STOP checkout"; exit 1; }
python3 -B $A/pairs0.py && python3 -B tools/decomp_pipeline/naming_status.py --out $A/trk0 --dump-rec $A/base.json 2>&1 | tail -1 | cut -c1-200; echo "AHEADTO $(git log -1 --format=%h) $(date +%T)"
