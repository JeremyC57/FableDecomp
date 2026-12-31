"""ends.py PART ROW ENDTEXT.. : the row with other pragma lines at the end of the unit ('-' = the row's own #pragma optimize lines after the last code line removed). For every pick-any copy: form in the full landed set (FULL) and in its home (self_symbols)"""
import sys,os,re,glob,shutil,subprocess,collections; S=os.environ['S']; sys.path.insert(0,S+'/keep/ED6'); sys.path.insert(0,'.')
part,row=sys.argv[1:3]; import importlib.util
sys.argv=['x',part,S+'/lanes/LK2/lp5/obj','/dev/null']; sp=importlib.util.spec_from_file_location('cf',S+'/keep/ED6/copyfull.py'); cf=importlib.util.module_from_spec(sp); sp.loader.exec_module(cf)
from multiprocessing import Pool
def allsym(p):
    import fcmp; return {k for k,v in fcmp.f(p).items() if '@?A0x' not in k}
def go(f):
    try: return f[:8],cf.read(cf.D+'/'+f,WANT)
    except Exception: return f[:8],{}
if __name__=='__main__':
    ENDS=os.environ['ENDS'].split('|'); src,=glob.glob('w/%s/rebuild/src/compiled/*/*/*_%s.cpp'%(part,row)); objs={}; open('/tmp/re','w').write(row+'\n')
    for i,e in enumerate(ENDS):
        d='w/end%d'%i; shutil.rmtree(d,ignore_errors=True); q=d+src[len('w/'+part):]; os.makedirs(os.path.dirname(q)); shutil.copytree('w/%s/rebuild/include'%part,d+'/rebuild/include'); t=open(src).read().rstrip('\n')+'\n'
        if e!='as is':
            while re.search(r'\n(#pragma optimize[^\n]*|#ifdef _MSC_VER|#endif|//[^\n]*)\n$',t) and '#pragma optimize' in t[t.rstrip('\n').rfind('}'):]: t=re.sub(r'\n[^\n]*\n$','\n',t)
            if e!='none': t+=e+'\n'
        open(q,'w').write(t); r=subprocess.run(['python3','-B','sample.py','/tmp/re',d,d+'/on'],capture_output=True,text=True); objs[e]=d+'/on/obj/%s.obj'%row
    WANT=set().union(*[allsym(p) for p in objs.values()]); home=collections.defaultdict(list)
    for l in open(S+'/wt_ed2/rebuild/oracles/self_symbols.tsv'):
        q=l.split('\t'); home[q[1]].append(q[0])
    F=collections.defaultdict(lambda:collections.defaultdict(set))
    with Pool(3) as p:
        for a,r in p.imap_unordered(go,sorted(os.listdir(cf.D)),chunksize=300):
            for n,v in r.items(): F[n][v[:3]].add(a)
    B=None
    for e,p in objs.items():
        o=cf.read(p,WANT); own=[n for n in o if row in home.get(n,[])]; nf=[];hd=[]
        for n,v in o.items():
            X={f:{x for x in q if x not in cf.kit} for f,q in F[n].items()}; X={f:q for f,q in X.items() if q}
            if X and v[:3] not in X: nf.append((n[:50],v[0],dict((f[0],len(q)) for f,q in X.items())))
            for h in home.get(n,[]):
                if h!=row and not any(h in q for f,q in F[n].items() if f==v[:3]): hd.append((n[:50],v[0],h,[f[0] for f,q in F[n].items() if h in q],'USED' if v[3] else 'unused'))
        k={n:(v[0],v[1]) for n,v in o.items()}; B=B or k; lf=re.search(r'^// Leaf: (\S+)',open(src,encoding='latin1').read(),re.M)[1]; print('  OWN',o.get(lf,('?',))[0],'was',cf.read(objs[ENDS[0]],{lf})[lf][0],'equal' if o[lf][:3]==cf.read(objs[ENDS[0]],{lf})[lf][:3] else 'CHANGED'); print('[%s]'%e.replace('\n',' / '),len(o),'| new forms',nf,'| unlike home',hd,'| other than as is',[(n[:40],B[n][0] if n in B else 0,k[n][0]) for n in k if k[n]!=B.get(n)][:12])
