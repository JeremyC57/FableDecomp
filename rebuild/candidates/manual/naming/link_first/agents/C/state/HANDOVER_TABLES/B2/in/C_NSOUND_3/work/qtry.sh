S=SCRATCH;L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH;L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n3
for r in 00c4b270 00c4b300; do sed "s#/n3/t#/n3/q#" cc.sh > q/cc.sh; bash q/cc.sh src/$r.cpp q/o/$r.obj $(awk -F'\t' -v r=$r '$1==r{print $2}' flags.tsv); python3 $L/x5/fn.py q/o/$r.obj $r "$(awk -F'\t' -v r=$r '$1==r{print $2}' names.tsv)"; done
