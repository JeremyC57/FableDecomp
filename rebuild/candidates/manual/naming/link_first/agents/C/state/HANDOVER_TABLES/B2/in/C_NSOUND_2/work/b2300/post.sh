# post.sh: readers of the headers in the frozen tree, those whose text differs compared by object, and the kit's rows against the newest head FullDecomp-B
S=SCRATCH;L=$S/lanes/CD2; cd $L; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"
$Q bash d4/readers2.sh C_NSOUND_2 n2 > n2/readers.log 2>&1; sed -n 's/^rows that differ: //p' n2/readers.log | tr ' ' '\n' | grep -o '[0-9a-f]\{8\}' | sort -u > n2/rdlist.txt
$Q bash -c "source $L/ht.sh >/dev/null; S=$S; L=$L; export S L FABLE_EXE; cd $L; python3 d4/rdcmp.py n2 $L/n2/rdlist.txt" > n2/rdcmp.log 2>&1
$Q bash d4/headtry.sh n2 FullDecomp-B > n2/headtry.log 2>&1; echo POSTDONE
