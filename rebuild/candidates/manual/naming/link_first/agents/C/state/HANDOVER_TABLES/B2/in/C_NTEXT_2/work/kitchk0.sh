# kitchk0.sh: kitchk.sh for a kit without a header: the readers do not matter, the rest is the same
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh>/dev/null; export S L FABLE_EXE; [ ! -d $L/in/C_NTEXT_2/hdr ] || { echo "the kit has headers"; exit 1; }
exec 7>$S/lanes/build.lock; flock 7; cd $S/wt_cd2 || exit 1; [ -z "$(git status --short)" ] || { echo "tree not clean"; exit 1; }; git checkout -q --detach $(cat $L/nt2/commit.txt); git log -1 --oneline | cat; bash $S/research/censuscheck.sh $S/wt_cd2 | tail -1; bash $L/nt2/chk.sh 2>&1 | tail -16 | cut -c1-330; echo KITCHKDONE
