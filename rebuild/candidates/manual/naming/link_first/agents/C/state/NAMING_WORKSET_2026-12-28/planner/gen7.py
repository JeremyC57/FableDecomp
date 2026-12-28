"""gen7.py: a local container class whose member stands for a member of a shared container template (std::vector, list, map, _Rb_tree, CVectorMap, CCountedPointer ...) gives way to a typedef of that template;
switches and includes come from a proved file that calls the same address under the decided name. Proof: compile."""
from gen8 import *
from gen8 import _u
KW={'vector':('std::vector','stlport/fable_containers.h'),'_Vector_base':('std::vector',''),'list':('std::list','stlport/fable_containers.h'),'_List_base':('std::list','stlport/fable_containers.h'),'map':('std::map','stlport/fable_map.h'),'_Rb_tree':(None,'stlport/fable_map.h'),
    'CVectorMap':('CVectorMap','engine/CVectorMap.h'),'CCountedPointer':('CCountedPointer','engine/CCountedPointer.h'),'CIVCountedPointer':('CIVCountedPointer',''),'CIntelligentPointer':('CIntelligentPointer','engine/CIntelligentPointer.h'),'CDefPointer':('CDefPointer',''),'CTBaseSingleton':('CTBaseSingleton','')}
def owner(R):
    """decided name -> (template word, C++ type of the class, method) by the demangler"""
    u=_u.get(R)
    if not u:return None
    m=re.search(r'__(?:thiscall|fastcall|cdecl|stdcall) (.*)$',u)
    if not m:return None
    s=m[1];d=0;cut_=None
    for i,c_ in enumerate(s):
        if c_=='<':d+=1
        elif c_=='>':d-=1
        elif d==0 and s.startswith('::',i):cut_=i
        elif d==0 and c_=='(':
            if s[i-8:i]!='operator':break
    if cut_ is None:return None
    ty=s[:cut_];fn=s[cut_+2:];fn=fn[:fn.index('(')] if '(' in fn and not fn.startswith('operator()') else 'operator()';w=re.match(r'(?:\w+::)*(\w+)<',ty)
    if not w:return None
    for x in(', class std::allocator<',', struct std::allocator<'):              # default arguments go
        if x in ty and w[1] in('vector','list','_List_base','_Vector_base'):ty=ty[:ty.index(x)]+(' >' if ty[:ty.index(x)].endswith('>') else '>')
    if w[1]=='_List_base':ty=ty.replace('_List_base<','list<',1)
    if w[1]=='_Vector_base':ty=ty.replace('_Vector_base<','vector<',1)
    if w[1]=='_Rb_tree':
        a=splitp(ty[ty.index('<')+1:-1])
        if len(a)<3:return None
        p=a[1];q=splitp(p[p.index('<')+1:-1]) if '<' in p else []
        if '_Select1st' in a[2] and len(q)==2:ty='std::map<%s, %s >'%(re.sub(r' const$','',q[0]),q[1])
        elif '_Identity' in a[2]:ty='std::set<%s >'%a[0]
        else:return None
        if 'less<' not in a[3]:ty=ty[:-2]+', %s >'%a[3]
    ty=re.sub(r'\b(class|struct|enum) ','',ty).replace('>>','> >').replace('>>','> >');return w[1],ty,fn
def clsdef(t,S):
    b=bare(t);m=re.search(r'(?m)^[ \t]*((?:template\s*<[^>]*>\s*)?(?:class|struct)\s+%s\b)[^;{(]*\{'%re.escape(S),b)
    if not m:return None
    j=blk(b,m.end()-1);k=b.find(';',j) if j else -1
    if j is None or k<0:return None
    if b[j+1:k].strip():return None                                             # an object is declared with the class
    e=t.find('\n',k);return m.start(),(e if e>0 else len(t)),t[m.end():j]
def ptrs(body):
    """data members of the local class in order"""
    b=bare(body);o=[];d=0;buf=''
    for c_ in b:
        if c_ in'{(':d+=1
        if c_ in'})':
            d-=1
            if d==0 and c_=='}':buf=''
            continue
        if d:
            if d==1 and c_=='(':buf+='('
            continue
        if c_==';':
            if '(' not in buf and not re.search(r'\b(typedef|friend|using|static)\b',buf):
                o+=[(re.findall(r'\w+',q)[-1],'*' in buf) for q in buf.split(',') if re.findall(r'\w+',q)]
            buf=''
        else:buf+=c_
    return o
