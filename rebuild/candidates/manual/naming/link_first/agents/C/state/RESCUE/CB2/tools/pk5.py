"""pk5.py CMPDIR ROWFILE RENFILE : gate step 5 ahead of a build. pk_all on <row>.new.obj and <row>.head.obj (tables of HEAD): prints gained or changed NEQ copies and gained or changed no-home
pick-any copies that the leaf reaches; names the kit gives to a row (RENFILE) count as homes (neq_new.py compares those)"""
import sys,os,subprocess,re
from concurrent.futures import ThreadPoolExecutor
D,rf,ren=sys.argv[1:4]; sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
P_,_=C.CP.pairs((os.environ.get('HT') or C.W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent)
rows=re.findall(r'\b[0-9a-f]{8}\b',open(rf).read()); N=dict(x.split('=',1) for x in open(ren).read().split() if '=' in x); kn={C.N(v) for v in N.values()}
G=os.environ['LT']; Wm=os.environ.get('HT') or C.W
def pk(o,a,leaf):
    if not os.path.exists(o): return None
    r=subprocess.run(['nice','python3','-I','-B',G+'/pk_all/pk_all.py',o,a,'--leaf='+leaf,'--tsv','--nohome='+Wm+'/rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=Wm)
    R=[l.split('\t') for l in r.stdout.split('\n') if l and l[0]!='#' and '\t' in l]
    if not R and '# leaf' not in r.stdout: print('??',a,(r.stdout+r.stderr)[-300:])
    return R
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
def one(a):
    s=P_.get(a+'#self'); n=N.get(a,s); q=pk('%s/%s.new.obj'%(D,a),a,n); h=pk('%s/%s.head.obj'%(D,a),a,s) or []
    if q is None: return ['NO OBJECT '+a]
    try: H={lead(k):v[:4] for k,v in C.sect('%s/%s.head.obj'%(D,a)).items() if k[1].startswith('.text')}
    except Exception: H={}
    Q={lead(k):v[:4] for k,v in C.sect('%s/%s.new.obj'%(D,a)).items() if k[1].startswith('.text')}
    hn={x[-1] for x in h}; out=[]
    for x in q:
        y=x[-1]; same=C.N(y) in H and H.get(C.N(y))==Q.get(C.N(y)) and y in hn and '?A0x' not in y   # the gate compiles HEAD and kit under two paths, so a hash name is always 'gained' there (C_IPTR_1 0x0080E2F0, 2026-12-25 21:06)
        if same or C.N(y) in kn: continue
        w='changed' if y in hn else 'gained'
        if x[0].startswith('NEQ'): out.append('NEQ %s %s %s %s'%(w,a,x[2],y))
        elif (x[0]=='NOADDR' or x[0].startswith('NOHOME_')) and x[4]=='pickany' and 'y' in x[7:9] and x[0]!='NOHOME_EQ': out.append('REACHED %s %s %s'%(w,a,y))
    return out
b=0
with ThreadPoolExecutor(2) as E:
    for r in E.map(one,rows):
        for l in r: b+=1; print(l[:230])
print('rows',len(rows),'lines',b)
