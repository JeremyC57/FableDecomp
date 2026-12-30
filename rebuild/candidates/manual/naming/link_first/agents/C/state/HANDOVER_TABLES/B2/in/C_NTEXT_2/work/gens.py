"""gens.py: C++ stubs for the outside names of an object, written from the names themselves (llvm-undname); the bodies that matter are given by the test"""
import sys,re,struct,subprocess
B='SCRATCH/lanes/CD2/nt2/'
NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv'))
def und(r):
    b=open(B+f'obj/n/{r}.obj','rb').read(); _,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; o=[]
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if s==0 and c==2 and v==0: o.append(nm)
        i+=1+a
    return [n for n in o if n[0]=='?' and not n.startswith(('??_E','??_7','??_G','??_R'))]
def undname(names):
    t=subprocess.run(['llvm-undname'],input='\n'.join(names)+'\n',capture_output=True,text=True).stdout.split('\n'); d={}
    for i,l in enumerate(t):
        if l.startswith('?') and i+1<len(t): d[l.strip()]=t[i+1].strip()
    return d
def split(s,sep=','):
    o=[];k=0;c=''
    for ch in s:
        if ch in '<(': k+=1
        if ch in '>)': k-=1
        if ch==sep and not k: o.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): o.append(c.strip())
    return o
def qsplit(q):
    o=[];k=0;c='';i=0
    while i<len(q):
        if q[i]=='<' and not c.endswith('operator'): k+=1
        if q[i]=='>' and not c.endswith('operator'): k-=1
        if q.startswith('::',i) and not k: o.append(c);c='';i+=2;continue
        c+=q[i];i+=1
    return o+[c]
def fix(t):
    while '>>' in t: t=t.replace('>>','> >')
    return t
def bare(t): return fix(re.sub(r'\b(class|struct|enum|union) ','',t))
KEY=re.compile(r'\b(class|struct|enum|union) ')
def strip(q):
    o='';k=0
    for i,ch in enumerate(q):
        op=q[:i].endswith('operator') or q[:i].endswith(('operator<','operator-'))
        if ch=='<' and not op:k+=1
        elif ch=='>' and not op:k-=1
        elif not k:o+=ch
    return o
def types(t):
    """(key, qualified name) of every named type in the text, inner ones first"""
    o=[]
    for m in KEY.finditer(t):
        i=m.end();k=0;j=i
        while j<len(t):
            ch=t[j]
            if ch=='<':k+=1
            elif ch=='>':
                if not k:break
                k-=1
            elif not k and ch in ' ,*&)(':break
            j+=1
        o.append((m[1],t[i:j]))
    return o
FN=re.compile(r'^(?:(public|protected|private): )?(static )?(virtual )?(.*?)(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$')
def parse(d):
    """access, static, virtual, return, convention, qualified name, parameters, const"""
    m=FN.match(d)
    if not m: return None
    k=0;s=m[6];cut=None;i=0
    j=s.find('operator()(')
    start=j+10 if j>=0 else 0
    for i in range(start,len(s)):
        if s[i]=='<' and not s[:i].endswith('operator'):k+=1
        elif s[i]=='>' and not s[:i].endswith('operator'):k-=1
        elif s[i]=='(' and not k: cut=i;break
    e=s.rindex(')'); return m[1],m[2] or '',m[3] or '',m[4].strip(),m[5],s[:cut],s[cut+1:e],' const' if s[e+1:].strip().startswith('const') else ''
