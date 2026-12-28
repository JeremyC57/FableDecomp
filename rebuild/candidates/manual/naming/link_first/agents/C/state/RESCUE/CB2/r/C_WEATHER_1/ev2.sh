R=$(dirname $(readlink -f $0)); s(){ grep -v "differing 0 " | awk '{printf "%s:%s ", $1, ($7=="differing"?$8:$6=="differing"?$7:"?")}'; echo; }
for t in 93 118 150 507 1000 1300; do echo -n "[T$t + the two HEAD forces] not equal: "; bash $R/w.sh $R/u/wn.cpp $R/inc6 /DPD /DPE /d2inlT$t | s; done
for d in "/DPA" "/DPB" "/DPC" "/DPA /DPB" "/DPA /DPC" "/DPB /DPC"; do for t in 93 118; do echo -n "[T$t $d + the two HEAD forces] not equal: "; bash $R/w.sh $R/u/wn.cpp $R/inc6 /DPD /DPE $d /d2inlT$t | s; done; done
