"""tohdr.py SECONDS: rows whose proven text gains a local model of a class that has a shared header (data/hdrgain.tsv): the local model goes, the shared header is included,
members it lacks become guarded add-only opt-ins; proven again like any row. -> data/tohdr.tsv; proven/<row>.cpp only when it proves."""
import sys,re,time; sys.path[:0]=['.','pylib']
from base import *; import run, selfmem, bb, manual, entries as EN
import respell as RS
from fixes import blank
IN_='rebuild/include/engine/'
def top(t):
    i=0
    for y in re.finditer(r'^(//[^\n]*|\s*)\n',t,re.M):
        if y.start()==i: i=y.end()
        else: break
    return i
def one(a,t,C,T,done):
    b=blank(t); cd=RS.classdef(b,C)
    if len(cd)!=1: return None,'%d local definitions of %s'%(len(cd),C)
    g=cd[0]; e=b.index(';',g[2])+1; body=re.sub(r'//[^\n]*','',t[g[1]+1:g[2]]); dec=[]; acc='public' if t[g[0]:g[1]].lstrip().startswith('struct') else 'private'; d=0; cur=''
    for ch in body:
        if ch=='{': d+=1
        if ch=='}': d-=1
        if ch==';' and d==0: dec.append(cur.strip()); cur=''
        else: cur+=ch
    D_=[]
    for z in dec:
        m=re.match(r'\s*((?:public|private|protected)\s*:\s*)+',z)
        if m: acc=re.findall(r'public|private|protected',m[0])[-1]; z=z[m.end():]
        D_.append((acc,re.sub(r'\s+',' ',z).strip()))
    h=IN_+C+'.h'; mac='FABLE_RETAIL_%s_HPORT_%s'%(C.upper(),a.upper()); inc='#include "engine/%s.h"'%C
    r=t[:g[0]]+t[e:]; r=re.sub(r'^(?:class|struct) %s;[^\n]*\n'%C,'',r,flags=re.M)
    if inc in r: return None,'includes the header already'
    i=top(r); hdr=open(bb.OV+'/'+h,encoding='latin1').read(); best=''
    macs=[z for z in dict.fromkeys(re.findall(r'^#ifdef (FABLE_RETAIL_%s(?:_CLASS|_RETAIL|_CTOR)?)$'%C.upper(),hdr,re.M))]
    for pre in [[]]+[[m] for m in macs]:
        need=[]
        for step in range(3):
            tt=r[:i]+''.join('#define %s\n'%m for m in pre+([mac] if need else []))+inc+'\n'+r[i:]
            v=run.prove_(a,tt,T)
            if v[0].startswith('PROVEN') and not v[1].startswith('missed') or v[0]==done: return tt,v
            best=v[1][:200]
            miss=[x for x in re.findall(r"C2039: '(~?\w+)' : is not a member of '%s'"%C,v[1])]
            new=[(ac,z) for ac,z in D_ if any(re.search(r'(?<![~\w])%s\b'%re.escape(x),z) for x in miss) and '{' not in z and 'virtual' not in z and (ac,z) not in need]
            if not new: break
            need+=new; ok=0
            for w in range(3):
                opt=[(h,mac,need[0][0],';\n    '.join(z for ac,z in need)+';','see EDITS.tsv %s'%a,' '.join(z for ac,z in need))]
                if not selfmem.write_optins(opt,bb.OV,ME,a,w): break
                tt=r[:i]+''.join('#define %s\n'%m for m in pre+[mac])+inc+'\n'+r[i:]; v=run.prove_(a,tt,T); best=v[1][:200]
                if v[0]=='PROVEN' or v[0]==done: return tt,v
            selfmem.drop_optins(opt,bb.OV)
    return None,best
if __name__=='__main__':
    OUT=ME+'/data/tohdr.tsv'
    if not os.path.exists(OUT): open(OUT,'w').write('row\tverdict\tclasses\tnote\n')
    dn={r['row'] for r in tsv(OUT)}; T0=time.time(); L=[r for r in tsv(ME+'/data/hdrgain.tsv') if r['row'] not in dn]; n=len(L)
    for r in L:
        if time.time()-T0>float(sys.argv[1]): break
        a=r['row']; t=open(ME+'/proven/%s.cpp'%a,encoding='latin1').read(); T=run.tasks(a); v0=EN.R[a]['verdict']; note=[]; ok=True
        Cs=re.findall(r'SHARED_HEADER_AVAILABLE (\w+)',r['gained'])
        B=[x for x in T if x[3] in('00a01b10','00a01b50','00a01b90','00a01c10')]
        if Cs==['CBaseObject'] and B:
            try:
                t0=open(path(ent[a]['Source']),encoding='latin1',newline='').read().replace('\r\n','\n'); t=manual.bip(t0,B,run.DM); v=run.prove_(a,t,B); rest=[x for x in T if x not in B]
                if v[0]=='PROVEN' and rest:
                    for s,X,P,h in rest:
                        t=run.bb.reb('rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'),t,[(X,P)],h,run.coffu.flags_of(ent[a]))[0]
                    v=run.prove_(a,t,T)
                ok=v[0]=='PROVEN'; note=[v[0]+' '+v[1][:250]]
            except Exception as e: ok=False; note=[repr(e)[:250]]
        else:
            for C in Cs:
                try: tt,v=one(a,t,C,T,v0)
                except Exception as e: tt,v=None,repr(e)[:200]
                note.append('%s: %s'%(C,v if tt is None else v[0]))
                if tt is None: ok=False; break
                t=tt
        if ok: open(ME+'/proven/%s.cpp'%a,'w',encoding='latin1',newline='').write(t)
        open(OUT,'a').write('\t'.join([a,'OK' if ok else 'no',' '.join(Cs),' | '.join(note).replace('\n',' ').replace('\t',' ')])+'\n'); n-=1
    print(n,'left')
