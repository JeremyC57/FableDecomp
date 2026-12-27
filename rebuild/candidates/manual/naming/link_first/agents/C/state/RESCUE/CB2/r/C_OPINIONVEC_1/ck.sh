S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_OPINIONVEC_1; export S L FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
bash $L/r/trn.sh C_OPINIONVEC_1 $1 00456ffe; head -1 $R/$1 | cut -c1-120
for p in '00456ffe ??0COpinionSourceDef' '0045702e ??_GCOpinionSourceDef' '0045704a ??1COpinionSourceDef' '004534c4 ??0?$map@W4EOpinion@@' '00453447 ??0?$map@W4EOpinionReactionType'; do set -- $p; python3 $L/tools/eqretail.py $R/e/00456ffe.obj $1 "$(echo "$2" | sed 's/?/\\?/g;s/\$/\\$/g')" 2>/dev/null | cut -c1-150; done
