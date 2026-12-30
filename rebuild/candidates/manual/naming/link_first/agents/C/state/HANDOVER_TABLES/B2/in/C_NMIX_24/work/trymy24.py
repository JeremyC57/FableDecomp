"""trycheck.py KIT [--ready] [--thin] [--rows a,b,..] [--keep]: compiles the row sources of a kit from ready/ with the headers it will find (hdr/, its own, those of the kits before it) and says per row:
own bytes equal; wrong used copies left (today's number behind it); names that do not fit the address the retail code uses there. All names decided by N are in the name table; the row's own name comes from
its new "// Leaf:" line. --ready: only rows with nothing left for a hand. --thin: also the unedited thin rows that join. One cl at a time, 24 files a run. Result: tc/KIT.tsv"""
import os,sys
S='SCRATCH/cr'
if not os.environ.get('CP_ENV'):os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export CP_ENV=1; exec nice -n 15 python3 "$@"'%S,'x','SCRATCH/lanes/CD2/x24/trymy24.py']+sys.argv[1:])
AR=sys.argv[1:];KIT=AR[0];sys.path.insert(0,S+'/tmp1/ord')
import conf as Q,stage,shutil,pickle,time
MY=AR.pop(1);_src=stage.source      # own copy (builder D4): the kit's files come from the lane folder MY with the hand work in it
MINE={'C_NSOUND_1':'n1','C_NSOUND_2':'n2'}   # the kits before it as this lane built them
def _my(k,f):
    d=MY if k==KIT else S+'../lanes/CD2/'+MINE[k]+'/st' if k in MINE else None
    return d+'/'+f if d and os.path.exists(d+'/'+f) else _src(k,f)
stage.source=_my
Q.notrunning();ORD=Q.ORD;TC='SCRATCH/lanes/CD2/d4/tc/';BD=TC+KIT+'/';shutil.rmtree(BD,ignore_errors=True);os.makedirs(BD+'o');os.system('cp -rs %srebuild/include %sinclude'%(Q.W,BD))          # a whole include tree (links): headers include their neighbours by relative path
# --- batch compile and evaluation of mech.py (its text up to the header switches, and the compile part)
mt=open(Q.CP+'mech.py').read();sys.argv=['x','-',BD+'o','1'];exec(mt[mt.index('import sys,os'):mt.index('# --- header switches that name')],globals())
F=stage.kitfiles();F[KIT]=list(F[KIT])+[(os.path.relpath(p,MY),'own header') for p in __import__('glob').glob(MY+'/rebuild/include/**/*.h',recursive=True)];O={l.split('\t')[2]:l.split('\t') for l in open(ORD+'ORDER.tsv').read().split('\n')[1:] if l}
def anc(k,s=None):
    s=set() if s is None else s
    for n in O[k][13].split(', '):
        if n!='-' and n not in s:s.add(n);anc(n,s)
    return s
A=sorted(anc(KIT),key=lambda k:int(O[k][0]))
for k in A+[KIT]:                                                               # headers and sources as the kit will find them
    for f,h in F[k]:
        if h.startswith('joins') or '/tests/' in f:continue
        p=stage.source(k,f) if O[k][3]!='open kit' or os.path.isdir(ORD+'ready_fixed/'+k) or k==KIT else None
        if p:
            z=BD+f[len('rebuild/'):]
            if os.path.lexists(z):os.remove(z)                                # never write through a link into the tree
            Q.wr(z,Q.rd(p))
for d_,_,fs_ in os.walk(MY+'/rebuild/include'):      # headers of the lane that the prepared file list does not know
    for f_ in fs_:
        p_=d_+'/'+f_;z=BD+os.path.relpath(p_,MY+'/rebuild')
        if os.path.lexists(z):os.remove(z)
        os.makedirs(os.path.dirname(z),exist_ok=True);shutil.copy(p_,z)
os.environ['FABLE_HDR_OVERLAY']=BD+'include'
exec(mt[mt.index("V.use_toolset('')"):mt.index("if __name__=='__main__':")].replace("if y[2]>0 and y[3]==2 and s[y[2]][0]","if y[2]>0 and (y[3]==2 or y[0][:3]=='_$E') and s[y[2]][0]"),globals());TD=BD+'o'
# --- names: the decided ones in, the old ones out
D=Q.naming();LT={l.split('\t')[1] for l in open(ORD+'LATER.tsv').read().split('\n')[1:] if l[:1]=='N'};u=bind()[1];KOF={}
for l in open(ORD+'KIT_ITEMS.tsv').read().split('\n')[1:]:
    if l:
        k,ty,a=l.split('\t')
        if ty=='N':KOF[a]=k
OLD={};SXF=Q.index()[0]
for a,d in D.items():
    if a in LT:continue
    r=d['right']
    for n in set(u.get(a,()))|{own.get(a),LH.get(a)}:
        if n and n!=r:OLD.setdefault(n,set()).add(a);t.get(n,set()).discard(a)
    t[r].add(a)
    if a in own:own[a]=r
