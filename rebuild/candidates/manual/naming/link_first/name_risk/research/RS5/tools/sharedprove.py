"""sharedprove.py: patched sources for the SHARED rows by shape, each compiled and compared with retail; results in work/proven.pkl, patches/<row>.shared.diff"""
import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
from shared_auto import *
import ccrow,proof,difflib,time
HEADLIST='#include "libpk/PKCTRList.h"\n'
def finish(a,new,text,group,kind):
    """compile, compare, store"""
    T=open(src[a],encoding='utf-8',errors='surrogateescape').read()
    o,err=ccrow.compile(a,text,'shared')
    if not o: proof.note(group,a,kind,'no',' '.join(x[-140:] for x in err),new,''); return 'not compiled '+' '.join(x[-140:] for x in err)
    v=proof.check(a,o,new)
    ext=[s[0] for s in o.syms.values() if s[1]>0 and s[3]==2 and s[0]!=new and (s[4] or s[0].startswith('??_7'))]
    proof.note(group,a,kind,'yes',v,new+(' ; also in the object: '+' '.join(ext) if ext else ''),'patches/%s.shared.diff'%a)
    open(ME+'/patches/%s.shared.diff'%a,'w',errors='surrogateescape').write(''.join(difflib.unified_diff(T.splitlines(1),text.splitlines(1),'a/'+os.path.relpath(src[a],W),'b/'+os.path.relpath(src[a],W))))
    return v+('  +'+' '.join(ext) if ext else '')
def renid(a,stem):
    """rename the function's identifier; one old identifier, whole words"""
    n=selfn[a]; m=re.match(r'\?(\w+)@',n) or re.match(r'@(\w+)@\d+$',n) or re.match(r'_(\w+)(?:@\d+)?$',n)
    if n.startswith('??$'): m=re.match(r'\?\?\$(\w+)@',n)
    if not m:
        # the row defines its function under another identifier than the table's name for it: take the object's one strong function
        o=proof.copies.obj(a); q=[x[0] for x in o.syms.values() if x[1]>0 and x[3]==2 and x[4] and x[0][0]=='?' and x[0][1]!='?'] or [x[0] for x in o.syms.values() if x[1]>0 and x[3]==2 and x[4] and not proof.copies.comdat(o,x[1])] or [x[0] for x in o.syms.values() if x[1]>0 and x[3]==2 and x[4]]
        if len(q)!=1: return None,None
        n=q[0]; m=re.match(r'\?(\w+)@',n)
        if not m: return None,None
    old=m.group(1); nw='%s_%s'%(stem,a)
    t=open(src[a],encoding='utf-8',errors='surrogateescape').read()
    if not re.search(r'\b%s\b'%old,t): return None,None
    keep=lambda t:t
    u=re.sub(r'\b%s\b'%old,nw,t); new=n.replace(old,nw,1)
    return u,new
def leafline(t,new):
    return re.sub(r'(?m)^(\s*)// Leaf:.*$',lambda m:m.group(1)+'// Leaf: '+new,t,count=1)
def dtor_empty(a,cls,base,hdr,ev,basedecl):
    """the empty out-of-line destructor of a class derived from the table's class: only the base's table store is left"""
    c=cls.rstrip('@'); new='??1%s@@UAE@XZ'%c
    com=[l for l in open(src[a],errors='replace').read().split('\n') if l.startswith('//') and 'Leaf:' not in l and 'Destructor of a poly' not in l and 're-installs' not in l and 'address is a data' not in l]
    t='// %s::~%s(): empty, only the base class\'s table store is left\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s\n// Name: %s.\n'%(c,c,new,a.upper(),ev)+''.join(l+'\n' for l in com)+hdr+basedecl+'struct %s : %s { virtual ~%s(); };\n%s::~%s() { }\n'%(c,base,c,c,c)
    return t,new
