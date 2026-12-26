"""cmpcopies.py OUT ROW...: compile HEAD and worktree text of each row; whole-object symbol diff; every copy gone: who used it, retail binding"""
import os,sys,re,json,subprocess,hashlib,collections,concurrent.futures as cf
W=os.environ['W'];LT=os.environ['LT'];sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP
from objeq_rename import N
O=sys.argv[1]; os.makedirs(O,exist_ok=True); rows=sys.argv[2:]
_pairs0=CP.pairs
def _pairs1(root,cache,addrs=None,ent=None):          # rows that changed after the census: self from self_symbols.tsv, pairs from the newest cached text of the row
    P,miss=_pairs0(root,cache,addrs,ent); ss={}
    for l in open(root+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: ss[q[0]]=q[1]
    idx=CP._index(cache)
    for a in miss:
        c=sorted(idx.get(a,()),key=lambda h:os.path.getmtime('%s/%s.%s.tsv'%(cache,a,h)))
        r=CP._read(cache,a,c[-1]) if c else None
        if r: P[a]=r[0]; P[a+'#self']=ss.get(a,r[1])
        elif a in ss: P[a]=[]; P[a+'#self']=ss[a]
    return P,[a for a in miss if a not in P]
CP.pairs=_pairs1
os.chdir(W); ent=CP.catalog(W)
fl=lambda a,e=None:[f for f in (e or ent)[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
entH=CP.catalog(os.environ['HT']) if os.environ.get('HT') else ent   # flags of the HEAD side
CC=LT+'/c32x/fx/cc.py'
def _DEP(txt):
    h=hashlib.sha1(); n=0; I=os.path.normpath(O+'/../inc/engine')
    for f in sorted(os.listdir(I)) if os.path.isdir(I) else []:
        h.update(open(I+'/'+f,'rb').read()); n=1
    x=re.search(rb'#include "\.\./(src/compiled/[^"]+)"',txt)
    while x and os.path.exists('rebuild/'+x[1].decode()):
        q=open('rebuild/'+x[1].decode(),'rb').read(); h.update(q); n=1; x=re.search(rb'#include "\.\./(src/compiled/[^"]+)"',q)
    return h.hexdigest() if n else ''
def cc(a,which):
    src='rebuild/src/compiled/'+ent[a]['Source']; ob='%s/%s.%s.obj'%(O,a,which)
    txt=open(src,'rb').read() if which=='new' else subprocess.run(['git','show','HEAD:'+src],capture_output=True).stdout
    k=hashlib.sha1(txt+' '.join(fl(a,entH if which=='head' and a in entH else ent)).encode()).hexdigest()
    if which=='new' and _DEP(txt): k=hashlib.sha1((k+_DEP(txt)).encode()).hexdigest()   # 2026-12-26: a thin row changes with its parent, every row with the kit's headers
    if os.path.exists(ob) and os.path.exists(ob+'.k') and open(ob+'.k').read()==k: return ob
    if which=='head':      # always in the HEAD tree: with the trial tree's headers a row with unchanged text reads falsely as same (2026-12-23)
        t=(os.environ.get('HT') or W+'_h')  # HEAD tree worktree for HEAD text
        r=subprocess.run(['python3','-I',CC,t+'/'+src,ob]+fl(a,entH if a in entH else ent),capture_output=True,text=True,cwd=t,timeout=200,env=dict(os.environ,FABLE_ROOT=t,W=t,FABLE_REPO=t))
    else: r=subprocess.run(['python3','-I',CC,src,ob]+fl(a),capture_output=True,text=True,timeout=200)
    if r.returncode or not os.path.exists(ob): print('COMPILE',a,which,r.stdout[-300:],r.stderr[-300:]); return None
    open(ob+'.k','w').write(k); return ob
def sect(path):
    s,y=DC.read(path); d={}
    for k,i in DC._key(s).items():
        x=s[i]; d[k]=(x['size'],x['ch'],x['sel'],x['raw'],[(o,t,N(y[j]['name']) if not y[j]['name'].startswith('$L') else '$L') for o,j,t in x['rel']])
    return d
if __name__=='__main__':
    P_,miss=CP.pairs((os.environ.get('HT') or W+'_h'),os.environ['CENSUS_CACHE'],ent=ent)
    selfof={}
    for k,v in P_.items():
        if k.endswith('#self') and v: selfof.setdefault(v,[]).append(k[:8])
    out=open(O+'/report.txt','w')
    def pr(*a): print(*a,file=out)
    with cf.ThreadPoolExecutor(2) as ex: objs={a:ex.submit(lambda a=a:(cc(a,'head'),cc(a,'new'))) for a in rows}
    for a in rows:
        h,n=objs[a].result()
        if not h or not n: pr(a,'COMPILE'); continue
        H,Q=sect(h),sect(n); leaf=P_.get(a+'#self')
        gone=[k for k in H if k not in Q]; new=[k for k in Q if k not in H]; chg=[k for k in H if k in Q and H[k]!=Q[k]]
        lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
        pr('%s %s gone %d new %d changed %d leaf-changed %s'%(a,leaf,len(gone),len(new),len(chg),any(lead(k)==N(leaf or '') for k in gone+new+chg)))
        for w,L in (('GONE',gone),('NEW',new),('CHG',chg)):
            for k in L:
                if k[1].startswith('.text') or w!='CHG' :
                    s=lead(k); pr('  %s %s %s sel %s %s->%s'%(w,k[1],s,(H.get(k) or Q[k])[2],H[k][0] if k in H else '-',Q[k][0] if k in Q else '-'), 'home',','.join(selfof.get(s,[])) or '-')
                    if w=='GONE' and k[1].startswith('.text') and isinstance(k[2],str):
                        us=sorted({str(lead(q)) for q,v in H.items() if any(r[2]==s for r in v[4]) and not q[1].startswith('.debug')})
                        pr('     users at HEAD:',' | '.join(us)); 
                        t=sorted({y for x,y in P_.get(a,[]) if N(x)==s}); pr('     census of the row:',t)
                        for u in us:
                            for hm in selfof.get(u,[]):
                                if hm==a: continue
                                t=sorted({y for x,y in P_.get(hm,[]) if N(x)==s}); pr('     via %s = %s, its census: %s'%(u[:80],hm,t))
    out.close(); print('done')
