R=$(dirname $(readlink -f $0)); s(){ grep -v "differing 0 " | awk '{printf "%s:%s ", $1, ($7=="differing"?$8:$6=="differing"?$7:"?")}'; echo; }
for d in "" "/DPD /DPE" "/DPA /DPB /DPD /DPE" "/DPA /DPC /DPD /DPE" "/DPB /DPC /DPD /DPE" "/DPA /DPB /DPC /DPE" "/DPA /DPB /DPC /DPD" "/DPA /DPB /DPC" "/DPA /DPB /DPC /DPD /DPE"; do echo -n "[$d] not equal: "; bash $R/w.sh $R/u/wn.cpp $R/inc6 $d | s; done
for t in 60 93 100 120 150 200 250 304 400 507 700 1000 1300; do echo -n "[T$t, no forced inline] not equal: "; bash $R/w.sh $R/u/wn.cpp $R/inc6 /d2inlT$t | s; done