M.clear()
for n,X in t.items():
    if '?A0x' in n:M.setdefault(mk(n),set()).update(X)
ge=lambda n:n.replace('??_E','??_G',1)
def names(a,o,leaf):
    """relocations of the row's own function: names that do not fit the address in Fable.exe"""
    s,Y=read(o);N=[x for x in(leaf,own.get(a),LH.get(a)) if x];out=[];un=0
    for y in Y:
        if y[2]>0 and y[3]==2 and s[y[2]][0].startswith('.text') and any(mk(y[0])==mk(k) or y[0]=='_'+k for k in N):
            b=s[y[2]][1];z=y[1]
            for k,sn,ty in s[y[2]][2]:
                if k<z or sn[:1] in'$.' or sn[:4] in('__re','__im','??_C'):continue
                ad=struct.unpack_from('<i',b,k)[0];x=dw(int(a,16)+k-z)
                if x is None:continue
                x=(x-ad)&0xffffffff if ty!=20 else (x+int(a,16)+k-z+4-ad)&0xffffffff
                x='%08x'%x
                if x in D and x not in LT:
                    k2=KOF.get(x)
                    if k2 and k2!=KIT and k2 not in A and any(f==SXF.get(a) for f,_ in F.get(k2,())):continue      # a later kit edits this row too
                    if ge(sn)!=ge(D[x]['right']) and mk(sn)!=mk(D[x]['right']):out.append('%s is %s, not %s [%s]'%(x,D[x]['right'],sn,KOF.get(x,'-')))
                elif t.get(sn) and x not in t[sn] and x not in t.get(ge(sn),()):out.append('%s called %s, a name of %s'%(x,sn,','.join(sorted(t[sn])[:2])))
                elif not t.get(sn) and sn in OLD:out.append('%s called %s, the old name of %s'%(x,sn,','.join(sorted(OLD[sn]))))
                elif not t.get(sn):un+=1
            break
    return list(dict.fromkeys(out)),un
