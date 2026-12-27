# specgap.sh KIT : CB1's t/specgap.py (unchanged) on my file names: HAND.tsv = r/KIT/HAND0.tsv; a row counts as covered per table: a gap in Module / auto / manifest is dropped only when extra/KIT has the row's
# line in CATALOG_EDITS (Module) / ORACLE_EDITS / MANIFEST_RELABEL. (main, 2026-12-27)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; T=$L/tmp/specgap_$K; mkdir -p $T/k/$K; [ -s $L/r/$K/HAND0.tsv ] || { echo "SPECGAP $K no HAND0.tsv"; exit 1; }
grep -vP '\t_\S*\t[^\t]*$' $L/r/$K/HAND0.tsv > $T/k/$K/HAND.tsv; grep -cP '\t_\S*\t[^\t]*$' $L/r/$K/HAND0.tsv | sed 's/^/names without a class part (C names, _$E numbers), not compared: /'  # specgap.py cannot parse them
 : > $T/k/$K.spec.tsv; (cd $S/wt_coord; S=$S L=$T python3 -B $S/lanes/CB1/t/specgap.py $K) > $T/out.txt || { echo "SPECGAP $K FAILED"; exit 1; }
python3 - $K $T/out.txt $L/extra/$K $L/r/$K/HAND0.tsv <<'P'
import sys,os
K,o,X,h=sys.argv[1:]; rows={l.split('\t')[0] for l in open(h) if l.count('\t')>2 and l.split('\t')[0]==l.rstrip('\n').split('\t')[3]}
def ad(f,fld=None):
    p=X+'/'+f; return {l.split('\t')[0] for l in open(p) if fld is None or l.split('\t')[1]==fld} if os.path.exists(p) else set()
C=ad('CATALOG_EDITS.tsv','Module'); O=ad('ORACLE_EDITS.tsv'); M=ad('MANIFEST_RELABEL.tsv'); n=0; t=0
for l in open(o):
    a=l[:8]; b=l.rstrip('\n').rsplit('|',1)[1].split(); t+=1; r=[x for x in b if a not in {'Module':C,'auto':O,'autofn':O,'manifest':M,'manfn':M}[x]]
    if r: n+=1; print('GAP',l.rstrip('\n')[:400],'->',*r)
print('SPECGAP',K,'own rows read',len(rows),'names that change',t,'without a line',n)
P
