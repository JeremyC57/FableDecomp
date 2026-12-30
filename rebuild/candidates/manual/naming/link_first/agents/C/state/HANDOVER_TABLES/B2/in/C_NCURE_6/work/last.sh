S=SCRATCH; L=$S/lanes/CB3; N=$L/nc6; rm -f $N/last.done
bash $N/co.sh; bash $N/uc.sh; bash $N/tst/post.sh; rm -f $N/ck/done; bash $N/chk.sh C_NCURE_6 nc6/ck > $N/chk6.log 2>&1
until [ -f $N/ck6b/done ]; do sleep 5; done; mkdir -p $N/ck6b_1; cp $N/ck6b/* $N/ck6b_1/; echo LAST > $N/last.done
