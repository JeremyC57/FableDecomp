# textcens.sh KIT : all landed rows whose text matches the text census of the kit's renamed / deleted spellings (respell_batch step 'residual text hit') and that have no census entry at the present text; fills my census copy
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; . $L/e.sh; export FABLE_ROOT=$S/wt_cb2_g FABLE_REPO=$S/wt_cb2_g GEN4_WT=$S/wt_cb2_g; cd $S/wt_cb2_g
python3 - $K > $L/cens/miss.txt.$K <<'P'
import sys,os,re,subprocess
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
L=os.environ['L']; K=sys.argv[1]; X=set()
for l in open(L+'/r/'+K+'/pairs.tsv'): X.add(l.split('\t')[1])
SS={q[0]:q[1] for q in (l.rstrip('\n').split('\t') for l in open('rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
for l in open(L+'/r/'+K+'/ren.txt'):
    a=l.split('=')[0].strip()
    if a in SS: X.add(SS[a])
und=subprocess.run(['llvm-undname']+sorted(X),capture_output=True,text=True).stdout.split('\n'); pats=set()
for d in und:
    m=re.search(r'(\w+)::(~?\w+)\(',d) or re.search(r'(\w+)::(\w+)$',d)
    if m: pats.add(r'\b%s::%s\b'%m.groups())
open(L+'/cens/pats.'+K,'w').write('\n'.join(sorted(pats))+'\n')
if not pats: raise SystemExit      # nothing to look for (an empty pattern file would match every row)
h=subprocess.run(['grep','-rlEf',L+'/cens/pats.'+K,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
rows={f[-12:-4] for f in h if re.match(r'[0-9a-f]{8}$',f[-12:-4])}
print('\n'.join(CP.pairs('.',L+'/cens/census/cache',addrs=rows)[1]))
P
echo "TEXTCENS $K patterns $(wc -l < $L/cens/pats.$K) missing $(grep -c . $L/cens/miss.txt.$K)"
[ "$2" = fill ] && { for w in 0 1; do S=$L/cens CENSUS_TAG=cb2t${w}_ nice -n 10 python3 $S/census/drv.py $w 2 $L/cens/miss.txt.$K > $L/cens/census/logs/cb2_t$w.log 2>&1 & done; wait; tail -qn1 $L/cens/census/logs/cb2_t[01].log | cut -c1-200; }; echo TEXTCENS_DONE
