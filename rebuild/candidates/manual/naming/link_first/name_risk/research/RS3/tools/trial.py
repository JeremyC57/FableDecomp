"""trial.py ROW...: compile the planned text of rows and compare with the landed object and with retail. The unit is compiled from rows/<same file name>."""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from slots import *; import subprocess
PL=pickle.load(open(ME+'plan.pkl','rb'))
fl={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(LP+'rows.tsv')}
def funcs(path):
    ob=L.Obj(open(path,'rb').read()); f={}
    for i,(nm,sec,val,scl,isf) in ob.syms.items():
        if sec<=0 or scl not in(2,3) or not isf: continue
        nxt=min([s[2] for s in ob.syms.values() if s[1]==sec and s[2]>val and s[4]]+[len(ob.data(sec))])
        d=bytearray(ob.data(sec)[val:nxt]); rel=[]
        for a,s,t in ob.relocs(sec):
            if val<=a<nxt:
                w=ob.syms[s][0]; w=ob.weak.get(s) and ob.syms[s][0] or w
                rel.append((a-val,t,w)); 
        f[L.blank(nm)]=(bytes(d),[(a,t,w) for a,t,w in rel])
    return f
def mask(d,rel):
    d=bytearray(d)
    for a,t,w in rel:
        for k in range(4): 
            if a+k<len(d): d[a+k]=0
    return bytes(d)
NB=re.compile(r'\$[A-Z]*\d+$')
byname=C.defaultdict(list)
for a,s in slf.items(): byname[L.blank(s)].append(a)
names,_,_=pickle.load(open(ME+'rownames.pkl','rb'))
pdbat={}
for a,v in names.items():
    for x in v: pdbat[x]=a
def same_as_retail(nm,d,rel):
    a=pdbat.get(nm) or (byname.get(nm) or [None])[0]
    if not a: return None
    n=len(d)
    while n and d[n-1] in(0xCC,0x90) : n-=1
    r=pe.read(int(a,16),n); return mask(d[:n],rel)==mask(r,rel)
def trial(o,src=None,quiet=False):
    r=PL[o]; f=ME+'rows/'+os.path.basename(r['src'] if 'src' in r else src or '')
    if src is None: open(f,'w').write(r['new'])
    else: f=src
    obj=ME+'rows/'+o+'.obj'; flags=[x for x in fl[o][3].split() if x not in('/O2','/Oy','/W3','/D_USE_ANSI_CPP')]
    env=dict(os.environ); 
    if fl[o][2]: env['C32X_TOOLSET']=fl[o][2]
    if os.path.exists(obj): os.unlink(obj)
    p=subprocess.run([ME+'tools/cc.sh',f,obj]+flags,capture_output=True,text=True,env=env,timeout=110)
    if not os.path.exists(obj): return 'COMPILE '+' | '.join(re.sub(r'^.*?rows.','',l) for l in p.stdout.splitlines() if 'error' in l)[:400]
    old,new=funcs(objpath(o)),funcs(obj); leaf=L.blank(slf[o]); out=[]
    if leaf not in new: out.append('LEAF GONE '+leaf)
    else:
        a,b=old[leaf],new[leaf]; same=mask(*a)==mask(*b) and [x[:2] for x in a[1]]==[x[:2] for x in b[1]]
        ren=sorted({(x[2],y[2]) for x,y in zip(a[1],b[1]) if x[2]!=y[2] and not x[2].startswith('$') }) if same else []
        out.append('leaf equal' if same else 'LEAF DIFFERS %d %d'%(len(a[0]),len(b[0]))); 
        if ren: out.append('renamed refs %s'%ren[:4])
    import objtab; objtab.objpath=lambda x:obj; T=objtab.read('x'); want=[q for q in R(O+'vft/vft_copies.tsv') if q['object']==o]
    COMP=pickle.load(open(ME+'compiled.pkl','rb'))
    for t,s in T.items():
        q=next((q for q in want if q['table']==t),None)
        e=COMP.get(t); v=q['verdict'] if q else 'new'
        ra=[int(x,16) for x in (va.get(t) or [])]
        if e is not None: ok='RIGHT' if e==s else 'WRONG %d/%d'%(len(s),len(e))
        elif len(ra)==1:
            rr=retail(ra[0]); ok='RIGHT' if len(rr)==len(s) and all(L.blank(rowname(f))==L.blank(x) or x=='__purecall' and f=='00bfea08' or f in names and x in names[f] for f,x in zip(rr,s)) else 'WRONG? %d/%d'%(len(s),len(rr))
        else: ok='?'
        if ok!='RIGHT' or v!='right': out.append('table %s %s (was %s)'%(t,ok,v))
    for n in new:
        if n==leaf: continue
        if n not in old or mask(*old[n])!=mask(*new[n]): out.append('%s copy %s: retail bytes %s'%('new' if n not in old else 'changed',n,{True:'EQUAL',False:'DIFFER',None:'no home'}[same_as_retail(n,*new[n])]))
    return ' ; '.join(out)
if __name__=='__main__':
    for o in sys.argv[1:]: print(o,slf[o][:60],PL[o]['status'],'\n    ',trial(o),'\n    ',PL[o].get('notes'),PL[o].get('debt'),flush=True)
