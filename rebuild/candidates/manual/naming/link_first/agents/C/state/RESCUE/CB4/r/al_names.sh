# al_names.sh KIT [ROW...]: runs q.sh, writes the full own name into the Leaf comment and into names.txt (only when it differs from self_symbols)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; cd $S/wt_cb4_t; K=$1; shift; I=$L/in/$K; R=${*:-$(cat $I/rows.txt)}; touch $I/names.txt
for r in $R; do o=$(bash $L/tools/q.sh $K $r | head -1); case "$o" in *SAME*) ;; *) echo "$r NOT SAME ${o:0:160}"; continue;; esac
python3 - "$I" "$r" "$o" <<'P'
import sys,re
I,r,o=sys.argv[1:]; n=re.findall(r"'([^']+)'",o); 
if len(n)!=1: print(r,'NAMES',len(n),[x[:80] for x in n])
n=n[0]; h=[l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.startswith(r+'\t')][0]
p=f'{I}/src/{r}.cpp'; t=open(p).read()
if re.search(r'^// *Leaf: *\S+.*$',t,re.M): t2=re.sub(r'^// *Leaf: *\S+.*$',lambda m:'// Leaf: '+n,t,count=1,flags=re.M)
else: a=t.split('\n',1); t2=a[0]+'\n// Leaf: '+n+'\n'+a[1] if a[0].startswith('//') else '// Leaf: '+n+'\n'+t
if t2!=t: open(p,'w').write(t2)
ls=[l for l in open(I+'/names.txt').read().split('\n') if l and not l.startswith(r+'=')]
if n!=h: ls.append(r+'='+n)
open(I+'/names.txt','w').write('\n'.join(ls)+'\n')
P
done
