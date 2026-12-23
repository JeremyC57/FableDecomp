# after krk landed and hh/ of 00c74360 00c74450 00c74480 is refreshed: mkkit for the 24 function rows, then the funclet rows' lines
K=/opt/fable_lane/p9_b7/krv; F="012164e0 01216500 01216520 01216540 01216560 01216580 012167f0 01216810 00c75a00 00c77470"
python3 $K/mkkit.py $K $K/hh $(grep -v "^012\|00c75a00\|00c77470" $K/A.txt) | tail -8
for a in $F; do printf '%s\t??0CVtable_012bf050@@QAE@XZ\t??0CReverbDspProcessor@@QAE@XZ\t00c74420\n%s\t??1CVtable_012bf050@@UAE@XZ\t??1CReverbDspProcessor@@UAE@XZ\t00c74450\n' $a $a >> $K/HAND.tsv; printf '00c74450\tB7\tbinder\tbinder\thand_port\t??1CReverbDspProcessor@@UAE@XZ\t%s\t\n' $a >> $K/KIT.tsv; done
# 012167d0 (parent 00c74360): the parent's lines as binders, as in B_REVERB_1
grep -P '^00c74360\t' $K/HAND.tsv | sed 's/^00c74360/012167d0/' >> $K/HAND.tsv.d; cat $K/HAND.tsv.d >> $K/HAND.tsv; awk -F'\t' '{print $4"\tB7\tbinder\tbinder\thand_port\t"$3"\t012167d0\t"}' $K/HAND.tsv.d >> $K/KIT.tsv; rm $K/HAND.tsv.d
wc -l $K/HAND.tsv $K/KIT.tsv
python3 /opt/fable_lane/p9_b7/tools2/ehhand.py /opt/fable_lane/p9_b7/krv
sed -i '/^00c77470\t??0CVtable_012bf050/d' /opt/fable_lane/p9_b7/krv/HAND.tsv
for q in "00c77410 ?StartBlend@CVtable_012bf0c8@@QAEXXZ" "00c77430 ?StopBlend@CVtable_012bf0c8@@QAEXXZ"; do set -- $q; printf '%s\tB7\tself\tself\thand_port\t%s\t%s\t\n' $1 $2 $1 >> /opt/fable_lane/p9_b7/krv/KIT.tsv; done
