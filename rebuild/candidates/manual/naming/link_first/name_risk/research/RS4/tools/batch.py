"""batch.py <list.tsv> <PROVEN.tsv>: applies and PROVES the edits of a list, for any rows. list: method, row, function (mangled), tab separated. One cl run at a time, up to 40 rows.
Methods
  auto_home     the row's own strong definition becomes `inline`, with a helper in an unnamed namespace that makes the object emit it (homeinline.py)
  auto_home2    the same with another helper (a class that cannot be made, a member that is not public); tried when auto_home fails
  auto_declare  the row's .cpp stops defining another row's function: the body goes, a declaration stays (declare.py)
  auto_body     the row's own text of another row's function gets the landed row's text (parameters, member list, body)
  auto_nodtor   the destructor that the row's class declares and the landed row's class does not have goes out, so the compiler makes the landed ??_G
  define:<M>    the row defines a shared header's opt-in <M> before its first include, so that the header only declares the function
PASS means: compiled; the row's own function(s) equal retail (Fable.exe, address fields masked) and name the same callees as before; auto_home: the function is
pick-any with the same code; auto_declare / define: the copy is gone; auto_body / auto_nodtor: the copy equals the landed row, names included; no name is open
that has no landed row; no other function of the object changed. A row with several edits: first all together, then one by one, then those that passed together.
An auto_declare that fails is tried as auto_body. Nothing is written outside this folder. Finished sources: proven/<row>.cpp
Environment: S; SRCROOT = tree to read (default the snapshot in work/snap, the state of the objects in lanes/LK2/lp4/obj)."""
import os,sys,re,subprocess,pickle,struct,collections as C
S=os.environ['S'];H=S+'/research/RS4/'; sys.path.insert(0,H+'tools'); import pp,tc,declare,homeinline,srcdef as SDm, copies2 as K
SD,U=pickle.load(open(H+'work/srcdef.pkl','rb')); D,HOME,_,_=pickle.load(open(H+'work/all.pkl','rb'))
N=lambda n: K.norm(n.encode('latin1')).decode('latin1')
OWN=C.defaultdict(list); ADDR={}
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    a,n=l.rstrip('\n').split('\t')[:2]; OWN[a].append(N(n)); ADDR[(a,N(n))]=a
LANDED={n for v in OWN.values() for n in v}
PAR={}
for l in open(S+'/lanes/LK2/lp4/rows.tsv'):
    w=l.rstrip('\n').split('\t')
    if w[1]=='thin' and w[4]: PAR.setdefault(w[4].split(',')[0],[]).append(w[0])
EXE=S+'/dl/game/Fable The Lost Chapters/Fable.exe'; _e=open(EXE,'rb').read()
_pe=struct.unpack_from('<I',_e,60)[0]; _so=_pe+24+struct.unpack_from('<H',_e,_pe+20)[0]
_s=[struct.unpack_from('<IIII',_e,_so+40*i+8) for i in range(struct.unpack_from('<H',_e,_pe+6)[0])]
def retail(a,n):
    r=a-0x400000
    for vs,va,rs,rp in _s:
        if va<=r<va+max(vs,rs): return _e[rp+r-va:rp+r-va+n]
    return b''
def info(n,a):
    """where the row defines the function (srcdef.py), worked out now for a pair that srcdef.pkl does not hold"""
    if n not in U: U.update(SDm.undname([n]))
    if (n,a) not in SD: pp.one(a,tc.src[a]); SD[(n,a)]=SDm.info(SDm.Src(a),SDm.split(U.get(n,n)))
    return SD[(n,a)]
def srcclass(n): return SDm.split(U.get(n,n))[-2][0]
def hometext(n):
    """'(parameters) [: members] { ... }' of the landed row's definition, from its preprocessed source"""
    h=HOME.get(n)
    if not h: return None
    pp.one(h,tc.src[h]); s=SDm.Src(h); F=s.func(SDm.split(U.get(n,n)))
    if len(F)!=1 and len([f for f in F if f[2]=='out'])==1: F=[f for f in F if f[2]=='out']
    if len(F)!=1: return None
    x=SDm.LINEM.sub('',s.t[F[0][0]:F[0][1]]); x=re.sub(r'\n\s*\n+','\n',x); k=x.index('(',x.index('operator()')+10) if 'operator()' in x.split('{')[0] else x.index('(')
    return x[k:]
