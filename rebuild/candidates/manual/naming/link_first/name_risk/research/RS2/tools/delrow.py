"""delrow.py <from> <to>: the landed rows that are deleting destructors (or their adjustor thunks) under a stand-in name. A row becomes a thin row of a
row whose object already holds the function under its proven name (precedent 0x004FB310, 3,179 thin rows), else a leaf over the shared base. cl decides.
work/del/<addr>.pkl"""
import os,sys,re,pickle,collections
import ren,rowfix2 as F,clp,ct,edit
R=F.R; ROOT=R+'src/compiled/'
db,tr,slf,fin,lines,d,tabs=ren.load()
def G(a): return [z for z in (d[a][1],) if z.startswith('??_G')]
for _a in list(d):
    if d[_a][0].replace("??_E","??_G")==d[_a][1]: del d[_a]
    elif "@@W" in d[_a][1] and d[_a][1].startswith("??_G"): d[_a]=(d[_a][0],"??_E"+d[_a][1][4:],d[_a][2])
LIST=sorted(a for a in d if d[a][1].startswith(("??_G","??_E")))
def tname(n): return '??_7'+n[4:].split('@@')[0]+'@@6B'
def homes(a):
    x=tname(d[a][1]); out=[]
    for t,z in db['tables'].items():
        if not t.startswith(x) and not (F.real.get(t,(None,))[0] or '').startswith(x): continue
        for o,v in z['verdict'].items():
            p=R+'fix2/'+o+'.pkl'; okf=os.path.exists(p) and pickle.load(open(p,'rb'))['ok']
            if v[0]=='right' or okf: s=slf.get(o,''); out.append((0 if s.startswith('??0') else 1 if s.startswith('??1') else 2,int(o,16)!=0,abs(int(o,16)-int(a,16)),o))
    return [o for *_,o in sorted(set(out))]
def head(a,new,extra):
    t=open(ct.path(a),encoding='utf-8',errors='replace').read().replace('\r\n','\n'); L=t.split('\n'); h=[]
    for l in L:
        if l.startswith('//'): h.append(l)
        else: break
    h=[l for l in h if not re.match(r'//\s*Leaf\s*:',l)] or ['// Fable.exe (TLC, VC7.1) @ 0x%s'%a.upper()]
    return '\n'.join(h+['// Leaf: '+new,'// Name: FableWin.pdb and the class table (was %s).'%d[a][0]]+extra)+'\n'
def leaf(a,new):
    x=F.virt.tcls(tname(new)+'@'); b=F.bases(x) if x else []
    if not b or any(not F.RC.get(q,(None,))[0] for q in b): return
    ns=x.split('::')[:-1]; s=x.split('::')[-1]; pre=[]
    for q in b: pre+=[l for l in F.RC[q][0] if l not in pre]
    v=F.V; inc,fwd,_=edit.forwards(v,[x]); dl=v.decl(x); dt=[m for m,k,w in dl if m['name'].startswith('~')]
    opt=[l for l in open(ct.path(a),errors='replace').read().split('\n') if l.startswith('#pragma optimize')][:1]
    for dv in ((None,'decl','inline') if dt and dt[0]['artificial'] else ('decl','inline')):
        body='class %s : %s {\n};\n'%(s,', '.join('public '+q for q in b))
        t='%s\n%s %s* Make_%s() { return new %s; }          // scaffolding: writes the table and with it this function\n%s'%(body,'',s,a,s,'')
        if ns: t=''.join('namespace %s {\n'%n for n in ns)+t+'}'*len(ns)+'\n'
        n,no=edit.rewrite(t,s,F.Al(x,x),None)
        if n is None: return
        if dv=='decl' and '~'+s not in n: n=n.replace('// Virtual functions as retail declares them','public:\n    virtual ~%s();\n// Virtual functions as retail declares them'%s,1)
        if dv=='inline': n=re.sub(r'virtual ~%s\(\)( const)?;'%s,'virtual ~%s() { }'%s,n) if 'virtual ~'+s in n else n.replace('// Virtual functions as retail declares them','public:\n    virtual ~%s() { }\n// Virtual functions as retail declares them'%s,1)
        yield dv,'\n'.join(opt)+'\n'+n,pre,inc,fwd
class Q: pass
def make(a):
    new=d[a][1]; tried=[]
    for o in homes(a)[:5]:
        rel=ct.path(o).split('/src/')[1]
        x=head(a,new,['// TU: written by the compiler with the class table; thin row of 0x%s (Option S, the 0x004FB310 form).'%o.upper()])+'#include "../src/%s"\n'%rel
        z=clp.judge(a,x,'del',new=new)
        if clp.good(z): return dict(ok=True,how='thin of '+o,text=x,cl=z)
        tried.append((o,z['rc'],z['own'],z['msg'][-160:],[k for k in z['tabs'].items() if not k[1].startswith('right')]))
    for dv,t,pre,inc,fwd in leaf(a,new) or ():
        e0=None; t2=t
        for k in range(6):
            x=F.compose(t2,pre,inc,fwd,'after',[]); e,tb,fn=ct.row(a,inc=F.OV,src=x)
            if not e: break
            y=F.scaffold(t2,e[0].split(' error: ')[1],F.V)
            if not y: break
            t2=y
        if e: tried.append(('leaf %s'%dv,1,'',e[0].split(' error: ')[1][:200],[])); continue
        x=head(a,new,[])+x.lstrip('\n'); z=clp.judge(a,x,'del',new=new)
        if clp.good(z): return dict(ok=True,how='leaf '+str(dv),text=x,cl=z)
        tried.append(('leaf %s'%dv,z['rc'],z['own'],z['msg'][-160:],[k for k in z['tabs'].items() if not k[1].startswith('right')]))
    return dict(ok=False,how='',tried=tried)
def sync():
    """the repaired rows under work/src, so that a thin row includes the repaired home"""
    n=0
    for f in os.listdir(R+'fix2'):
        o=f[:8]; z=pickle.load(open(R+'fix2/'+f,'rb'))
        if z['ok']:
            p=R+'src/'+ct.path(o).split('/src/')[1]; os.makedirs(os.path.dirname(p),exist_ok=True)
            if not os.path.exists(p) or os.path.getmtime(p)<os.path.getmtime(R+'fix2/'+f): open(p,'w',encoding='utf-8',errors='surrogateescape').write(z['text']); n+=1
    return n
if __name__=='__main__':
    os.makedirs(R+'del',exist_ok=True); sync(); k=0
    L=LIST[int(sys.argv[1]):int(sys.argv[2])] if len(sys.argv)==3 and len(sys.argv[1])<8 else sys.argv[1:]
    for a in L:
        try: z=make(a)
        except Exception as ex: z=dict(ok=False,how='',tried=['script %r'%ex])
        pickle.dump(z,open(R+'del/'+a+'.pkl','wb')); k+=z['ok']
        if len(L)<20: print(a,d[a][:2],z['ok'],z['how'],z.get('tried',''),z.get('cl',{}).get('own'))
    print(sys.argv[1],k,len(L),flush=True)
