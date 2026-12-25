"""leafhdr.py ROW... : second step of the class table tool. Takes the row's text of step 1 (work/fix2, whole virtual list in the row's own class) and moves the class out:
 - the class has a shared header: the header gets the switch FABLE_RETAIL_VT_<CLASS> (vtopt.py), the row defines it and includes the header;
 - it has none: engine/<Class>.h is written from the class of the row, members under the names of Ego_r.pdb by offset.
Other members' names in the row follow by offset. Result: work/fix3/<row>.pkl {ok, text, why, header, new}"""
import os,re,sys,pickle,subprocess,collections
import ct,edit,vtopt,recipes,rowfix2 as F
S,W,R=F.S,F.W,F.R; V=F.V
LAY=collections.defaultdict(dict); SIZE={}
for l in open(W+'ghidra_out/struct_layouts_egor.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    if c[0]=='@STRUCT': SIZE[c[1]]=int(c[2]); continue
    if len(c)>4 and c[4]!='_padding_': LAY[c[0]].setdefault(int(c[2]),c[4])
def layout(a,t,cl):
    """{offset: member} of the row's class, by clang's record layout"""
    p=ct.path(a); x=t.replace('__thiscall','__fastcall'); x='\n'.join(l for l in x.splitlines() if 'static_assert' not in l and 'STATIC_ASSERT' not in l)+'\nstatic int z_=sizeof(%s);\n'%cl
    cmd=[c for c in ct.BASE if c not in('-S','-emit-llvm')]+['-I'+S+'/wine/vc71rtm/include','-I'+R+'ov','-I'+W+'/rebuild/include','-I'+os.path.dirname(p),'-fsyntax-only','-Xclang','-fdump-record-layouts-complete','-x','c++','-']
    o=subprocess.run(cmd,input=x,capture_output=True,text=True,errors='replace').stdout; out={}; sz=None
    for b in o.split('*** Dumping AST Record Layout')[1:]:
        L=b.strip('\n').split('\n')
        if not re.match(r'\s*0 \|\s+(class|struct) '+re.escape(cl)+r'\s*$',L[0]): continue
        for l in L[1:]:
            m=re.match(r'\s*(\d+)(?::[\d-]+)? \|   (\S.*?)\s+(\w+)$',l)
            if m and '(base)' not in l and 'vftable' not in l: out.setdefault(int(m[1]),m[3])
            m=re.search(r'sizeof=(\d+)',l); sz=int(m[1]) if m else sz
        break
    return out,sz
RCP={}
def cutb(t,n,al,cl):
    """the row's own copies of base classes that stand in a shared header"""
    for q,c in cl:
        if F.sh(q)!=n and c in al and F.RC.get(c,(None,))[0] and edit.find(t,F.sh(q)): t=F.cut(t,F.sh(q))
    return t
def dtor_of(a,c,n,ub):
    """the destructor with its body, if the file of the class's deleting destructor has it inline and this one only declares it"""
    if re.search(r'~'+n+r'\s*\([^)]*\)\s*\{',ub): return ub
    for b,z in F.EM.items():
        if b==a or not F.DB['self'].get(b,'').startswith('??_G'+'@'.join(reversed(c.split('::')))+'@@'): continue
        p=R+f'fix2/{b}.pkl'; y=pickle.load(open(p,'rb')) if os.path.exists(p) else {'ok':0}
        if not y['ok']: continue
        u=y['text'].replace('\r\n','\n')
        if not edit.find(u,n): continue
        x,o,e=edit.find(u,n); s,it=edit.items(u,o,e)
        d=[u[i[1]:i[2]].strip() for i in it if i[0]=='member' and i[4]=='body' and '~'+n in s[i[1]:i[2]]]
        if not d: continue
        lo,_=layout(b,u,n); pn=LAY.get(c) or LAY.get(F.sh(c)) or {}; d=rename(d[0],{v:pn[k] for k,v in lo.items() if k in pn and pn[k]!=v},[])
        v=re.search(r'[ \t]*(virtual\s+)?~'+n+r'\s*\([^)]*\)\s*;',ub)
        if v: return ub[:v.start()]+'    '+d+ub[v.end():]
        i=ub.index('{')+1; k=ub.find('public:',i); k=k+7 if k>=0 else i
        return ub[:k]+'\n    '+d+ub[k:]
    return ub
def macro_txt(h):
    p=R+'ov/'+h; return open(p if os.path.exists(p) else W+'rebuild/include/'+h,errors='replace').read()
def encl(t,pos):
    """switches of the #ifdef / #if defined groups round a place, without the include guard"""
    st=[]
    for m in re.finditer(r'^[ \t]*#[ \t]*(ifdef|ifndef|if|else|elif|endif)\b([^\n]*)',t[:pos],re.M):
        k,x=m.groups()
        if k in('ifdef','if'): st.append(re.findall(r'(?<!!)defined\s*\(?(\w+)|^\s*(\w+)\s*$',x)[:1] if k=='if' else [(x.split()[0],'')])
        elif k=='ifndef': st.append([])
        elif k in('else','elif'): st[-1]=[]
        elif st: st.pop()
    return [a or b for z in st for a,b in z]
def rename(t,mp,skip):
    """names of members, outside comments and strings"""
    if not mp: return t
    s=edit.strip(t); out=[]; i=0
    for m in re.finditer(r'(?<![\w:~])('+'|'.join(sorted(map(re.escape,mp),key=len,reverse=True))+r')(?!\w)',s):
        if any(a<=m.start()<b for a,b in skip): continue
        out.append(t[i:m.start()]+mp[m[1]]); i=m.end()
    return ''.join(out)+t[i:]
def step(a,force=None):
    z=pickle.load(open(R+f'fix2/{a}.pkl','rb'))
    if not z['ok']: return dict(ok=False,why='step 1: '+z['why'])
    t=z['text'].replace('\r\n','\n'); r=F.Row(a); r.ncl=0
    cl=[(q,c) for q,(c,_) in r.ds.items() if edit.find(t,F.sh(q))] or [(F.sh(c),c) for c,_ in r.ds.values() if edit.find(t,F.sh(c))]
    if not cl: return dict(ok=True,text=z['text'],why='',header=None,note='class not in the row')
    hs={}; notes=[]; lines=[]
    al={b for _,c in cl for b in F.allbases(c)}; cl.sort(key=lambda z:(F.sh(z[0])+'@' not in (r.leaf or ''),z[1] in al))      # the row's own class first, never a base of another
    q,c=cl[0]; n=F.sh(q)
    h='engine/%s.h'%c.replace('::','_'); 
    if not os.path.exists(W+'rebuild/include/'+h) and os.path.exists(W+'rebuild/include/engine/%s.h'%F.sh(c)): h='engine/%s.h'%F.sh(c)
    lo,sz=layout(a,t,('' if '::' not in c or '::' in q else '')+(q if edit.find(t,n) else c)); pn=LAY.get(c) or LAY.get(F.sh(c)) or {}
    mp={v:pn[k] for k,v in lo.items() if k in pn and pn[k]!=v and re.fullmatch(r'\w+',pn[k])}
    bs=[b for b in F.bases(c) if F.RC.get(b,(None,))[0]]
    # classes that are members by value and stand in a header of this run or of the tree: their header instead of the row's copy
    vm=[x for x in dict.fromkeys(re.findall(r'^[ \t]*(?:class\s+|struct\s+)?(\w+)\s+\w+\s*;',edit.strip(t[edit.find(t,n)[1]:edit.find(t,n)[2]]),re.M)) if x!=n and x not in bs and F.RC.get(x,(None,))[0] and edit.find(t,x)]
    for x in vm: t=F.cut(t,x)
    bs+=vm
    f=edit.find(t,n); x,o,e=f; e2=t.find(';',e)+1; body=t[t.rfind('\n',0,x)+1:e2]
    if os.path.exists(W+'rebuild/include/'+h):
        if c not in RCP:                                   # the header as it is may have the whole list behind a switch of its own: then it is not changed
            z2=recipes.recipe(c); RCP[c]=z2[0] if z2[0] else None
        if not RCP[c] and (not os.path.exists(R+'ov/'+h) or vtopt.sw(c) not in open(R+'ov/'+h,errors='replace').read()):
            m=vtopt.optin(c,h,V,[vtopt.sw(b) for b in F.bases(c) if os.path.exists(R+'ov/engine/%s.h'%b.replace('::','_')) and vtopt.sw(b) in open(R+'ov/engine/%s.h'%b.replace('::','_'),errors='replace').read()])
            if not m.startswith('ok'): return dict(ok=False,why='header: '+m,header=h)
        t2=F.cut(cutb(t,n,al,cl),n); s=edit.strip(t2)
        for u in ['#define '+vtopt.sw(c),'#define FABLE_RETAIL_'+F.sh(c).upper()]:
            if (u.split()[1] in macro_txt(h)) and u not in t2: lines.append(u)
        for b in bs: lines+=[l for l in F.RC[b][0] if l not in lines]
        ht=macro_txt(h); g=edit.finds(ht,F.sh(c)); en=min((encl(ht,x[0]) for x in g),key=len) if g else []
        lines=['#define '+m for m in en if '#define '+m not in lines]+lines
        lines.append('#include "%s"'%h); new=False
        if not RCP[c]:
            z2=recipes.recipe(c); RCP[c]=z2[0] if z2[0] else None
        if RCP[c]: lines=list(RCP[c])
    else:
        if force is None and os.path.exists(R+'ov/'+h): new=False
        else:
            g='FABLE_ENGINE_%s_H'%h[7:-2].upper(); inc,fw,_=edit.forwards(V,[c])
            pre=[]
            for b in bs:
                for l in F.RC[b][0]: 
                    if l.startswith('#define'): pre+=['#ifndef '+l.split()[1],l,'#endif'] if l not in pre else []
                    elif l not in pre: pre.append(l)
            ub=rename(body,mp,[]); ub=re.sub(r'// Virtual functions as retail declares them.*','// Every virtual function of the class, in the order of the FableWin.pdb class record.',ub)
            ub=dtor_of(a,c,n,ub)
            nsp=c.split('::')[:-1]; 
            n0=F.sh(c); ub=re.sub(r'\bstruct\s+'+n+r'\s*:\s*(?:public\s+)?',"class "+n+' : public ',ub,count=1); ub=re.sub(r'(class '+n+r' : public \w+(?:::\w+)*\s*,\s*)(?!public)',r'\1public ',ub,count=1)
            ub='\n'.join(l for i,l in enumerate(ub.split('\n')) if l.strip() or i==0)
            tx=f'#ifndef {g}\n#define {g}\n// {c}: base and virtual functions of FableWin.pdb\'s class record, members of Ego_r.pdb.\n#include "rebuild_abi.h"\n'+'\n'.join(pre+inc+fw)+'\n'+''.join(f'namespace {q_} {{\n' for q_ in nsp)+ub.rstrip()+'\n'+'}\n'*len(nsp)
            tx+='#endif\n'; os.makedirs(R+'ov/engine',exist_ok=True); open(R+'ov/'+h,'w').write(tx); new=True
        t2=F.cut(cutb(t,n,al,cl),n); lines=[]
        for b in bs: lines+=[l for l in F.RC[b][0] if l not in lines]
        lines.append('#include "%s"'%h)
    t2=rename(t2,mp,[]); 
    # opt-ins for what the row's class declared itself (constructor, helpers)
    F.HD.clear(); F.MC.clear(); best=None
    for place in ('after','top'):
        try: ok,x_,why,no=F.finish(r,t2,list(lines),[],[],place,[],[],[])
        except Exception as ex: ok,x_,why,no=False,None,'script: %r'%ex,[]
        if ok: return dict(ok=True,text=x_,why='',header=h,new=new,members=mp,notes=no,cl=r.cl,cls=c)
        best=best or (x_,why)
    return dict(ok=False,text=best[0],why=best[1],header=h,new=new,members=mp)
if __name__=='__main__':
    os.makedirs(R+'fix3',exist_ok=True); A=sys.argv[1:] or sorted(f[:8] for f in os.listdir(R+'fix2'))
    dep=lambda a:max([len(F.allbases(c)) for c,_ in F.Row(a).ds.values()] or [0]) if a in F.EM else 0
    A=sorted(A,key=lambda a:(dep(a),a))
    for a in A:
        try: z=step(a)
        except Exception as ex: z=dict(ok=False,why='script: %r'%ex)
        if z.get('new') and not z['ok']: os.remove(R+'ov/'+z['header'])
        if z.get('new') and z['ok']: n2=z['cls']; F.RC[n2]=(['#include "%s"'%z['header']],z['header']); pickle.dump(F.RC,open(R+'recipes.pkl','wb'))
        pickle.dump(z,open(R+f'fix3/{a}.pkl','wb')); print(a,'OK' if z['ok'] else 'NO',z.get('header'),'new' if z.get('new') else '',z['why'][:220],z.get('members') or '',flush=True)
