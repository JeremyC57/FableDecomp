S=/tmp/claude-0/s/912842151751/scratchpad; R=$S/lanes/CB2/r/C_SHADERBASE_1
. $S/lanes/CB2/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; R=$S/lanes/CB2/r/C_SHADERBASE_1
for p in $R/ds/part_*; do flock -w 9000 $S/lanes/trial.lock nice -n 19 python3 $S/lanes/CB2/tools/defscan.py $R/ds $p '^\?\?(0|1|_G|_E)CShaderBase@@' ; done; echo DS_ALL_DONE