def gen(r,bodies={},data={},bases={},hand=(),own=True,more=(),top='',first=()):
    """bodies: 'A::B' or whole parameter form 'A::B(params)' -> text; data: class -> members; bases: class -> base list; hand: classes written by the test; first: classes to come first"""
    names=und(r); own0=NM[r]; G=own0.startswith('??_G'); own0='??1'+own0[4:].replace('PAXI@Z','@XZ') if own0.startswith('??_G') else own0; mine=([own0] if own and own0 not in names else [])+list(more); D=undname(names+[m for m in mine if m not in names]); used=set()
    cls={};keys={};nested={};stat={};tm={};fwd=[]
    def decl(key,q):
        if q in keys: return
        P=qsplit(q)
        for i in range(1,len(P)):
            o='::'.join(P[:i])
            if P[i-1][:1].isupper() and P[i-1][0]!='N' or o in cls or '<' in P[i-1]: decl('class',o) if o not in keys else 0
        for a in types(q[q.index('<'):] if '<' in q else ''): decl(*a)
        keys[q]=key;fwd.append(q)
    def isns(q): return q not in keys
    F=[]
    if G and own0 in names: names=[own0]+[x for x in names if x!=own0]
    for n in mine+[x for x in names if x not in mine]:
        d=D[n];p=parse(d)
        if not p:
            m=re.match(r'^(?:(public|protected|private): )?(?:static )?(.*)$',d);x=m[2];k=0;i=len(x)
            while i:
                i-=1;k+=(x[i]=='>')-(x[i]=='<')
                if x[i] in ' *&' and not k: break
            ty,q=x[:i+1].strip(),x[i+1:]; F.append((n,None,(m[1],ty,q)))
            for a in types(ty): decl(*a)
            if m[1]: c='::'.join(qsplit(q)[:-1]); decl('class',c); stat.setdefault(c,[]).append((m[1],ty,qsplit(q)[-1]))
            continue
        F.append((n,p,d)); acc,sta,vir,ret,cc,q,par,cst=p; P=qsplit(q)
        if acc: 
            c='::'.join(P[:-1]); decl('class',c); cls.setdefault(c,[]).append((n,p))
        for a in types(ret+' '+par+' '+(P[-1] if '<' in P[-1] else '')): decl(*a)
    for q in list(data)+list(bases):
        if q not in keys: decl('class',q)
    KT={'class':'class','struct':'struct','union':'union'}
    def wrap(q,body):
        P=qsplit(q);pre='';post=''
        for i,p in enumerate(P[:-1]):
            o='::'.join(P[:i+1]); pre+=f'namespace {p} {{ ';post+=' }'
        return pre+body+post
    L=[]
    outer=lambda q:next(('::'.join(qsplit(q)[:i]) for i in range(len(qsplit(q))-1,0,-1) if '::'.join(qsplit(q)[:i]) in keys),None)
    seenT=set()
    # forward declarations
    for q in fwd:
        if outer(q) or q in hand or outer(q) in hand: continue
        nm=qsplit(q)[-1]
        if keys[q]=='enum': L.append(wrap(q,f'enum {nm} {{ }};')); continue
        if '<' in nm:
            t=nm[:nm.index('<')];a=split(nm[nm.index('<')+1:nm.rindex('>')]); tq='::'.join(qsplit(q)[:-1]+[t])
            if tq not in seenT and tq not in hand: seenT.add(tq);L.append('namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class %s; }'%t if tq in('std::vector','std::list') else wrap(q,f'template <{", ".join("class" if not re.match(r"^-?[0-9]+$",x) else "int" for x in a)}> {keys[q]} {t};'))
        else: L.append(wrap(q,f'{keys[q]} {nm};'))
    def sig(p,name,inside):
        acc,sta,vir,ret,cc,q,par,cst=p; par='' if par=='void' else ', '.join(bare(x)+(' a%d'%i if x!='...' else '') for i,x in enumerate(split(par))); c='' if cc=='__thiscall' else cc+' '
        return f'{bare(ret)+" " if ret else ""}{c}{fix(name)}({par}){cst}'
    def body(n,p):
        q=p[5];k1=f'{q}({p[6]})'
        for k in (n,k1,q,strip(q)):
            if k in bodies: used.add(k); return bodies[k]
        ret=bare(p[3])
        if ret in('','void') or qsplit(q)[-1][:1]=='~': return '{ }'
        if ret.endswith('&'): return '{ return *(%s*)0; }'%ret[:-1].replace(' const','').strip()
        if ret.endswith('*') or ret in('bool','long','int','unsigned int','unsigned long','float','double') or p[3].startswith('enum '): return f'{{ return ({ret})0; }}'
        return '{ return *(%s*)0; }'%ret
    # classes
    order=[q for q in list(first)+[k for k in keys if k not in first] if q in keys]
    def cbody(q):
        nm=qsplit(q)[-1];s=''
        for t in keys:
            if outer(t)==q: s+= ('public: enum %s { }; '%qsplit(t)[-1]) if keys[t]=='enum' else f'public: {keys[t]} {qsplit(t)[-1]}; '
        for n,p in cls.get(q,[]):
            f=qsplit(p[5])[-1]; f=nm if qsplit(p[5])[-1]==nm else f
            if '<' in f and not f.startswith('operator') and f.lstrip('~')!=nm:   # member template
                t=f[:f.index('<')];a=split(f[f.index('<')+1:f.rindex('>')]);s+=f'{p[0]}: template <{", ".join("class A%d"%i for i in range(len(a)))}> {p[1]}{sig(p,t,1)}; ' if (t,p[6],len(a)) not in tm else '';tm[(t,p[6],len(a))]=1
            else: s+=f'{p[0]}: {p[1]}{p[2]}{sig(p,re.sub(r"<.*>$","",f) if "<" in nm and f.lstrip("~")==nm else f,1)}; '
        for a,t,x in stat.get(q,[]): s+=f'{a}: static {bare(t)} {x}; '
        return s+(' public: '+data[q] if q in data else '')+' friend int __cdecl ::main(); '
    def emit(q):
        if q in done or keys[q]=='enum' or q in hand: return
        done.add(q)
        for b in re.findall(r'(?:public|protected) ([\w:<>, ]+?)(?:, (?=public|protected)|$)',bases.get(q,'')):
            if b in keys: emit(b)
        o=outer(q)
        if o and o not in hand: emit(o)
        nm=qsplit(q)[-1]
        if q not in cls and q not in stat and q not in data and q not in bases and not any(outer(t)==q for t in keys): 
            byv=any(re.search(r'(^|, )'+re.escape(bare(q))+r'(, |$)',x or '') for _,p,_ in F if p for x in (bare(p[3]),bare(p[6])))
            if not byv: return
            b='public: long v; '
            if '<' in nm or q.startswith('std::'): b=''
        else: b=cbody(q)
        base=(' : '+bases[q]) if q in bases else ''
        t='template<> ' if '<' in nm else ''
        if o: out.append(f'{t}{keys[q]} {fix(bare(o))}::{fix(bare(nm))}{base} {{ {b}}};')
        else: out.append(wrap(q,f'{t}{keys[q]} {fix(bare(nm))}{base} {{ {b}}};'))
    done=set();out=[]
    for q in order: emit(q)
    # functions
    for n,p,d in F:
        if n in mine and p and p[0]: continue
        if not p:
            a,t,q=d;v=bodies.get(q,'');used.add(q) if q in bodies else 0;out.append(f'{bare(t)} {bare(q)}{v};');continue
        q=p[5];P=qsplit(q);last=P[-1]
        if p[0]:
            c='::'.join(P[:-1])
            if c in hand: continue
            f=last;nm=P[-2]
            if '<' in nm and last.lstrip('~')==nm: last=re.sub(r'<.*$','',last)
            t='template<> ' if '<' in f and not f.startswith('operator') and f.lstrip('~')!=nm else ''
            out.append(f'{t}{sig(p,bare(c)+"::"+bare(last),0)} {body(n,p)}')
        else:
            ns='::'.join(P[:-1])
            if '<' in last and last not in('operator<','operator<<','operator<=') :
                i=last.index('<',9 if last.startswith('operator<') else 0);t=last[:i];a=split(last[i+1:last.rindex('>')])
                k=(ns,t,p[6],len(a))
                if k not in tm: tm[k]=1;out.append(wrap(q,f'template <{", ".join("class A%d"%i for i in range(len(a)))}> {sig(p,t,1)};'))
                if n not in mine: out.append(wrap(q,f'template<> {sig(p,bare(last),1)} {body(n,p)}'))
            else: out.append(wrap(q,f'{sig(p,last,1)}'+(';' if n in mine else ' '+body(n,p))))
    miss=set(bodies)-used
    if miss: print(r,'bodies without a function:',miss)
    return top+'\n'.join(L+out)+'\n'
if __name__=='__main__':
    for r in sys.argv[1:]: print(gen(r))