def deleter(a,dn,new,ev):
    """non-virtual class: `delete p` emits its deleting destructor. The class gets its destructor declared only (the callee has its own row)"""
    import cppname as P
    c=M.member(dn)[2]
    if not dn.endswith('@@QAE@XZ'): return None
    out=c[::-1]; leaf_=c[0]; ns=list(out[:-1])
    if any(not isinstance(p,str) for p in ns): return None
    need=set(); full=P.nm(c,need); pre=[]
    for kw,q in sorted(need,key=str):
        if q==c or any(not isinstance(p,str) for p in q): continue
        w={'V':'class','U':'struct'}.get(kw[0],None)
        if not w: return None
        z='%s %s;'%(w,q[0])
        for x in q[1:]: z='namespace %s { %s }'%(x,z)
        pre.append(z)
    for kw,q in need:
        if q!=c and not isinstance(q[0],str) and q[0][1]!=(leaf_[1] if not isinstance(leaf_,str) else ''):
            z='template<%s> %s %s;'%(','.join(['class']*len(q[0][2])),{'V':'class','U':'struct'}.get(kw[0],'class'),q[0][1])
            for x in q[1:]: z='namespace %s { %s }'%(x,z)
            pre.append(z)
    if isinstance(leaf_,str): nm_=leaf_; z='class %s { public:\n    ~%s();   // 0x%s\n};'%(nm_,nm_,calls(a)[0].upper())
    else: nm_=leaf_[1]; ar=['class A%d'%i for i in range(len(leaf_[2]))]; z='template<%s> %s %s { public:\n    ~%s();   // 0x%s\n};'%(', '.join(ar),'struct' if nm_=='pair' else 'class',nm_,nm_,calls(a)[0].upper())
    for x in reversed(ns): z='namespace %s {\n%s\n}'%(x,z)
    return '// %s::`scalar deleting destructor\'(unsigned int)\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s\n// Name: %s.\n%s%s\nnamespace {\nvoid DeleteOne(%s* p) { delete p; }   // emits the leaf as its own COMDAT\n}\n'%(full,new,a.upper(),ev,''.join(x+'\n' for x in dict.fromkeys(pre)),z,full)
if __name__=='__main__':
    t0=time.time(); cnt=collections.Counter(v[0] for v in R.values()); TB={}
    for a,(n,e,k) in sorted(R.items()):
        if who(a).startswith('B:') or a in HOT or k not in('DD','D1'): continue
        if any((g,a) in proof.P and proof.P[(g,a)][2]=='equal' for g in('DD','D1','DDgen')): continue
        if ARG and a not in ARG and ARG[0]!='all': continue
        if time.time()-t0>100: print('more'); break
        if k=='D1':
            t=[x[3:] for x in calls(a) if x.startswith('vt:')][0]
            cls=re.match(r'\?\?1(.*@@)[A-Z]AE',n).group(1)
            if t=='012b1ab0': r=dtor_empty(a,cls,'CTypedListBase',HEADLIST,e,'')
            else:
                b,ev2=cls_libpk(int(t,16)); rt=tabs.A.get(int(t,16))
                b=b.rstrip('@'); ns=b.split('@')[1:]; b=b.split('@')[0]
                if len(ns)>1 or b=='' : print(a,'base',b,t); continue
                # slots of the base table
                k_=0
                w=int(t,16); sl=[]
                while True:
                    x=tabs.pe.u32(w); 
                    if x is None or tabs.pe.region(x)!='.text' or (k_ and w in STO): break
                    sl.append(selfn.get('%08x'%x,'%08x'%x)); k_+=1; w+=4
                dpos=[i for i,s in enumerate(sl) if s.startswith('??_G') or 'Deleting' in s or 'deleting' in s or 'VecDel' in s]
                TB[t]=(b,sl)
                if not dpos: print(a,n,'base table',t,b,'no deleting destructor slot',sl[:4]); continue
                decl='struct %s {   // table 0x%s\n'%(b,t.upper())+''.join('    virtual void v%d() = 0;\n'%i for i in range(dpos[0]))+'    virtual ~%s() { }\n};\n'%b
                if ns: decl='namespace %s {\n%s}\n'%(ns[0],decl); b=ns[0]+'::'+b
                r=dtor_empty(a,cls,b,'',e+'; base table 0x%s: %s'%(t.upper(),ev2),decl)
            print(a,k,r[1],finish(a,r[1],r[0],'D1','destructor of its own class over the base class'))
        elif 'in no table' in e and cnt[n]==1 and len(rowsof.get(bl(n),[]))==0:
            c=calls(a)[0]; x=deleter(a,selfn[c],n,e)
            if not x: print(a,'by hand',selfn[c][:60]); continue
            if tabs.pe.read(int(a,16),30)[21:22]==b'\x59': x=x.replace('namespace {\nvoid DeleteOne','#pragma optimize("s", on)\nnamespace {\nvoid DeleteOne')
            print(a,'DD',n,finish(a,n,x,'DD','deleting destructor of the class whose destructor it calls'))
        elif tabs.A.get(min([x for x,_ in tabs_of(a)] or [0])): print(a,'RTTI table: header recipe',n)
        else:
            u,new=renid(a,'ScalarDeletingDestructor')
            if not u: print(a,'identifier not found',selfn[a][:60]); continue
            print(a,'DDgen',new[:70],finish(a,new,leafline(u,new),'DDgen','generated name, retail class unknown'))
    proof.save(); print({k:(v[0],v[1][:4]) for k,v in TB.items()})
