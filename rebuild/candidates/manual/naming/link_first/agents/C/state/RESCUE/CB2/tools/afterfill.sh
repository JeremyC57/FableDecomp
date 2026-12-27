# afterfill.sh : after main's word that census/cache is full: drop the name lists made from the old one, link the new entries into my copy
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; rm -f $L/r/pairs_*.pkl; cp -lnr $S/census/cache/. $L/cens/census/cache/; bash $L/tools/cenfill.sh; echo "shared $(ls $S/census/cache | wc -l) mine $(ls $L/cens/census/cache | wc -l)"
