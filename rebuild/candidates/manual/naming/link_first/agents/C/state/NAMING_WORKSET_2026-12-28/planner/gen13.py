"""gen13.py: a row whose decided name is a member of a class template or a template function: explicit instantiation written from the decided name itself, with the switches, includes and pragmas of a landed row that
instantiates the same template function (types may have another form than in gen4). Types: forward declaration (nested ones too) or their engine header. Proof: compile."""
from gen8 import *
from gen8 import _u
from gen4 import opn,INST,head,fresh,models,missing
TY=re.compile(r'\b(class|struct|enum|union) ((?:\w+::)*\w+)(?![\w:<])')
def inst(R):
    """C++ text of the explicit instantiation of the decided name"""
    u=_u.get(R)
    if not u or '`' in u:return None
    u=re.sub(r'^(?:public|protected|private): ','',u);u=re.sub(r'^(?:virtual|static) ','',u);u=re.sub(r'\b__(?:thiscall|cdecl) ','',u);u=re.sub(r'\b(?:class|struct|enum|union) (?=\w)','',u);u=re.sub(r'\(void\)','()',u)
    for _ in range(9):u=u.replace('>>','> >')
    # constructor / destructor: the name behind the last :: has no argument list
    m=re.search(r'::(~?)(\w+)<',u);
    d=0;k=None
    for i,c_ in enumerate(u):
        if c_=='<':d+=1
        elif c_=='>':d-=1
        elif d==0 and u.startswith('::',i):k=i
        elif d==0 and c_=='(':break
    if k is not None:
        q=re.match(r'::(~?)(\w+)<',u[k:]);w=re.search(r'(\w+)<',u[:k])
        cls=re.findall(r'(\w+)(?=<)',re.sub(r'<.*>$',lambda m:'<',u[:k])) if u[:k].endswith('>') else []
        if q and cls and q[2]==cls[-1]:
            e=k+2+len(q[1])+len(q[2]);d=0
            for i in range(e,len(u)):
                if u[i]=='<':d+=1
                elif u[i]=='>':
                    d-=1
                    if d==0:u=u[:e]+u[i+1:];break
    return 'template '+u.strip()+';'
def fw2(R,have=''):
    """forward declarations of every plain class, struct and enum of the name"""
    T=[];g=collections.OrderedDict()
    for k,n in TY.findall(_u.get(R,'')):
        if n.startswith('std::') or n in T:continue
        T.append(n);p=n.split('::');g.setdefault(tuple(p[:-1]),[]).append((k,p[-1]))
    o=[]
    for sc_,L in g.items():
        if len(sc_)==0:o+=['%s %s;'%q for q in L if not any(x.split('::')[0]==q[1] and '::' in x for x in T)];continue
        pre='';post=''
        for i,s in enumerate(sc_):
            ns=re.match(r'N[A-Z]|LH|LHA$',s) and (i==0);pre+='namespace %s { '%s if ns else 'class %s { public: '%s;post=(' }' if ns else ' };')+post
        o.append(pre+' '.join('%s %s;'%q if q[0]!='enum' else 'enum %s { };'%q[1] for q in L)+post)
    return o,T
def main():
    H=how();MO=models();CD={};n=collections.Counter();F=[f for f in H if '/src/' in f and Q.fa(f) in DEC and current(f)[0]]
    R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');W=[f for f in F if not good(Q.fa(f),R.get(Q.fa(f))) and opn(DEC[Q.fa(f)])];und([DEC[Q.fa(f)] for f in W])
    GL=[]
    for f in W:
        a=Q.fa(f);o=opn(DEC[a]);I=inst(DEC[a])
        if not I:n['name not read']+=1;continue
        fd,T=fw2(DEC[a]);C=[];e0=rd(int(a,16),12);seen=set();mo=MO.get(o,[])
        for b,nm,x in sorted(mo,key=lambda q:(rd(int(q[0],16),12)!=e0,len(q[2])))[:12]:
            y=fresh(f,x,{},b);h=head(y);bd=y[len('\n'.join(h)):].lstrip('\n');mt=[w for w in re.findall(r'[A-Za-z]\w{4,}',re.sub(r'\?\$\w+','',nm)) if w not in('allocator',)]
            keep=[];cut_=False
            for l in bd.split('\n'):
                if re.match(r'\s*template\b[^<]',l) and not cut_:keep.append('@@');cut_=True
                elif re.match(r'\s*#',l):
                    if any(re.search(r'\b_?%s'%re.escape(w),l,re.I) or w.upper() in l for w in mt if w not in o):continue
                    keep.append(l)
            if '@@' not in keep:continue
            eng=['#include "engine/%s.h"'%z.split('::')[0 if not re.match(r'N[A-Z]',z) else -1] for z in T if os.path.exists(INC+'engine/%s.h'%z.split('::')[0 if not re.match(r'N[A-Z]',z) else -1])]
            for nm2,E1,F1 in(('forward declared types',[],fd),('types from their headers',eng,[d for d in fd if not any('/%s.h'%w in e for e in eng for w in re.findall(r'\w+',d))])):
                if nm2[0]=='t' and not eng:continue
                L=[];k=keep.index('@@');inc=max([i for i,l in enumerate(keep) if '#include' in l and i<k] or [-1])
                L=keep[:inc+1]+E1+F1+keep[inc+1:k]+[I]+keep[k+1:];z='\n'.join([l.replace('(the same template function, other types)','(the same template function)') for l in h]+L).rstrip('\n')+'\n';key='\n'.join(L)
                if key in seen or missing(z) or braces(z):continue
                seen.add(key);C.append(('explicit instantiation as row %s, %s'%(b,nm2),z,flags(b)))
        if C:CD[f]=C[:8];n['candidates']+=1
        else:n['no model' if not mo else 'no candidate']+=1;GL.append(o)
    print(n,collections.Counter(GL).most_common(25),flush=True);pickle.dump(CD,open(BD+'cand13.pkl','wb'));return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'instantiations',8);pickle.dump(dict(L),open(BD+'log13.pkl','wb'));tally(H)
