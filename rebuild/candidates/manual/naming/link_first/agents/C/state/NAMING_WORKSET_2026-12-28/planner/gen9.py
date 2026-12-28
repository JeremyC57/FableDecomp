"""gen9.py: the class is the shared template already, but the member has another form (member template, access, const): another switch of the shared header gives the decided form. Tries the switches of the header that
stand at a declaration of that member, first those that proved files with the decided call define."""
from gen7 import *
SH=['stlport/fable_map.h','stlport/fable_containers.h','stlport/fable_algorithm.h','engine/CCountedPointer.h','engine/CIntelligentPointer.h','engine/CVectorMap.h','stlport/fable_set.h','stlport/fable_list.h']
FAM={}
def family(h,fn):
    """switches in the #if lines around the declarations of fn in header h"""
    if (h,fn) in FAM:return FAM[h,fn]
    p=INC+h;o=collections.Counter()
    if os.path.exists(p):
        L=Q.rd(p).replace('\r\n','\n').split('\n');st=[]
        for i,l in enumerate(L):
            m=re.match(r'\s*#\s*(\w+)(.*)',l)
            if m:
                if m[1] in('if','ifdef','ifndef'):st.append([m[2]])
                elif m[1]=='elif' and st:st[-1].append(m[2])
                elif m[1]=='else' and st:st[-1].append('')
                elif m[1]=='endif' and st:st.pop()
                continue
            if re.search(r'(?<![\w.>])%s\s*\('%re.escape(fn),l.split('//')[0]) and st:
                for b_ in st[-2:]:
                    for q in b_:
                        for z in re.findall(r'FABLE_RETAIL_\w+',q):o[z]+=1
    FAM[h,fn]=[z for z,_ in o.most_common(40)];return FAM[h,fn]
def fnname(n):
    m=re.match(r'\?(\w+)@',n) or re.match(r'\?\?\$(\w+)@',n)
    if m:return m[1]
    m=re.match(r'\?(\?[0-9A-Z])(?:\?\$)?(\w+)@',n)
    return m and {'?1':'~'+m[2],'?0':m[2],'?4':'operator='}.get(m[1])
def main():
    H=how();F=[f for f in H if '/src/' in f and Q.fa(f) and current(f)[0] is not None];R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');DON=collections.defaultdict(collections.Counter);CD={};n=collections.Counter()
    dfs=lambda t:[m for m in re.findall(r'(?m)^[ \t]*#[ \t]*define[ \t]+(FABLE_RETAIL_\w+)',t)]
    for a,r in R.items():
        if isinstance(r,dict) and r['own']=='equal':
            D_=None
            for x,sn in r['calls']|({(a,r['ownname'])} if good(a,r) and a in DEC else set()):
                if '?$' in sn and x in DEC and fits(x,sn):
                    D_=D_ if D_ is not None else dfs(current(SXF[a])[0]);w=re.search(r'\?\$(\w+)',sn)[1]
                    for z in D_:DON[fnname(sn),w][z]+=1
    for f in F:
        a=Q.fa(f);r=R.get(a)
        if not isinstance(r,dict) or r['own']=='DIFFERENT':continue
        w=[(sn,DEC[x]) for x,sn in misfit(r) if x in DEC]+([(r['ownname'],DEC[a])] if a in DEC and r['ownname'] and not good(a,r) else []);t0=current(f)[0];D0=dfs(t0);C=[]
        for sn,R_ in w:
            fn,fr=fnname(sn),fnname(R_)
            if not fn or fn!=fr or '?$' not in sn or '?$' not in R_:continue
            c1=re.search(r'\?\$(\w+)@',re.sub(r'^\?\?\$\w+@.*?@\?\$','?$',sn));c2=re.search(r'\?\$(\w+)@',R_)
            hs=[h for h in SH if h in t0];fam=[z for h in hs for z in family(h,fn)];n['pairs']+=1
            dn=DON.get((fn,c2 and c2[1]),{});alt=sorted(dict.fromkeys(fam),key=lambda z:-dn.get(z,0));on=[z for z in D0 if z in fam]
            for z in alt[:9]:
                if z in on:x=re.sub(r'(?m)^[ \t]*#[ \t]*define[ \t]+%s\b.*\n'%z,'',t0);o='switch %s off'%z
                else:
                    x=t0
                    for y in on:
                        if y.split('_')[3:5]==z.split('_')[3:5]:x=re.sub(r'(?m)^[ \t]*#[ \t]*define[ \t]+%s\b.*\n'%y,'',x)
                    L=x.split('\n');k=next((q for q,l in enumerate(L) if re.match(r'\s*#',l)),next((q for q,l in enumerate(L) if not l.startswith('//')),0));x='\n'.join(L[:k]+['#define '+z]+L[k:]);o='switch %s'%z+(' in place of '+', '.join(on) if x.count('#define')<=t0.count('#define') else '')
                if x not in[c_[1] for c_ in C]:C.append((o,x))
        if C:CD[f]=C[:12]
    print(len(CD),'files',sum(map(len,CD.values())),n,flush=True);pickle.dump(CD,open(BD+'cand9.pkl','wb'));return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'switches',12);pickle.dump(dict(L),open(BD+'log9.pkl','wb'));tally(H)
