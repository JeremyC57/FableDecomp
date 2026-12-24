"""curetable2.py [ROW...] : the cure table with two means, edits nothing (scope, comparison and limits as in curetable.py):
 1. opt-ins that the shared headers already have for the home (optcands.py -> $L/cure/OPT.tsv, only blocks that carry their own '#pragma optimize'): '#define M' at the top of the row;
    placement a = the define only; b = the define and the header itself read before the row's first include, then the row's own '#pragma optimize' lines again; c = the define, and the row's pragma lines moved behind the includes;
 2. on top of what 1 gave, the pragma settings of curetable.py (header state + end state).
A step is kept only when the own function and all class tables are the same as at HEAD, no landed copy that was at its home gets worse, and more pairs are cured. Output $L/cure/CURE2.tsv; the changed text of every row with a cure in $L/cure/text/ROW.cpp.
pairs_cured_by: per pair the home and the means that cured it (placement:opt-in, or pragma:setting); '(gone)' = the object no longer holds the copy. A pair counts as cured only with the bytes and relocation names of the home's landed object, which is byte for byte Fable.exe's function."""
import os,sys,re,time,collections
os.environ.setdefault('TC_TIMEOUT','45')   # wine cl never ends on some '#error' lines; a normal compile takes a few seconds
FAST=bool(os.environ.get('FAST'))   # FAST=1: first pass, means 'text' and 'decl' and the opt-ins and pragmas already right for the same home elsewhere
OPTFIRST=bool(os.environ.get('OPTFIRST'))   # the shared headers' opt-ins before a declaration (main, 2026-12-24)
A_=sys.argv[1:]; sys.argv[1:]=[]; sys.path.insert(0,os.environ['KEEP'])
import curetable as C
T=C.T; D=C.D; ent=C.ent; X_=os.environ.get('SUB',''); TX=D+'/text'+X_; OB=D+'/o'+X_; os.makedirs(TX,exist_ok=True); os.makedirs(OB,exist_ok=True); OP=collections.defaultdict(list)
for l in open(D+'/OPT.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[4]=='y': OP[q[0]].append((q[2],q[3][len('rebuild/include/'):]))
for l in open(D+'/OPT3.tsv'):      # donors.py: opt-ins of rows whose copy is right, and opt-ins whose header block names the home; no pragma of their own: placement a only
    q=l.rstrip('\n').split('\t'); OP[q[0]].append((q[1],''))
OLD={q[0]:q[2] for q in (l.rstrip('\n').split('\t') for l in open(D+'/CURE.tsv'))}
def place(s,m,h,how):
    if re.search(r'^#define %s\b'%m,s,re.M): return None
    i=re.search(r'^[ \t]*#',s,re.M); inc=re.search(r'^[ \t]*#[ \t]*include',s,re.M)
    if not i or not inc: return None
    pr=[x[0] for x in re.finditer(r'^#pragma optimize\(.*\).*\n',s[:inc.start()],re.M)]; t=s[:i.start()]+'#define %s\n'%m+s[i.start():]
    if how=='a': return t
    if how=='b':
        if not pr: return None
        j=re.search(r'^[ \t]*#[ \t]*include',t,re.M).start(); k=re.search(r'^#pragma optimize',t,re.M).start(); body=t[:j]
        for p in pr: body=body.replace(p,'',1)
        return body+'#include "%s"\n'%h+''.join(pr)+t[j:]
    return C.change(t,'dk')
HIT=collections.Counter(); MISS=collections.Counter()   # per (home, opt-in): rows where it changed the pair to right / rows tried without that
import tdecl as TD, json
TEXT={'004aaa60':(r'(CScriptThing::GetPThing\s*\(\s*\)\s*const\s*)\{[^}]*\}',['{ const CScriptThing* imp = PImp.Data; if (!imp) return 0; return imp->GetPThing(); }']),
 '004ab130':(r'(CScriptThing::IsAlive\s*\(\s*\)\s*const\s*)\{[^}]*\}',['{ return !PImp.IsNull() && PImp->IsAlive(); }','{ return PImp.Data != 0 && PImp.Data->IsAlive(); }'])}      # the landed home's own text in place of the row's
SF=D+'/stats%s.json'%X_
if os.path.exists(SF): z=json.load(open(SF)); HIT.update({tuple(k.split('|')):v for k,v in z[0].items()}); MISS.update({tuple(k.split('|')):v for k,v in z[1].items()})
def row(a):
    kv=ent.get(a)
    if not kv: return [a,'','no catalog line']
    s=C.text(kv); f=C.own(a,s); o=OB+'/r.obj'
    os.environ['TC_TIMEOUT']='45'; th=time.time()
    if C.comptext(s,o,kv) is not True: return [a,'','HEAD does not compile']
    lim=str(max(10,int(4*(time.time()-th))))      # a trial gets 4 times the row's own compile time, at least 10 s: cl hangs on some syntax errors
    F0,V0=C.read(o); R0=C.rate(o,F0); st=lambda F,g,h: g not in F or F[g][:2]==C.home(h).get(g,(0,0))[:2]
    U0=TD.undef(o); pre=[x for x in C.P[a] if st(F0,x[1],x[0])]; todo=[x for x in C.P[a] if x not in pre]
    if f and f not in F0: f=re.sub('A0x[0-9a-f]{8}@','A0x0@',f)      # C.read writes every unnamed namespace as A0x0
    if f not in F0: return [a,'','own function not read']
    if not todo: return [a,'','no used copy differs any more: %d'%len(pre)]
    zr=time.time(); cut=[]
    def ev(t):
        q=OB+'/n.obj'
        if time.time()-zr>200:      # one row gets 200 s of trials
            if not cut: cut.append(1); no.append('row stopped after 200 s of trials')
            return None
        if t is None: return None
        os.environ['TC_TIMEOUT']=lim; ok=C.comptext(t,q,kv); os.environ['TC_TIMEOUT']='45'
        if ok is not True: return None
        F,V=C.read(q); R=C.rate(q,F); nu=[n for n in TD.undef(q)-U0 if n not in C.SB.AT]; cur=[x for x in todo if st(F,x[1],x[0])]; bad=[x for x in todo if x not in cur]
        worse=[n for n in R0 if R0[n] and not R.get(n,True)]+[n for n in R if n not in R0 and not R[n]]; better=[n for n in R0 if not R0[n] and R.get(n,True)]
        lost=[x for x in pre if not st(F,x[1],x[0])]; nohome=[n for n in F if n not in C.AT and n in F0 and F[n][2]==2 and F[n][:2]!=F0[n][:2]]+[n for n in F if n not in F0 and n not in C.AT]
        own=F.get(f,(0,))[:2]==F0[f][:2]
        return dict(ok=own and V==V0 and not worse and not lost and not nu,nu=nu,own=own,vt=V==V0,cur=cur,bad=bad,worse=worse,better=better,lost=lost,nohome=nohome,same=len(R)-len(worse)-len(better),F=F)
    best=None; cur=s; use=[]; no=[]; by={}; skip=[]
    def note(r,w):      # which means cured which pair; 'gone': the copy is no longer in the object
        for x in r['cur']: by.setdefault(x[:2],w+('' if x[1] in r['F'] else ' (gone)'))
        for x in r['bad']: by.pop(x[:2],None)
    for h in dict.fromkeys(x[0] for x in todo):      # 1. the home's text
        for n,b in enumerate(TEXT.get(h,('',[]))[1]):
            t=re.sub(TEXT[h][0],lambda m:m[1]+b,cur)
            if t==cur: break
            r=ev(t)
            if r and r['ok'] and len(r['cur'])>(len(best['cur']) if best else 0): best=r; cur=t; use.append('text:%s'%h); note(r,use[-1]); break
    opn=lambda:best['bad'] if best else todo
    def sec2():      # 2. a declaration of the one template instance
        nonlocal best,cur
        X=[(x[0],x[1],TD.decl(x[1])) for x in opn()]; X=[x for x in X if x[2]]      # 2. a declaration of the one template instance
        def dl(L):
            for how in('inc','own'):
                t=TD.place(cur,[x[2]+'   // 0x'+x[0].upper() for x in L],how,f); r=ev(t)
                if r and r['ok'] and len(r['cur'])>(len(best['cur']) if best else 0): return r,t,how
            if r: no.append('decl %s own %s, tables %s, worse %d, undefined %d'%(L[0][0],'same' if r['own'] else 'CHANGED','same' if r['vt'] else 'CHANGED',len(r['worse']),len(r['nu'])))
        if X:
            q=dl(X)
            if q: best,cur=q[0],q[1]; use.append('decl:'+q[2]); note(best,'decl')
            elif len(X)>1:
                for x in X[:10]:
                    q=dl([x])
                    if q: best,cur=q[0],q[1]; use.append('decl:%s:%s'%(q[2],x[0])); note(best,'decl')
    if not OPTFIRST: sec2()
    for h in dict.fromkeys(x[0] for x in todo):
        if best and h not in {x[0] for x in best['bad']}: continue
        ps=[x for x in todo if x[0]==h]
        for m,hd in sorted(OP[h],key=lambda x:-HIT[h,x[0]]):
            if FAST and not HIT[h,m]: skip.append(m); continue      # first pass: only opt-ins that were right for this home in another row
            if MISS[h,m]>=(6 if hd else 4) and not HIT[h,m]: continue      # tried in 6 rows, never right: left out from here on (stated in the table's header text)
            hit=False; seen=False
            for how in 'abc' if hd else 'a':
                t=place(cur,m,hd,how); z=time.time(); r=ev(t)
                if not r and time.time()-z>int(lim)-1: no.append('%s:%s compiler stopped after %s s'%(how,m,lim)); break
                if not r: continue
                if r['ok'] and len(r['cur'])>(len(best['cur']) if best else 0): best=r; cur=t; use.append('%s:%s'%(how,m)); note(r,use[-1]); hit=True; break
                if any(x in r['cur'] for x in ps): seen=True; no.append('%s:%s own %s, tables %s, worse %d'%(how,m,'same' if r['own'] else 'CHANGED','same' if r['vt'] else 'CHANGED',len(r['worse'])))
            if hit or seen: HIT[h,m]+=1
            elif not cut: MISS[h,m]+=1
            if hit: break
    if OPTFIRST: sec2()
    left=[x for x in (best['bad'] if best else todo)]; cold=all(MISS[x[0],'pragma']>=8 and not HIT[x[0],'pragma'] for x in left)      # every open home had 8 rows without one right copy under any setting: not tried again
    if FAST and left and not any(HIT[x[0],'pragma'] for x in left): skip.append('pragma')
    elif cold and left: no.append('pragma settings not tried: 8 rows with these homes gave none')
    elif not (best and not best['bad']) and not OLD.get(a,'').startswith('none') or use and best['bad']:
        got=set()
        size='"s"' in ''.join(re.findall(r'^#pragma optimize.*',s,re.M)) or re.search(r'/O[1s]',kv.get('CompilerFlags','')); one='dtsf' if size else 'sftd'; b=cur; v0='k'; done=set()
        for v in [h+'k' for h in one]+['?'+e for e in one]:
            v=v.replace('?',v0)
            if v in done or best and not best['bad']: continue
            done.add(v); t=C.change(b,v); r=ev(t)
            if r: got|={x[0] for x in r['cur']}
            if r and r['ok'] and len(r['cur'])>(len(best['cur']) if best else 0): best=r; cur=t; v0=v[0]; use=[u for u in use if not u.startswith('pragma:')]+['pragma:'+v]; note(r,'pragma:'+v)
        for h in {x[0] for x in left} if not cut else(): (HIT if h in got else MISS)[h,'pragma']+=1
    if skip: no.append('first pass: %d means not tried'%len(skip))
    if not best: return [a,'','none'+(': '+'; '.join(no[-3:]) if no else ''),'0',str(len(todo)),'','','','',' '.join(x[0]+('*' if F0[x[1]][0]==C.home(x[0]).get(x[1],(0,))[0] else '') for x in todo)]
    open(TX+'/%s.cpp'%a,'w',errors='surrogateescape').write(cur); r=best; F=r['F']
    return [a,' '.join(use),('cure' if not r['bad'] else 'cure in part')+(' (stopped after 200 s)' if cut else '')+(' (first pass: %d means not tried)'%len(skip) if skip and r['bad'] else ''),str(len(r['cur'])),str(len(r['bad'])),str(len(r['better'])),str(r['same']),'0',str(len(r['nohome'])),' '.join(x[0]+('*' if x[1] in F and F[x[1]][0]==C.home(x[0]).get(x[1],(0,))[0] else '') for x in r['bad']),'; '.join('%s by %s'%(x[0],by.get(x[:2],'?')) for x in r['cur']),' '.join(r['nohome'])[:1500]]
if __name__=='__main__':
    out=D+'/'+os.environ.get('OUT','CURE2.tsv'); H='row\tsetting\tresult\tpairs_cured\tpairs_not_cured\tother_landed_better\tother_landed_equal\tother_landed_worse\tunlanded_copies_changed\thomes_not_cured\tpairs_cured_by\tunlanded_names'
    if A_:
        for a in A_: print('\t'.join(row(a))[:700])
        sys.exit()
    ONLY=set(open(os.environ['ONLY']).read().split()) if os.environ.get('ONLY') else set()      # OUT=file ONLY=file: a pass over the listed rows
    if not os.path.exists(out): open(out,'w').write(H+'\n')
    have={l.split('\t')[0] for l in open(out)}; FREE={q.split()[0] for q in open(D+'/holder.txt') if q.split()[1:2]==['free']}; al=sorted(C.P,key=lambda a:(a not in FREE,min(C.O_.index(x[2]) for x in C.P[a]),a)); t0=time.time(); n=0
    for a in al:
        if a in have or ONLY and a not in ONLY: continue
        try: r=row(a)
        except Exception as e: r=[a,'','ERROR '+repr(e)[:150]]
        open(out,'a').write('\t'.join(r)+'\n'); n+=1; json.dump([{'|'.join(k):v for k,v in HIT.items()},{'|'.join(k):v for k,v in MISS.items()}],open(SF,'w'))
        if n%100==0:
            Q=[l.split('\t') for l in open(out)][1:]; open(D+'/progress2.txt','a').write('%s %d of %d rows, %d with a cure, %d pairs cured, %.0f s\n'%(time.strftime('%H:%M'),len(Q),len(al),sum(q[2].startswith('cure') for q in Q),sum(int(q[3]) for q in Q if q[2].startswith('cure')),time.time()-t0))
    open(D+'/progress2.txt','a').write('END %s\n'%time.strftime('%H:%M'))
