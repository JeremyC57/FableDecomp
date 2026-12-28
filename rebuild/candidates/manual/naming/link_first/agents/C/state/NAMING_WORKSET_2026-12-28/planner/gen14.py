"""gen14.py: as gen13, for types that must be complete: the definition of the type comes from a landed row that holds it (with the switches and includes of that row), CCharString / CWideString and the pointer templates
from their shared headers. Proof: compile."""
from gen13 import *
from gen8 import _u
from gen7 import clsdef
FIXH={'CCharString':('FABLE_RETAIL_CCHARSTRING','fable_string.h'),'CWideString':('FABLE_RETAIL_CWIDESTRING','fable_string.h'),'CIntelligentPointer':('FABLE_RETAIL_CINTELLIGENTPOINTER','engine/CIntelligentPointer.h'),
      'CCountedPointer':(None,'engine/CCountedPointer.h'),'CDefPointer':(None,'engine/CDefPointer.h'),'CVectorMap':(None,'engine/CVectorMap.h'),'C3DVector':(None,'engine/C3DVector.h'),'C2DVector':(None,'engine/C2DVector.h')}
def main():
    H=how();MO=models();CD={};n=collections.Counter();F=[f for f in H if '/src/' in f and Q.fa(f) in DEC and current(f)[0]]
    R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');W=[f for f in F if not good(Q.fa(f),R.get(Q.fa(f))) and opn(DEC[Q.fa(f)])];und([DEC[Q.fa(f)] for f in W])
    need=collections.defaultdict(set)
    for f in W:
        for k,x in TY.findall(_u.get(DEC[Q.fa(f)],'')):
            if not x.startswith('std::') and x not in FIXH and k!='enum':need[x].add(f)
    TX={a:Q.wt(f) or '' for a,f in SXF.items()};DF=collections.defaultdict(list)
    words=collections.defaultdict(list)
    for x in need:words[x.split('::')[-1]].append(x)
    rx=re.compile(r'\b(?:class|struct)\s+(\w+)\b[^;{(]*\{')
    for a,t in TX.items():
        for w in {m for m in rx.findall(t)}&set(words):
            for x in words[w]:
                p=x.split('::');top=next((q for q in p if not re.match(r'N[A-Z]|LHA?$',q)),p[-1]);d=clsdef(t,top)
                if not d:continue
                s=t[d[0]:d[1]]
                if top!=w and not re.search(r'\b(?:class|struct)\s+%s\b[^;{(]*\{'%w,s):continue
                if len(p)>1 and re.match(r'N[A-Z]|LHA?$',p[0]):s='namespace %s {\n%s\n}'%(p[0],s)
                pro=[l for l in t.split('\n') if re.match(r'\s*#\s*(define FABLE_|include "(?!\.\.))',l)]
                DF[x].append((len(s)+40*len(pro),a,s,pro))
    for f in W:
        a=Q.fa(f);o=opn(DEC[a]);I=inst(DEC[a])
        if not I:continue
        fd,T=fw2(DEC[a]);T=[z for z in T if z not in FIXH];full=[z for z in T if z in DF];C=[];e0=rd(int(a,16),12);seen=set()
        used=[w for w in FIXH if re.search(r'\b%s\b'%w,I)]
        if not full and not used:n['no definition found']+=1;continue
        D1=['#define '+FIXH[w][0] for w in used if FIXH[w][0]];I1=['#include "%s"'%FIXH[w][1] for w in used if os.path.exists(INC+FIXH[w][1])]
        mo=sorted(MO.get(o,[]),key=lambda q:(rd(int(q[0],16),12)!=e0,len(q[2])))[:4]
        for v in range(3 if full else 1):
            DD=[];II=[];SS=[];src=[]
            for z in full:
                L=sorted(DF[z]);q=L[v] if v<len(L) else L[0];src.append(q[1]);DD+=[l for l in q[3] if 'define' in l];II+=[l for l in q[3] if 'include' in l]
                if q[2] not in SS:SS.append(q[2])
            wd=set(re.findall(r'\w+',' '.join(SS)+I));kp=lambda l:(lambda s:s in wd or s.startswith('fable_') and s!='fable_string' or s=='fable_string' and wd&{'CCharString','CWideString'} or any(q in wd for q in s.split('_')))((re.search(r'([\w]+)\.h',l) or [0,'?'])[1])
            II=[l for l in II if kp(l)];up=[w.upper() for w in wd if len(w)>3 and w[0].isupper()]+['STLP'];DD=[l for l in DD if any(re.search(r'(?:_|\b)%s(?:_|\b)'%w,l) for w in up) or 'NSCRIPT' in l]
            ftop=[d for d in fd if not any(re.search(r'\b%s\b'%re.escape(z.split('::')[-1]),d) for z in full) and not any(re.search(r'\b(?:class|struct) %s;'%w,d) for w in FIXH)]
            for b,nm,x in mo:
                y=fresh(f,x,{},b);h=head(y);bd=y[len('\n'.join(h)):].lstrip('\n');mt=[w for w in re.findall(r'[A-Za-z]\w{4,}',re.sub(r'\?\$\w+','',nm)) if w!='allocator'];keep=[];cut_=False
                for l in bd.split('\n'):
                    if re.match(r'\s*template\b[^<]',l) and not cut_:keep.append('@@');cut_=True
                    elif re.match(r'\s*#',l):
                        if any(re.search(r'\b_?%s'%re.escape(w),l,re.I) or w.upper() in l for w in mt if w not in o and w not in used):continue
                        keep.append(l)
                if '@@' not in keep:continue
                k=keep.index('@@');A=[l.strip() for l in keep[:k]];pr=[l for l in A if 'pragma' in l];de=[l for l in A if 'define' in l];ic=[l for l in A if 'include' in l and (v or kp(l))]
                L=list(dict.fromkeys(de+D1+DD))+list(dict.fromkeys(I1+ic+II))+ftop+SS+pr+[I]+keep[k+1:];key='\n'.join(L);z='\n'.join([l.replace('(the same template function, other types)','(the same template function)'+(', the types as in row %s'%', '.join('0x'+s.upper() for s in dict.fromkeys(src)) if src else '')) for l in h]+L).rstrip('\n')+'\n'
                if key in seen or missing(z) or braces(z):continue
                seen.add(key);C.append((v,'explicit instantiation as row %s, types of %s'%(b,','.join(src) or 'their headers'),z,flags(b)))
        if C:CD[f]=[q[1:] for q in sorted(C,key=lambda q:q[0])][:7];n['candidates']+=1
        else:n['no candidate']+=1
    print(n,flush=True);pickle.dump(CD,open(BD+'cand14.pkl','wb'));return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'instantiations with full types',7);pickle.dump(dict(L),open(BD+'log14.pkl','wb'));tally(H)
