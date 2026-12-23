#!/usr/bin/env python3
"""onto.py [SECONDS] [ROW...]: proven texts that gates.py stops because a stand-in became a local model of a class with a shared header. The local model goes, the shared
header is included in its place, and a member the header lacks is added to it in an opt-in block (fold.hdr_add; header copies in tmp/onto/engine/, which is found first because it
stands beside the trial source). Checked like every row (prove.check), then gates.py again. -> tmp/onto.json, tmp/onto/*.cpp"""
import sys,time; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
import fold as F, gates as G
from prove import *
OD=T+'/tmp/onto'; F.FD=OD
def drop(t,K,H,DEF,need):
    h=K if K in G.HD else G.HN[K][0]; b=RS.blank(t); L=RS.classdef(b,K)
    if not L: raise RS.Hand('no definition of %s'%K)
    decl=[]
    for s,o,_ in reversed(L):
        b=RS.blank(t); e=RS.match(b,o); body=re.sub(r'//[^\n]*','',t[o+1:e]); x=e+1; x+=len(re.match(r'\s*;',b[x:])[0])
        flat=RS.blank(body)
        while '{' in flat:
            i=flat.index('{'); j=RS.match(flat,i); k=max(flat.rfind(z,0,i) for z in ';}')+1; body=body[:i]+';'+body[j+1:]; flat=RS.blank(body)
        acc='public'
        for z in re.split(r';',body):
            m=re.findall(r'\b(public|private|protected)\s*:',z); acc=m[-1] if m else acc
            z=re.sub(r'\s+',' ',re.sub(r'\b(public|private|protected)\s*:','',z)).strip()
            if '(' in z and not re.match(r'(virtual|static|template|friend|typedef|enum|union)\b',z): decl.append((z,acc))
        w=b.rfind('\n',0,s)+1; pre=b[w:s].strip(); s0=s
        t=t[:s0]+t[x:]
    # forward declarations of K stay; the include goes before the first code
    m=re.search(r'^[ \t]*#[ \t]*include[^\n]*\n',t,re.M); inc='#include "engine/%s.h"\n'%h
    if inc.strip() not in t:
        last=[z for z in re.finditer(r'^[ \t]*#[ \t]*include[^\n]*\n',t,re.M) if '{' not in RS.blank(t)[:z.start()]]
        at=last[-1].end() if last else re.search(r'^(?![ \t]*//|[ \t]*$)',t,re.M).start(); t=t[:at]+inc+t[at:]
    hb=RS.blank(H.get(h) or open(W+'/rebuild/include/engine/%s.h'%h,encoding='latin1').read())
    for F1 in need:      # a member the header already has under an opt-in: the row asks for it
        for m in re.finditer(r'(?<![\w~:.>])%s\s*\('%re.escape(F1 or '?'),hb):
            for k,w,_ in F.guard(hb,m.start()):
                if k=='ifdef' and w: DEF.add(w)
    for z,acc in decl:
        fn=re.search(r'([~\w]+)\s*\(',z)
        if not fn: continue
        if fn[1] in(K,'~'+K) and re.search(r'(?<![\w~])%s\s*\('%re.escape(fn[1]),hb): continue
        try: F.hdr_add(h,re.sub(r'^inline ','',z)+';',acc,F.fwds(z,K,b),H,DEF)
        except RS.Hand as ex:
            if fn[1] in need: raise
    return t
def onto(a,t,ks,plan,H):
    DEF=set(); need={(RS.und(r['N'],PL.D) or {}).get('fn') for r in plan}
    for K in ks: t=drop(t,K,H,DEF,need)
    DEF={d for d in DEF if not re.search(r'#define\s+%s\b'%d,t)}; m=re.search(r'^[ \t]*#[ \t]*(include|define|pragma|ifndef|ifdef|if)\b',t,re.M)
    return t[:m.start()]+''.join('#define %s\n'%d for d in sorted(DEF))+t[m.start():]
if __name__=='__main__':
    os.makedirs(OD+'/engine',exist_ok=True); lim=float(sys.argv[1]) if sys.argv[1:] else 60; t0=time.time(); GT=json.load(open(T+'/tmp/gates.json')); RES=json.load(open(T+'/tmp/result.json')); P=rows()
    R=json.load(open(T+'/tmp/onto.json')) if os.path.exists(T+'/tmp/onto.json') else {}
    H={os.path.basename(p)[:-2]:open(p,encoding='latin1').read() for p in glob.glob(OD+'/engine/*.h')}
    for a in sys.argv[2:] or sorted(GT):
        if not GT[a][0] or a in R and not sys.argv[2:] or not RES.get(a,{}).get('text'): continue
        if time.time()-t0>lim: break
        ks=sorted({re.search(r'local model of (\w+)',s)[1] for s in GT[a][0] if 'local model of' in s}); pl=[r for r in P[a] if r['i'] in RES[a]['done']]; H2=dict(H)
        try:
            t=onto(a,RES[a]['text'],ks,pl,H2)
            for k,v in H2.items(): open(OD+'/engine/%s.h'%k,'w',encoding='latin1').write(v)
            q=check(a,t,pl,pl,where=OD); g=G.gate(a,t)
            if g[0] and q['verdict']=='PROVEN': q=dict(verdict='gate',note=str(g[0]))
        except Exception as e: q=dict(verdict='hand',note=repr(e)[:300])
        if q['verdict']=='PROVEN' and okown(q): H=H2; q['done']=RES[a]['done']; q['bad']=RES[a].get('bad',[]); q['headers']=[k for k in H2 if H2[k]!=(open(W+'/rebuild/include/engine/%s.h'%k,encoding='latin1').read().replace('\r\n','\n'))]
        else:
            for k in H2:
                if H.get(k)!=H2[k]: (open(OD+'/engine/%s.h'%k,'w',encoding='latin1').write(H[k]) if k in H else os.path.exists(OD+'/engine/%s.h'%k) and os.remove(OD+'/engine/%s.h'%k))
        R[a]=q; json.dump(R,open(T+'/tmp/onto.json','w'),indent=0)
    print(len(R),C.Counter(q['verdict'] for q in R.values()))
    for a,q in R.items():
        if q['verdict']!='PROVEN': print(a,q['verdict'],re.sub(r'Z:\S*\\','',q.get('note',''))[:190])
