S=SCRATCH; L=$S/lanes/CB3; N=$L/nx1; while ! grep -q ALL3 $L/sh2/nx1/done3 2>/dev/null; do sleep 10; done
bash $N/uc.sh > $N/uc.log 2>&1; bash $N/retail.sh $L/nv/vtp/C_NTEXT_1/n > $N/retail.log 2>&1; bash $N/ct.sh > $N/ct.log 2>&1; bash $N/hp.sh > $N/hp.log 2>&1; bash $N/trk.sh > $N/trk.out 2>&1; echo AFTERDONE >> $N/ct.log