def apply(a,E):
    """new text of row a after the edits E, or (None, reason)"""
    t=tc.text(a); drop=any(m=='auto_drop' for m,_ in E); defs=[]; body={}; mac=[]
    for m,n in E:
        f=[x for x in info(n,a).get('func',()) if x[0].startswith('src/')]; parts=SDm.split(U.get(n,n))
        if m=='auto_nodtor':
            x=srcclass(n); y=list(re.finditer(r'^[ \t]*(?:virtual[ \t]+)?~[ \t]*'+re.escape(x)+r'[ \t]*\([ \t]*(?:void)?[ \t]*\)[ \t]*;[ \t]*(?://[^\n]*)?\n',t,re.M))
            if len(y)!=1: return None,'%d destructor declarations of %s in the row'%(len(y),x)
            t=t[:y[0].start()]+'\n'+t[y[0].end():]; continue          # the line stays, so the line numbers of the other edits hold
        if m.startswith('define:'):
            if m[7:] not in mac and not re.search(r'#[ \t]*define[ \t]+'+m[7:]+r'\b',t): mac.append(m[7:])
            continue
        if not f: return None,'the row itself does not define it (made by the compiler, or from a header)'
        if m in('auto_home','auto_home2'):
            t,r=homeinline.edit(t,f[0][1],parts,U[n],m=='auto_home2')
            if not t: return None,r
            continue
        if len(f)>1 and any(x[2]=='out' for x in f): f=[x for x in f if x[2]=='out']
        if len(f)>1:                                                           # specializations: the one that names the same types
            ids=set(re.findall(r'[A-Za-z_]\w*',re.sub(r'\b(class|struct|enum|const|__\w+|unsigned|void|std)\b',' ',parts[-1][1][len(parts[-1][0]):]+' '+U.get(n,n).split('(',1)[-1]))); T=t.split('\n')
            g=[x for x in f if ids and all(re.search(r'\b'+q+r'\b',' '.join(T[max(0,x[1]-2):x[1]+2]).split('{')[0]) for q in ids)]; f=g if len(g)==1 else f
        if len(f)>1: return None,'several definitions of that name in the row'
        if m=='auto_body':
            x=hometext(n)
            if not x: return None,'no single text of the landed row to copy'
            body[len(defs)]=x
        defs.append((f[0][1],f[0][2],parts))
    if defs:
        t,r=declare.edit(t,defs,body,drop)
        if not t: return None,r
    if mac:
        i=re.search(r'^[ \t]*#[ \t]*(define|include|pragma)',t,re.M); t=t[:i.start()]+''.join('#define %s   // only the declaration: the landed row has the body\n'%x for x in mac)+t[i.start():]
    return t,''
def compile_all(V,log=lambda s:None):
    """{key: (row, text)} -> {key: object path or reason}; one cl run per flag group and 40 sources"""
    G=C.defaultdict(list); out={}
    for k,(a,t) in V.items(): G[(tc.fl[a][3],tc.fl[a][2])].append(k)
    for (f,ts),L in sorted(G.items()):
        if ts: out.update({k:'other toolset ('+ts+'): not tried' for k in L}); continue
        Q=[L[i:i+40] for i in range(0,len(L),40)]
        while Q:                                                      # an internal compiler error ends the whole cl run: the files behind it go in again
            d=H+'work/tc/run%d'%os.getpid(); subprocess.run(['rm','-rf',d]); os.makedirs(d); B=Q.pop(0); nm={}
            for j,k in enumerate(B): nm[k]='%s_%d'%(V[k][0],j); open(d+'/%s.cpp'%nm[k],'w',encoding='utf-8').write(tc.vc71(V[k][1]))
            open(d+'/cl.rsp','w').write('\n'.join(['/nologo','/c']+f.split()+['/Fo'+tc.w(d)+'\\']+['"%s"'%tc.w(d+'/%s.cpp'%nm[k]) for k in B])+'\n')
            e=dict(os.environ,INCLUDE=';'.join(tc.w(x) for x in[S+'/wine/vc71rtm/include']+OVERLAY+[tc.SN+'/rebuild/include']))
            r=subprocess.run(['nice','-n','10','wine',tc.CL,'@'+tc.w(d+'/cl.rsp')],capture_output=True,text=True,errors='replace',env=e,cwd=d,timeout=1700); lg=(r.stdout+r.stderr).splitlines()
            od=H+'work/tc/obj%d'%os.getpid(); os.makedirs(od,exist_ok=True)
            again=[]
            for k in B:
                o=d+'/%s.obj'%nm[k]; er=[l for l in lg if ' error ' in l and nm[k]+'.cpp' in l]
                if os.path.exists(o): q=od+'/%s.obj'%nm[k]+'.%d'%len(os.listdir(od)); os.replace(o,q); out[k]=q
                elif er or len(B)==1: out[k]='does not compile: '+(er[0].split(nm[k]+'.cpp')[-1][:170] if er else 'no message')
                else: again.append(k)
            if again: Q[:0]=[again] if len(again)<len(B) else [again[:1],again[1:]]
            log('%d compiled'%len(B))
    return out
