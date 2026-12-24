"""idcheck.py CMPDIR ROW...: (1) CHG/NEW copies with a landed home: new object v home object IDENTICAL; (2) the holder copy of a gone symbol (R4b via) IDENTICAL to its home"""
import os,sys,re,subprocess,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
O=sys.argv[1]; sys.argv=[sys.argv[0],O]+sys.argv[2:]
import cmpcopies as C
H=O+'/homes'; os.makedirs(H,exist_ok=True); CMP=C.LT+'/coordinator/kit/comdat_cmp.py'
def home(a):
    ob=H+'/'+a+'.obj'
    if not os.path.exists(ob):
        t=(os.environ.get('HT') or W+'_h'); src='rebuild/src/compiled/'+C.ent[a]['Source']
        r=subprocess.run(['python3','-I',C.CC,t+'/'+src,ob]+C.fl(a),capture_output=True,text=True,cwd=t,env=dict(os.environ,FABLE_ROOT=t,W=t,FABLE_REPO=t),timeout=200)
        if not os.path.exists(ob): return None
    return ob
def cmp(sym,a,b):
    r=subprocess.run(['python3','-I',CMP,'--norm-anon',sym,a,b],capture_output=True,text=True); 
    d=[l for l in r.stdout.splitlines() if l.endswith('DIFF')]
    return r.stdout.strip().splitlines()[-1] if r.stdout else r.stderr[-200:],d
P_,_=C.CP.pairs((os.environ.get('HT') or W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent); so={}
for k,v in P_.items():
    if k.endswith('#self') and v: so.setdefault(v,[]).append(k[:8])
only=set(sys.argv[2:]); rowset=set(re.findall(r'^([0-9a-f]{8}) ',open(O+'/report.txt').read(),re.M))
res=open(O+'/ident.tsv','w'); res.write('row\tcase\tsymbol\thome\tresult\n'); bad=0; a=None
def obj_new(h): return O+'/%s.new.obj'%h if h in rowset else home(h)
for l in open(O+'/report.txt'):
    m=re.match('([0-9a-f]{8}) ',l)
    if m: a=m.group(1); continue
    if only and a not in only: continue
    m=re.match(r'  (NEW|CHG) \.text\S* (\S+) sel .* home (\S+)',l)
    if m:
        if m.group(3)=='-': res.write('%s\t%s\t%s\t-\tno landed home\n'%(a,m.group(1),m.group(2))); continue
        for h in m.group(3).split(','):
            r,d=cmp(m.group(2),O+'/%s.new.obj'%a,obj_new(h)); ok=r=='IDENTICAL' or (d and all(x.startswith('selection') for x in d)); bad+=not ok
            res.write('%s\t%s\t%s\t%s\t%s %s\n'%(a,m.group(1),m.group(2),h,r,'; '.join(d)))
        continue
    m=re.match(r'     via (\S+) = ([0-9a-f]{8}), its census: (.*)',l)
    if m:
        # full symbol: the report cuts at 80
        w='new'; f=lambda w:next((x[2] for x in C.sect(O+'/%s.%s.obj'%(a,w)) if isinstance(x[2],str) and x[2].startswith(m.group(1))),None); s=f('new')
        if s is None: w='head'; s=f('head')   # the holder leaves too
        r,d=cmp(s,O+'/%s.%s.obj'%(a,w),obj_new(m.group(2))); ok=r=='IDENTICAL' or (d and all(x.startswith('selection') for x in d)); bad+=not ok
        res.write('%s\tVIA\t%s\t%s\t%s %s census %s\n'%(a,s,m.group(2),r,'; '.join(d),m.group(3)))
print('bad',bad)
