"""status.py: per entry: state of each use (from tmp/fuses.tsv, tmp/final.tsv, tmp/thin.tsv, facts) and the class of the entry: auto / part / hand / open / other"""
import json,collections,os,sys
H=os.path.dirname(os.path.abspath(__file__)); T=os.path.dirname(H)
F=json.load(open(T+'/tmp/facts3.json')); RD=lambda p:[l.rstrip('\n').split('\t') for l in open(T+'/tmp/'+p)] if os.path.exists(T+'/tmp/'+p) else []
DEC=RD('decide.tsv')[1:]; use={int(r[0]):r[5] for r in DEC if r[1]=='use'}; slf={r[2]:r for r in DEC if r[1]=='self'}
FI={r[0]:r for r in RD('final.tsv')}; FU=collections.defaultdict(dict)
for r in RD('fuses.tsv'): FU[r[0]][(int(r[1]),r[2])]=(r[3],r[4])
TH={r[0]:r for r in RD('thin.tsv') if r[1]=='PROVEN'}
HE={(r[0],int(r[1]),r[2]):r[5] for r in RD('held.tsv')}; ED={(r[0],int(r[1]),r[2]) for r in RD('edits.tsv')[1:]}
def one(a,i,d):
    """(state, note)"""
    if (a,i,d) in HE: return 'held',HE[(a,i,d)]
    if a in TH: return 'thin','PROVEN'
    v=FI.get(a); u=FU[a].get((i,d))
    if not v or not u: return 'missing',''
    if u[0]=='own copy' and i in(56,116,154,182,374,565): return 'hand','the row makes its own copy under this name: rename the local declaration'
    if u[0] in('own copy','absent'): return 'none',u[1]
    if u[0]=='no script': return 'hand',u[1]
    return ('proven',u[1]) if v[1]=='PROVEN' else ('fail',v[1]+': '+v[2])
def entry(e):
    i=e['i']; h=e['t']; L=[]
    if i in use:
        for c in e['callers']: L.append((c['a'],'use')+one(c['a'],i,'use'))
    if h in slf: j=int(slf[h][0]); L.append((h,'self')+one(h,j,'self'))
    return L
if __name__=='__main__':
    n=collections.Counter(); opn={e['i'] for e in F}-set(use)-{e['i'] for e in F if any(r[2]==e['t'] for r in DEC)}
    B=collections.Counter()
    for e in F:
        L=entry(e); s={x[2] for x in L}-{'none'}
        k='open' if not L and e['i'] in opn else 'nothing to do' if not s else 'auto' if s<={'proven','thin'} else 'held' if s=={'held'} else 'auto+held' if s<={'proven','thin','held'} else 'hand' if s&{'hand','fail','missing'} else '?'
        n[k]+=1
        if k in('hand','?') and len(sys.argv)>1:
            for a,d,st,nt in L:
                if st in('hand','fail','missing'): print(e['i'],h if False else e['t'],a,d,st,nt[:170],sep='\t')
    print(n,file=sys.stderr)