def same_home(n,F):
    if n not in HOME or HOME[n] not in D[n]: return False
    h=D[n][HOME[n]]; x=F.get(N(n)); return bool(x) and x[0].rstrip(b'\x90\xcc')==h[0].rstrip(b'\x90\xcc') and tuple(x[1])==tuple(h[1])
def judge(a,E,o):
    """(PASS|CHECK|FAIL, compiled, own function, copy, remark)"""
    if not re.search(r'\.obj(\.\d+)?$',o): return 'FAIL','no','','',o
    r=tc.cmpobj(K.D+a+'.obj',o); F=tc.funcs(o); own=OWN[a]+[n for q in PAR.get(a,()) for n in OWN[q]]
    bad=[x for x in own if x in r and r[x]!='equal']+[x for x in OWN[a] if x not in r]
    if bad: return 'FAIL','yes','changed (%s)'%r.get(bad[0],'missing'),'',''
    for x in OWN[a]:
        b,T=F[x]; m=bytearray(retail(int(a,16),len(b)))
        for ad,ty,_ in T: m[ad:ad+4]=b'\0'*len(m[ad:ad+4])
        if bytes(m)!=b: return 'FAIL','yes','not retail (nor was it before: compare with fable.exe fails)' if r[x]=='equal' else 'not retail','',''
    ob=K.Ob(o); names={N(n) for _,n in E}; und={q[0].decode('latin1') for q in ob.N.values() if q[1]==0 and q[3]==2}; cp=set()
    for m,n in E:
        if m in('auto_home','auto_home2'):
            sel=ob.sel.get(ob.ext[n.encode('latin1')][0],0) if n.encode('latin1') in ob.ext else None
            if sel!=2: return 'FAIL','yes','equal','','the function is not pick-any (selection %s)'%sel
            cp.add('pick-any now')
        elif m in('auto_body','auto_nodtor'):
            if r.get(N(n)) in('gone',None): cp.add('gone')
            elif same_home(n,F): cp.add('equal')
            else: return 'FAIL','yes','equal','still differs',n[:80]
        elif r.get(N(n)) in('gone',None): cp.add('gone')
        elif same_home(n,F): cp.add('equal')
        else: return 'FAIL','yes','equal','still there',n[:80]
    lost=[k for k in und if k not in LANDED and (r.get(k)=='gone' or k in names)]
    if lost: return 'FAIL','yes','equal','/'.join(sorted(cp)),'now an open name without a landed row: '+lost[0][:80]
    rest=[(k,v) for k,v in r.items() if k not in names and v!='equal']; pick=lambda v:[k for k,w in rest if w==v]
    ch=[k for k in pick('other bytes')+pick('other names') if not(k in HOME and same_home(k,F))]; good=[k for k in pick('other bytes')+pick('other names') if k not in ch]
    new=[k for k in pick('new') if 'Reference' not in k and '?A0x' not in k and 'AddressOfFunction' not in k and not same_home(k,F)]
    return ('CHECK' if ch or new else 'PASS'),'yes','equal','/'.join(sorted(cp)),'; '.join(x for x in('changed: '+' '.join(k[:60] for k in ch[:3]) if ch else '','new: '+' '.join(k[:60] for k in new[:3]) if new else '','other copies that equal their row now: %d'%len(good) if good else '') if x)