MEM={'vector':['_M_start','_M_finish','_M_end_of_storage'],'CCountedPointer':['Data','Info']}
def main():
    H=how();F=[f for f in H if '/src/' in f and Q.fa(f) and current(f)[0] is not None];R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');DON=collections.defaultdict(list)
    for a,r in R.items():
        if isinstance(r,dict) and r['own']=='equal':
            for x,sn in r['calls']:
                if x in DEC and fits(x,sn):DON[x].append(a)
    W={}
    for f in F:
        r=R.get(Q.fa(f))
        if isinstance(r,dict) and r['own']!='DIFFERENT':W[f]=[(sn,DEC[x],x) for x,sn in misfit(r) if x in DEC and '?$' in DEC[x] and sn[:1]=='?']
    und([z for w in W.values() for q in w for z in q[:2]]);CD={};n=collections.Counter()
    for f,w in W.items():
        a=Q.fa(f);t0=current(f)[0];C=[];al=None
        G=collections.defaultdict(list)
        for sn,R_,x in w:
            s=scope(toks(sn));o=owner(R_)
            if not s and o:
                m=re.match(r'\?(\?[0-9A-Z_]|\w+@)\?\$(\w+)@',sn)
                if m and m[2] not in KW and o[0] in('vector','_Vector_base','list','_List_base','CVectorMap','CCountedPointer','CIVCountedPointer'):s=(m[1].rstrip('@'),['<'+m[2]])
            if not s or not o or not s[1] or o[0] not in KW:n['form not read']+=1;continue
            G[s[1][0]].append((s[0],o,R_,x))
        for S,ms in G.items():
            TP=S[0]=='<';S=S.lstrip('<')
            if os.path.exists(INC+'engine/%s.h'%S):n['a class of the engine']+=1;continue
            tys={o[1] for _,o,_,_ in ms}
            if TP:tys={re.sub(r'<.*','',o[1]) for _,o,_,_ in ms}
            if len(tys)!=1:n['one class for more types']+=1;continue
            ty=tys.pop();c0=clsdef(t0,S)
            if not c0:n['class not found']+=1;continue
            i,j,body=c0;kw=ms[0][1][0];pt=ptrs(body)
            for v in(0,1,2):
                don=[g for _,_,_,x in ms for g in DON.get(x,())];don=sorted(set(don),key=lambda g:-don.count(g));g=don[v-1] if v and v<=len(don) else None
                if v and not g:break
                t=t0[:i]+'typedef %s %s;'%(ty,S)+t0[j:]
                if TP:t=re.sub(r'\b%s(?=\s*<)'%S,ty,t0[:i]+t0[j:])
                elif S==ty.split('::')[-1].split('<')[0]:t=t0[:i]+t0[j:]
                M=MEM.get(kw)
                if M and len(pt)>=len(M)-1:
                    for (p,_),q in zip(pt,M):t=re.sub(r'(\.|->)\s*%s\b(?!\s*\()'%re.escape(p),r'\g<1>'+q,t)
                for sf,o,R_,_ in ms:
                    if sf[0]=='?' or not re.match(r'\w+$',sf):continue
                    if o[2]=='operator=':t=re.sub(r'(\w[\w.>()\-]*?)(\.|->)%s\(([^;]*)\);'%sf,lambda m:('*' if m[2]=='->' else '')+m[1]+' = '+m[3]+';',t)
                    elif re.match(r'\w+$',o[2]) and o[2]!=sf:t=re.sub(r'(\.|->)%s\s*\('%sf,r'\g<1>'+o[2]+'(',t)
                    elif o[2][:1]=='~':t=re.sub(r'(\.|->)%s\s*\('%sf,r'\g<1>~'+S+'(',t)
                inc=[KW[kw][1]] if KW[kw][1] else [];de=[]
                if g:
                    gt=current(SXF[g])[0];de=[l.strip() for l in gt.split('\n') if re.match(r'#define FABLE_RETAIL_\w+\s*$',l)];inc=re.findall(r'(?m)^#include "((?:stlport|engine)/[^"]+)"',gt)
                    inc=[z for z in inc if z.startswith('stlport/') or any(z=='engine/%s.h'%q for q in re.findall(r'\w+',ty))] or inc[:3]
                    de=[z for z in de if re.search(r'STLP|VECTORMAP|COUNTEDPOINTER|INTELLIGENT|DEFPOINTER|SINGLETON',z) or re.search('|'.join(q.upper() for q in re.findall(r'\w{4,}',ty)),z)]
                de=[z for z in de if z not in t];inc=[z for z in inc if '"%s"'%z not in t]
                FD=fwd([_u.get(R_,'') for _,_,R_,_ in ms],t)
                L=t.split('\n');k=next((q for q,l in enumerate(L) if re.match(r'\s*#',l)),next((q for q,l in enumerate(L) if not l.startswith('//')),0));t='\n'.join(L[:k]+de+['#include "%s"'%z for z in inc]+FD+L[k:])
                if a in DEC:t=re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],t,count=1) if LEAF.search(t) else leafline(f,t)
                if braces(t)==0 and t not in[c_[1] for c_ in C]:C.append(('%s -> %s%s'%(S,ty,' (switches as in %s)'%g if g else ''),t))
        if C:CD[f]=C[:8]
        elif w:n['files without a candidate']+=1
    pickle.dump(CD,open(BD+'cand7.pkl','wb'));print(len(CD),'files',sum(map(len,CD.values())),n,flush=True);return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'containers',8);pickle.dump(dict(L),open(BD+'log7.pkl','wb'))
    H,CD=main();L=improve(CD,H,'containers, second class',8);pickle.dump(dict(L),open(BD+'log7b.pkl','wb'));tally(H)
