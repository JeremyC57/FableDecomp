#!/usr/bin/env python3
"""fold.py [ROW...]: rows whose stand-in is `struct K_Methods : K { declarations };` next to the shared header of K. The declarations move into the shared header (a copy in
tmp/fold/engine/, found first because it stands beside the trial source), the stand-in goes, its uses become K. Checked like every other row (prove.check). -> tmp/fold.json"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from prove import *
FD=T+'/tmp/fold'
def guard(b,at):
    """the opt-in macro of the innermost open #ifdef at a place of the text"""
    st=[]
    for m in re.finditer(r'^[ \t]*#[ \t]*(ifdef|ifndef|if|else|elif|endif)\b[ \t]*(\w+)?',b[:at],re.M):
        if m[1] in('ifdef','ifndef','if'): st.append((m[1],m[2],m.start()))
        elif m[1]=='endif': st.pop()
        else: st[-1]=('no',None,st[-1][2])
    return st
def hdr_add(K,decl,acc,fwd,H,DEF):
    """an opt-in block in every definition of K:  #ifdef FABLE_RETAIL_<K>_<F> / declaration / #endif ; DEF gets the macros the row must define"""
    p=FD+'/engine/%s.h'%K; q=W+'/rebuild/include/engine/%s.h'%K
    if not os.path.exists(q): raise RS.Hand('no shared header of '+K)
    t=H.get(K) or open(q,encoding='latin1',newline='').read().replace('\r\n','\n'); b=RS.blank(t); F=re.search(r'([~\w]+)\s*\(',decl)[1]
    L=RS.classdef(b,K)
    if not L: raise RS.Hand('no definition of %s in its header'%K)
    mac='FABLE_RETAIL_%s_%s'%(K.upper(),F.upper().replace('~','DTOR_')); used=0
    for s,o,_ in reversed(L):
        e=RS.match(b,o); bb=b[o+1:e]; m=re.search(r'[^;{}\n]*?(?<![\w~])%s\s*\([^)]*\)\s*(const)?'%re.escape(F),bb)
        if m:
            same=lambda z:re.sub(r'\b(public|private|protected)\s*:|\b(class|struct|enum|virtual)\b|\s+','',re.sub(r'(?<=[\w*&> ])\b\w+(?=\s*[,)])',lambda m:m[0] if m[0] in('long','int','bool','float','void','short','char') else '',z))
            if same(m[0])!=same(decl.rstrip(' ;')): raise RS.Hand('the shared header of %s declares %s otherwise: %s'%(K,F,m[0].strip()))
            g0=len(guard(b,o)); g=guard(b,o+1+m.start())[g0:]
            for k,w,_ in g:
                if k!='ifdef': raise RS.Hand('the shared header of %s declares %s under a condition'%(K,F))
                DEF.add(w)
            continue
        ls=t.rfind('\n',0,e)+1; at=ls if not t[ls:e].strip() else e; used=1
        t=t[:at]+('' if t[:at].endswith('\n') else '\n')+'#ifdef %s\n%s: %s%s\n#endif\n'%(mac,acc or 'public',decl,' public:' if acc!='public' else '')+t[at:]
        if fwd:
            hs=t.rfind('\n',0,s)+1; t=t[:hs]+'#ifdef %s\n'%mac+''.join(f+'\n' for f in dict.fromkeys(fwd))+'#endif\n'+t[hs:]
        b=RS.blank(t)
    if used: DEF.add(mac)
    H[K]=t; return p
def fwds(z,K,b):
    fw=['%s %s;'%(k,w) for k,w in re.findall(r'\b(class|struct) (\w+)\b(?!\s*[<:])',z) if w!=K]; ns=[]
    for w in re.findall(r'\b(C[A-Z0-9]\w+)\b(?=\s*(?:const\s*)?[*&])',re.sub(r'\b(class|struct) [\w:]+','',z)):
        g=re.search(r'\b(class|struct)\s+%s\b'%w,b); fw.append('%s %s;'%(g[1] if g else 'class',w))
    for w in re.findall(r'\b(CIVCountedPointer|CCountedPointer|CArray)<',z): fw.append('template <class> class %s;'%w)
    return [f for f in fw if ' '+K+';' not in f]
