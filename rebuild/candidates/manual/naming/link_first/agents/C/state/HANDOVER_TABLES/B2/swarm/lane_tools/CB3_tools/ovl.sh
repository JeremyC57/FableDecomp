# ovl.sh KIT: overlap.py with account C (RS1 + the default folders) from wt_cb3_n; OVERLAP_OK, or the lines that name a row or shared header of the kit
source SCRATCH/lanes/CB3/n.sh; cd $W; K=$1; python3 $W/rebuild/candidates/manual/naming/link_first/name_risk/research/overlap.py C RS1 RS2 RS3 RS5 RS6 > $L/ovl.txt 2>$L/ovl.err; [ $(wc -l < $L/ovl.txt) -ge 1 ] || { echo "overlap.py failed: $(tail -1 $L/ovl.err)"; exit 1; }
cut -f1 $KITS/$K/FILES.tsv | grep "^rebuild/" | sed -E 's/.*_([0-9a-f]{8})\.cpp$/\1/; s#.*/##' | tr A-Z a-z | sort -u > $L/ovl.keys
h=$(awk -F'\t' 'NR==FNR{k[$1]=1;next} ($3 in k)' $L/ovl.keys $L/ovl.txt); [ -z "$h" ] && echo "OVERLAP_OK $K $(wc -l < $L/ovl.keys) files, $(($(wc -l < $L/ovl.txt)-1)) overlaps elsewhere" || { echo "OVERLAP $K"; echo "$h"; }
