# compall.sh ROWSFILE : HEAD text of the rows (origin/FullDecomp) compiled in the small tree, objects in $L/try
cd $L/w2; export BASE=origin/FullDecomp; for a in $(cat $1); do bash $L/tools/w2get.sh $a >/dev/null 2>&1; bash $L/tools/try2.sh $a >/dev/null 2>&1; done; echo COMPALL_DONE