if __name__=='__main__':
    T0=time.time();cat={l.split('\t')[0]:l.split('\t')[3] for l in stage.catalog(KIT)};n0=collections.Counter(l.split('\t')[0] for l in open(Q.W_ALL));wr_={l.split('\t')[2] for l in open(ORD+'KIT_ITEMS.tsv') if l.startswith(KIT+'\tW\t')};wr_={x.strip() for x in wr_}
    R=[(Q.fa(f),f,h) for f,h in F[KIT] if Q.row(f)];SX=Q.index()[0]
    ro=set(AR[AR.index('--rows')+1].split(',')) if '--rows' in AR else None
    for k_ in A:                                                                 # flags changed by earlier kits
        for l in stage.catalog(k_):cat.setdefault(l.split('\t')[0],l.split('\t')[3])
    KA=set(A)|{KIT}
    HW=collections.Counter(l.split('\t')[1] for l in open(ORD+'HOW_KIT.tsv') if l.split('\t')[0] in KA and l.split('\t')[3] in('how','check','not applicable'))      # also the hand work of the kits before it in the same file
    J=[];leaf={};skip=[]
    for a,f,h in R:
        if '--ready' in AR and HW[SX[a]]:continue
        if ro is not None and a not in ro or ro is None and h.startswith('joins') and '--thin' not in AR and a not in wr_:continue
        p=BD+f[len('rebuild/'):];x=Q.rd(p) if os.path.exists(p) else Q.wt(f)
        m=re.search(r'^// Leaf:\s*(\S+)',x,re.M);leaf[a]=m and m[1]
        if a not in c or c[a].get('Compiler'):skip.append(a);continue
        fl=tuple(q for q in cat[a].split() if q not in DROP|{'-'}) if a in cat else flg(a);J.append((a,x,fl))
    MSG={}
    def one(a,x,fl):
        """alone: the message, or None when there is an object now"""
        open(TD+'/%s.cpp'%a,'w',errors='surrogateescape',newline='').write(x);g=V.BASE_FLAGS+list(fl);z=V.cl(['/nologo','/c']+g+V.row_defines(g)+['/Fo'+TD+'/',TD+'/%s.cpp'%a],dict(E,MECH_LIMIT='60'))
        if os.path.exists(TD+'/%s.obj'%a):return None
        t_=(getattr(z,'stdout','') or '')+(getattr(z,'stderr','') or '');l=[q.strip() for q in t_.split('\n') if 'error' in q][:2];return ' // '.join(re.sub(r'^.*[\\/]','',q)[:220] for q in l) or t_[-200:]
    miss={}
    def lack(x):
        """headers that a source includes and that are nowhere (cl hangs on them); one level deep"""
        return [h for h in re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"',x,re.M) if '/' in h and '..' not in h and h not in miss.setdefault('ok',set()) and not (os.path.exists(BD+'include/'+h) and not miss['ok'].add(h))]
    for a,x,fl in J:
        q=lack(x)
        if q:MSG[a]='missing header '+', '.join(q)
    ALL=J;J=[z for z in J if z[0] not in MSG]
    comp(J)
    for a,x,fl in J:                                                             # one bad source takes others of its batch along
        if not os.path.exists(TD+'/%s.obj'%a):MSG[a]=one(a,x,fl)
    res=[];J=ALL
    for a,x,fl in J:
        o=TD+'/%s.obj'%a
        if not os.path.exists(o):res.append((a,'NO OBJECT','','',MSG.get(a) or 'no message'));continue
        if leaf[a] and leaf[a][0] not in'?_@':                                   # an undecorated Leaf name: the one function of that name in the object
            q={y[0] for y in read(o)[1] if y[2]>0 and y[3]==2 and re.match(r'\?(\?\$)?%s@'%re.escape(leaf[a]),y[0])}
            q2=[y for y in q if y.startswith('?'+leaf[a]+'@')];q=set(q2) if len(q2)==1 else q
            if len(q)==1:leaf[a]=q.pop()
        e=ev((a,o,leaf[a]))
        if e is None:res.append((a,'NO OBJECT','','','the object cannot be read'));continue
        oe,U,X,st=e;nm,un=names(a,o,leaf[a]) if oe and oe[0] else ([],0);own_='equal' if oe and oe[0] else 'DIFFERENT (%d bytes)'%oe[1] if oe else 'OWN NAME NOT FOUND (Leaf %s)'%str(leaf[a])[:90]
        if not oe:                                                               # is the function there under another name?
            for y in read(o)[1]:
                if y[2]>0 and y[3]==2 and y[0][:1] in'?_@':
                    e2=ev((a,o,y[0]))
                    if e2 and e2[0] and e2[0][0] and e2[0][1]>12:own_+='; equal bytes under the name '+y[0];break
        res.append((a,own_,'%d (today %d)'%(len(U),n0.get(a,0)),len(X),'; '.join(nm)+(' | wrong copies: '+', '.join('%s %s'%q for q in sorted(U)[:5]) if U else '')))
    bad=[r[0] for r in res if r[1][:3]in('DIF','OWN')]                            # not equal: is it so today? (unwind and initializer rows cannot be judged by their own name)
    if bad:
        now={a:Q.wt(SX[a]) for a in bad if Q.wt(SX[a])};os.environ['FABLE_HDR_OVERLAY']=W+'/rebuild/include';E2=dict(E);E.update(V.env())
        for a in now:os.remove(TD+'/%s.obj'%a)
        comp([(a,x,flg(a)) for a,x in now.items()])
        for i,r in enumerate(res):
            if r[0] in now:
                l=re.search(r'^// Leaf:\s*(\S+)',now[r[0]],re.M);e=ev((r[0],TD+'/%s.obj'%r[0],l and l[1]));oe=e and e[0]
                if not(oe and oe[0]):res[i]=(r[0],'not judged (today the same: '+r[1].split(' (')[0]+')')+r[2:]
        os.environ['FABLE_HDR_OVERLAY']=BD+'include';E.update(E2)
    Q.tsv(TC+KIT+'.tsv',[('row','own bytes','wrong used copies','wrong unused','names that do not fit / wrong copies / error')]+res)
    later={f:k for k in O if int(O[k][0])>int(O[KIT][0]) for f,h in F[k] if not h.startswith('joins')}
    for r in res:
        if r[1]!='equal' or r[4]:print(*(['(%s edits this file too)'%later[SX[r[0]]]] if SX[r[0]] in later else []),*r[:2],'wrong used',r[2],'unused',r[3],'(edits left: %d)'%HW[SX[r[0]]] if HW[SX[r[0]]] else '',str(r[4])[:420])
    fit=lambda r:' is ?' in r[4] or ' is _' in r[4] or ' called ' in r[4];lf=lambda r:HW[SX[r[0]]];W_=lambda r:[int(q) for q in re.findall(r'\d+',str(r[2]))] or [0,0];cnt=lambda g:sum(1 for r in res if g(r))
    print('%s: %d rows compiled in %.0f s'%(KIT,len(res),time.time()-T0))
    print('  own bytes equal %d; not judged (as today) %d; DIFFERENT or own name gone %d (with nothing left to do: %d); no object %d (with nothing left to do: %d)'%(cnt(lambda r:r[1]=='equal'),cnt(lambda r:r[1][:3]=='not'),cnt(lambda r:r[1][:3] in('DIF','OWN')),cnt(lambda r:r[1][:3] in('DIF','OWN') and not lf(r)),cnt(lambda r:r[1]=='NO OBJECT'),cnt(lambda r:r[1]=='NO OBJECT' and not lf(r))))
    print('  rows with wrong used copies %d, more than today: %s'%(cnt(lambda r:W_(r)[0]>0),' '.join(r[0] for r in res if W_(r)[0]>W_(r)[1]) or '-'))
    print('  rows with names that do not fit %d; of them with nothing left to do (an edit is missing): %s'%(cnt(fit),' '.join(r[0] for r in res if fit(r) and not lf(r)) or '-'))
    if skip:print('  not tried (other toolset):',' '.join(skip))
    if '--keep' not in AR:shutil.rmtree(BD,ignore_errors=True)