OVERLAY=[]                                                                # folders searched before rebuild/include (prove_header.py)
ALT=('auto_drop','auto_body','auto_home2')
def run(rows,out,chunk=400):
    """rows {row: [(method, function)]}; appends to out: row, method, function, verdict, compiled, own function, copy, remark"""
    os.makedirs(H+'proven',exist_ok=True); order=sorted(rows)
    for i in range(0,len(order),chunk):
        res={}; V={}; txt={}; back={}
        def go(todo):                                                      # {key: (row, edits)} -> {key: verdict}
            v={}; R={}
            for k,(a,E) in todo.items():
                try: t,why=apply(a,E)
                except Exception as x: t,why=None,'edit: %r'%x
                if t is None: R[k]=('FAIL','no','','','edit: '+why)
                else: v[k]=(a,t); txt[k]=t
            O=compile_all(v,lambda s: print(s,flush=True))
            for k in v:
                try: R[k]=judge(v[k][0],todo[k][1],O[k])
                except Exception as x: R[k]=('FAIL','yes','','','check: %r'%x)
            return R
        part=order[i:i+chunk]; R1=go({(a,'all'):(a,rows[a]) for a in part}); two={}
        for a in part:
            if R1[(a,'all')][0]=='PASS': res[a]=[(m,n)+R1[(a,'all')] for m,n in rows[a]]; open(H+'proven/%s.cpp'%a,'w',encoding='utf-8').write(txt[(a,'all')]); continue
            for j,(m,n) in enumerate(rows[a]):
                if len(rows[a])>1: two[(a,j,m)]=(a,[(m,n)])
                if m=='auto_home': two[(a,j,'auto_home2')]=(a,[('auto_home2',n)])
                if m=='auto_declare':
                    for q in ALT[:2]: two[(a,j,q)]=(a,[(q,n)])
        R2=go(two) if two else {}; three={}
        for a in part:
            if a in res: continue
            res[a]=[]; ok=[]
            for j,(m,n) in enumerate(rows[a]):
                c=[(m,R1[(a,'all')])] if len(rows[a])==1 else [(m,R2[(a,j,m)])]
                c+=[(q,R2[(a,j,q)]) for q in ALT if (a,j,q) in R2]
                b=next((x for x in c if x[1][0]=='PASS'),None) or next((x for x in c if x[1][0]=='CHECK'),None) or c[0]
                b=(b[0],b[1] if b[1][0]!='FAIL' or len(c)==1 else b[1][:4]+(' | '.join('%s: %s'%(q[5:],(x[4] or 'own function '+x[2])[:110]) for q,x in c),))
                res[a].append((b[0],n)+b[1]); 
                if b[1][0]=='PASS': ok.append((b[0],n))
            if len(ok)==1: open(H+'proven/%s.cpp'%a,'w',encoding='utf-8').write(txt[next(k for k in ((a,j,ok[0][0]) for j,x in enumerate(rows[a]) if x[1]==ok[0][1]) if k in txt)] if len(rows[a])>1 or ok[0][0] in ALT else txt[(a,'all')])
            elif ok: three[(a,'ok')]=(a,ok)
        R3=go(three) if three else {}
        for k,(a,ok) in three.items():
            if R3[k][0]=='PASS': open(H+'proven/%s.cpp'%a,'w',encoding='utf-8').write(txt[k])
            else: res[a]=[x if x[2]!='PASS' else x[:2]+('CHECK',)+x[3:6]+('passes alone, not together with the others of this row: '+R3[k][4],) for x in res[a]]
        with open(out,'a') as f:
            for a in part: f.writelines('\t'.join((a,)+x)+'\n' for x in res[a])
        print(i+len(part),'rows done',flush=True)
if __name__=='__main__':
    rows=C.defaultdict(list)
    for l in open(sys.argv[1]):
        w=l.rstrip('\n').split('\t')
        if len(w)>2 and (w[0] in('auto_declare','auto_home','auto_body','auto_nodtor','auto_drop','auto_home2') or w[0].startswith('define:')) and (w[0],w[2]) not in rows[w[1]]: rows[w[1]].append((w[0],w[2]))
    done=set()
    if os.path.exists(sys.argv[2]): done={l.split('\t')[0] for l in open(sys.argv[2])}
    else: open(sys.argv[2],'w').write('row\tmethod\tfunction\tverdict\tcompiled\town_function_against_retail\tcopy\tremark\n')
    run({a:E for a,E in rows.items() if a not in done and E},sys.argv[2])
    print(C.Counter((l.split('\t')[1][:20],l.split('\t')[3]) for l in open(sys.argv[2])))