def fold(a,L,H,DEF):
    """L: plan rows of one row, all with the stand-in of a shared header; returns (text, header decls)"""
    t=PL.text(ent,a); decls=[]; full={}
    KM=None
    for r in L:
        m=re.match(r'shared header of (\w+) next to the stand-in (\w+)$',r['why']); K,KM=m[1],m[2]
        u=PL.D(r['N']); acc=re.match(r'(public|private|protected)',u)[1]
        if ' virtual ' in ' '+u.split('__')[0]: raise RS.Hand('virtual in retail: the header must declare the slot')
        u2=re.sub(r'\b%s::(?=[~\w]+(<|\())'%K,KM+'::',u,count=1).replace(acc+':','public:',1); RS.reset()
        try: t,_=RS.edit(t,r['X'],'#n',r['side']=='self',lambda s: u2 if s=='#n' else PL.D(s),PL.isns)
        except RS.Hand as e:
            if 'no difference' not in str(e): raise
        nn=RS.und(r['N'],PL.D); full['%s'%nn['fn']]='%s %s(%s)%s'%(nn['ret'],nn['fn'],', '.join(nn['args']),' const' if nn['const'] else '')
        t=RS.tidy('',t); decls.append((K,KM,RS.und(r['N'],PL.D)['fn'],acc))
    b=RS.blank(t); d=RS.classdef(b,KM)
    if len(d)!=1: raise RS.Hand('no single definition of '+KM)
    s,o,_=d[0]; e=RS.match(b,o); 
    if not re.search(r':\s*(public\s+)?%s\s*$'%K,b[s:o].strip()): raise RS.Hand('%s is not derived from %s alone'%(KM,K))
    body=b[o+1:e]
    if any('(' not in z for z in re.sub(r'\{[^{}]*\}',';',re.sub(r'\b(public|private|protected)\s*:','',body)).split(';') if z.strip()):      # a real class with members of its own: only the callee's declaration moves up
        for _,_,F,ac in decls:
            m=[m for m in re.finditer(r'(?:^|(?<=[;{}:\n]))[ \t]*([^;{}()\n]*?\b%s\s*\([^;{}]*\)\s*(?:const)?\s*;)[ \t]*(//[^\n]*\n)?'%re.escape(F),t[o+1:e])]
            if len(m)!=1: raise RS.Hand('%s has data members and %d declarations of %s'%(KM,len(m),F))
            z=re.sub(r'\s+',' ',m[0][1]).strip(); hdr_add(K,z,ac,fwds(z,K,b),H,DEF); t=t[:o+1+m[0].start()]+t[o+1+m[0].end():]
        return t,K
    outs=[]
    while 1:       # an inline body stays in the row, outside the class
        b=RS.blank(t); e=RS.match(b,o); body=b[o+1:e]
        if '{' not in body: break
        i=body.index('{'); j=RS.match(body,i); k=max(body.rfind(z,0,i) for z in ';}')+1; raw=re.sub(r'\b(public|private|protected)\s*:','',body[k:i]); sg=re.sub(r'\s+',' ',raw).strip()
        if re.search(r'\)\s*(const)?\s*:',sg) or not re.search(r'\w\s*\(',sg) or re.match(r'(~|%s\b|virtual|static|template)'%KM,sg): raise RS.Hand('%s has an inline body that is no plain member'%KM)
        real=t[o+1:e]; sg=re.sub(r'^inline ','',sg); g=re.search(r'([~\w]+)\s*\(',sg); outs.append('inline %s%s::%s %s'%(sg[:g.start()],K,sg[g.start():],real[i:j+1]))
        q=j+1; q+=len(re.match(r'\s*;?',body[q:])[0]); t=t[:o+1]+real[:k]+' '+sg+';\n'+real[q:]+t[e:]
    D=[re.sub(r'\s+',' ',z).strip() for z in re.sub(r'\b(public|private|protected)\s*:','',body).split(';') if z.strip()]
    if any('(' not in z for z in D): raise RS.Hand('%s has data members of its own'%KM)
    if any(z.startswith('virtual') for z in D): raise RS.Hand('%s has virtual members'%KM)
    A={F:ac for _,_,F,ac in decls}
    for z in D:
        F=re.search(r'([~\w]+)\s*\(',z)[1]
        if F in full and re.search(r'\w+_00\w{6}\b|Pointer\b.*Native|SimulationInfoPointer',z): z=full[F]
        if re.search(r'\w+_00\w{6}\b|Pointer\b.*Native|SimulationInfoPointer',z): raise RS.Hand('%s declares members with stand-in types'%KM)
        hdr_add(K,z+';',A.get(F,'public'),fwds(z,K,b),H,DEF)
    x=e+1; x+=len(re.match(r'\s*;[ \t]*(//[^\n]*)?\n?',t[x:])[0]); t=t[:s]+''.join(z+'\n' for z in outs)+t[x:]
    t,_=RS.sub(r'\b%s\b'%KM,lambda m:K,t); return t,K
if __name__=='__main__':
    os.makedirs(FD+'/engine',exist_ok=True); H={}; R={}; P=C.defaultdict(list); cl=claims(); bp=bplan(); texts={}
    for r in tsv(T+'/tmp/plan.tsv'):
        if re.match(r'shared header of (\w+) next to the stand-in (\w+)$',r['why']) and not held(cl,r['row']) and r['row'] not in bp: P[r['row']].append(r)
    for a,L in sorted(P.items()):
        if sys.argv[1:] and a not in sys.argv[1:]: continue
        H2=dict(H); DEF=set()
        try: t,K=fold(a,L,H2,DEF)
        except Exception as e: R[a]=dict(verdict='hand',note=str(e),ids=[r['i'] for r in L]); continue
        m=re.search(r'^[ \t]*#[ \t]*(include|define|pragma|ifndef|ifdef|if)\b',t,re.M); DEF={d for d in DEF if not re.search(r'#define\s+%s\b'%d,t)}
        if m: t=t[:m.start()]+''.join('#define %s\n'%d for d in sorted(DEF))+t[m.start():]
        for k,v in H2.items(): open(FD+'/engine/%s.h'%k,'w',encoding='latin1').write(v)
        q=check(a,t,L,L,where=FD)
        if q['verdict']=='PROVEN' and okown(q): H=H2; q['header']=K; texts[a]=t
        else:
            for k in H2:
                if H.get(k)!=H2[k]: (open(FD+'/engine/%s.h'%k,'w',encoding='latin1').write(H[k]) if k in H else os.remove(FD+'/engine/%s.h'%k))
        q['ids']=[r['i'] for r in L]; R[a]=q
    for a,t in texts.items():      # once more with the final headers
        q=check(a,t,P[a],P[a],where=FD)
        if q['verdict']!='PROVEN': R[a]=dict(q,ids=R[a]['ids'])
    json.dump(R,open(T+'/tmp/fold.json','w'),indent=0)
    for a,q in R.items(): print(a,q['verdict'],q.get('note','')[:200])
