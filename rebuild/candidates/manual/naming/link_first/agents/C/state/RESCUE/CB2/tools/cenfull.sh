# cenfull.sh TREE : CB1's t/censusfull.py on TREE's HEAD: exit 1 when a row's present text has no entry in census/cache (main, 2026-12-27)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB1 W=$1 CENSUS_CACHE=$S/census/cache PYTHONDONTWRITEBYTECODE=1 python3 $S/lanes/CB1/t/censusfull.py $S/lanes/CB2/tmp/censusmiss.txt
