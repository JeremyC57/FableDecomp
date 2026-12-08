# calleestat.py <obj> <self-leaf-substring>: each undefined symbol of the object -> binding target -> tracker status + self (non-agree only)
import sys,subprocess,json,csv,os
o=sys.argv[1]; A=os.environ['A']; W=os.environ['W']
rec=json.load(open(f'{A}/trk/rec.json'))
b={}
for r in csv.DictReader(open(f'{W}/rebuild/oracles/reloc_bindings.tsv'),delimiter='\t'): b.setdefault(r['symbol'],r['target'])
for l in subprocess.run(['llvm-nm',o],capture_output=True,text=True).stdout.splitlines():
    p=l.split()
    if len(p)<2 or p[-2]!='U': continue
    s=p[-1]; t=b.get(s)
    if not t: print('NOBIND',s[:110]); continue
    r=rec.get(t,{}); st=r.get('status')
    if st and not st.startswith('agree'): print(t,st,s[:100],'| self',r.get('self_leaf','')[:80])
