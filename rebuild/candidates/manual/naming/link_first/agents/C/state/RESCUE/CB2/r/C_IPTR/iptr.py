"""iptr.py ROW.. : rows with a local CBaseIntelligentPointer / a local class derived from it -> the shared engine/CIntelligentPointer.h with the item type that the RTTI of the
row's own table in Fable.exe names; tries the header's copy / assign switches until the own function is byte-equal to HEAD. Writes e/ROW.cpp, report.tsv (row, state, switches, detail)."""
import sys,os,re,struct,subprocess,itertools
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; R=S+'/lanes/CB2/r/C_IPTR'; rows=sys.argv[1:]
os.environ.update(W=G,HT=G,TT='wt_cb2_h'); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
P_,_=C.CP.pairs(G,os.environ['CENSUS_CACHE'],addrs=set(rows),ent=C.ent); lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G)
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n_=struct.unpack_from('<H',x,pe+6)[0]; o_=pe+24+struct.unpack_from('<H',x,pe+20)[0]
sec=[struct.unpack_from('<IIII',x,o_+40*i+8) for i in range(n_)]
def f(a):
    a-=0x400000
    for vs,va,rs,rp in sec:
        if va<=a<va+max(vs,rs): return a-va+rp
u=lambda a:struct.unpack_from('<I',x,f(a))[0]
def rtti(v):
    try: a=u(u(v-4)+12)+8; q=f(a); return x[q:x.index(b'\0',q)].decode('latin1')
    except Exception: return ''
def item(s):
    m=re.match(r'\.\?AV\?\$CIntelligentPointer@(\$\$CB)?[VU](\w+)@@@@$',s); return m and (('const ' if m[1] else '')+m[2])
def objsym(p):
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; st,n=struct.unpack_from('<II',d,8); stb=st+18*n
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0': q=stb+struct.unpack_from('<I',d,o+4)[0]; return d[q:d.index(b'\0',q)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    out=[]; i=0
    while i<n:
        s=nm(st+18*i); v,se,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
        if cl==2 and se>0:
            h=20+40*(se-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]
            out.append((s,d[rp:rp+sz],[(struct.unpack_from('<I',d,rr+10*j)[0],nm(st+18*struct.unpack_from('<I',d,rr+10*j+4)[0]),struct.unpack_from('<H',d,rr+10*j+8)[0]) for j in range(nr)]))
        i+=1+aux
    return out
def span(t,i):
    d=1
    while d: d+={'{':1,'}':-1}.get(t[i],0); i+=1
    m=re.match(r'\s*;[ \t]*(//[^\n]*)?\n?',t[i:]); return i+(m.end() if m else 0)
CL=re.compile(r'(?m)^[ \t]*(template\s*<\s*(?:class|typename)\s+\w+\s*>\s*)?(?:struct|class)\s+(?:__declspec\(\w+\)\s*)?(\w+)\s*(:\s*(?:public\s+)?CBaseIntelligentPointer\s*)?(?://[^\n]*\n\s*)?\{')
def conv(a,t,Tn):
    """text without the local classes; names of derived classes with features"""
    der={}; pos=None
    while 1:
        for m in CL.finditer(t):
            if m[2]=='CBaseIntelligentPointer' or m[3]: break
        else: break
        e=span(t,m.end()); b=t[m.start():e]
        if m[2]!='CBaseIntelligentPointer':
            X=m[2]; der[X]=dict(tpl=bool(m[1]),copy=bool(re.search(r'\b%s(<T>)?\s*\(\s*const\s+%s'%(X,X),b)),asg=bool(re.search(r'operator=',b)),dflt=bool(re.search(r'\b%s\(\s*\)'%X,b)),direct=not re.search(r'\w+\s*\*\s*\w+\s*=\s*',b),body=b)
        s0=m.start(); t=t[:s0]+('@@HDR@@\n' if pos is None else '')+t[e:]; pos=1
    return t,der
HD={'CThing':'','CThingPhysical':'CTHINGPHYSICAL','CThingGameObject':'CTHINGPHYSICAL CTHINGGAMEOBJECT','CThingCreatureBase':'CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CCOUNTEDPOINTER CDEFPOINTER',
'CThingAICreature':'CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CCOUNTEDPOINTER','CThingPlayerCreature':'CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGPLAYERCREATURE CCOUNTEDPOINTER'}
def headers(t):
    """includes that make the item types complete: those the row only declares"""
    ty={c.replace('const ','') for c in re.findall(r'CIntelligentPointer<([\w ]+)>',t)}-{'T'}; z=re.sub(r'//[^\n]*','',t); o=''; w=[]
    for n in sorted(ty):
        if re.search(r'\b(?:class|struct)\s+%s\b[^;{(]*\{'%n,z): return None
        if 'engine/%s.h'%n in t or not os.path.exists(G+'/rebuild/include/engine/%s.h'%n): continue
        w.append(n)
    if not w: return None
    d=['BASE_OBJECT','CTHING','CTCBASE','CTHING_GETTC_EXPANDED']
    for n in w:
        for q in HD.get(n,'CTHINGPHYSICAL CTHINGGAMEOBJECT '+n.upper()).split():
            if q not in d: d.append(q)
    d=[q for q in d if '#define FABLE_RETAIL_%s\n'%q not in t]
    return ''.join('#define FABLE_RETAIL_%s\n'%q for q in d),''.join('#include "engine/%s.h"\n'%n for n in w)
def CC_(e,ob,a):   # a compile over its time is ended with everything it started (own process group)
    p=subprocess.Popen(['python3','-I',C.CC,e,ob]+C.fl(a),stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,cwd=G,env=env,start_new_session=True)
    try: x,y=p.communicate(timeout=40)
    except subprocess.TimeoutExpired: os.killpg(p.pid,9); p.communicate(); raise
    return subprocess.CompletedProcess(p.args,p.returncode,x,y)
rep=open(R+'/report.tsv','a')
for a in rows:
    h=C.cc(a,'head'); old=P_.get(a+'#self'); X_=C.sect(h); own=[v for k,v in X_.items() if k[1].startswith('.text') and lead(k)==C.N(old)][0]; m_=lambda v:(v[0],v[3],[q[0] for q in v[4]])
    A=int(a,16); T={}; bad=[]
    for s,b,rl in objsym(h):
        if C.N(s)!=C.N(old): continue
        for off,y,ty in rl:
            m=re.match(r'\?\?_7(\?\$)?(\w+)@.*6B@$',y)
            if m and ty==6:
                r_=rtti(u(A+off)); 
                if 'IntelligentPointer' in r_: T.setdefault(m[2] if not m[1] else y,set()).add((item(r_) or r_))
    t=open(S+'/lanes/CB2/r/C_IPFAM/head/%s.cpp'%a,errors='replace').read(); hp=R+'/hand/%s.cpp'%a
    if os.path.exists(hp): t=open(hp).read()
    t,der=conv(a,t,T); note=[]
    for X,q in der.items():
        if q['tpl']: continue
        c=T.get(X,set())
        if len(c)>1: note.append('%s stands for %s'%(X,sorted(c)))
        ty=sorted(c)[0] if c else ('const CThing' if 'Const' in X else 'CThingCreatureBase' if 'Creature' in X else 'CThing'); 
        if not c: note.append('%s guessed %s'%(X,ty))
        t=re.sub(r'\b%s\b(?!\s*<)'%X,'CIntelligentPointer<%s>'%ty,t)
    fw=''.join('class %s;\n'%n for n in sorted({c.replace('const ','') for c in re.findall(r'CIntelligentPointer<([\w ]+)>',t)}) if n[:2]!='T ' and n!='T' and not re.search(r'\b(class|struct) %s\b'%n,t.split('@@HDR@@')[0]))
    left=sorted(set(re.findall(r'\b(?:struct|class) (\w*IntelligentPointer\w+|CBaseIntelligentPointer)\b(?!;)',re.sub(r'//[^\n]*','',t))))
    if left: note.append('LEFT '+' '.join(left))
    t='\n'.join(l if l.lstrip().startswith('//') else re.sub(r'(CIntelligentPointer<[\w ]+>)>',r'\1 >',l) for l in t.split('\n'))
    cp=any(q['copy'] for q in der.values()); asg=any(q['asg'] for q in der.values()); already='engine/CIntelligentPointer.h' in t
    V=[[]]
    if cp: V=[['COPY'],['COPY','@SHOP_POINTER_COPY_LOCAL'],['COPY','COPY_ORIGINAL_CHAIN']]
    if asg: V=[v+w for v in V for w in (['ASSIGN'],['ASSIGN','ASSIGN_DIRECT'],[])]
    if any('T*' not in q['body'] and '(' in q['body'] for q in der.values()): V=V+[v+['FORCEINLINE_CTOR'] for v in V]
    ool=[]
    for q in der.values():
        b=q['body']
        if re.search(r'operator\s*=\s*\([^)]*\)\s*;',b): ool.append('ASSIGN_OUTOFLINE')
        if re.search(r'\w*IntelligentPointer\w*(?:<\w+>)?\(const \w*IntelligentPointer[^)]*&[^)]*\)\s*;',b): ool.append('COPY_OUTOFLINE')
        if re.search(r'(?<!~)\bC\w*IntelligentPointer\w*\((?!const \w*IntelligentPointer)\w[^)]*\)\s*;',b): ool.append('CTOR_OUTOFLINE')
    if ool: o=sorted(set(ool)); V=[[w for w in v if w.split('_')[0] not in [x.split('_')[0] for x in o]]+o for v in V]+V
    if os.environ.get('MORE'):
        M=[x+y+w for x in (['ASSIGN'],['ASSIGN','ASSIGN_DIRECT'],['ASSIGN','ASSIGN_FORCEINLINE'],[]) for y in ([],['FORCEINLINE_CTOR']) for w in ([],['COPY'],['GET_ORIGINAL_CHAIN'])]
        V=V+[v for v in M if v not in V]
    best=None; casts=0; hd=None; V=[(v,None) for v in V]; k_=0
    while k_<len(V):
        v,hd=V[k_]; k_+=1
        D=''.join('#define FABLE_RETAIL_%s\n'%(w[1:] if w[0]=='@' else 'CINTELLIGENTPOINTER_'+w) for w in v)
        if already: z=t.replace('@@HDR@@\n',fw,1); z=z.replace('#include "engine/CIntelligentPointer.h"',D+'#include "engine/CIntelligentPointer.h"',1)
        else: z=t.replace('@@HDR@@\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n'+D+'#include "engine/CIntelligentPointer.h"\n'+fw,1)
        dd=[l for l in z.split('\n') if re.match(r'#define FABLE_RETAIL_CINTELLIGENTPOINTER',l)]   # a header above may take engine/CIntelligentPointer.h in: the switches stand before the first include
        if re.search(r'(?m)^#include "(?!fable_compiler|rebuild_abi)',z[:z.index(dd[0]+'\n')] if dd else ''):
            for q in dict.fromkeys(dd): z=z.replace(q+'\n','')
            i=re.search(r'(?m)^(?!//)',z).start(); z=z[:i]+'\n'.join(dict.fromkeys(dd))+'\n'+z[i:]
        if hd:
            i=re.search(r'(?m)^(?!//)',z).start(); z=z[:i]+hd[0]+z[i:]; j=z.index('#include "engine/CIntelligentPointer.h"\n')+len('#include "engine/CIntelligentPointer.h"\n'); kp=z.find('#pragma pack(push'); j=kp if 0<=kp<j else j; z=z[:j]+hd[1]+z[j:]
        e=R+'/e/%s.cpp'%a; ob=R+'/e/%s.obj'%a; open(e,'w').write(z)
        if os.path.exists(ob): os.remove(ob)
        r=CC_(e,ob,a)
        if not os.path.exists(ob):
            er=[l for l in (r.stdout+r.stderr).split('\n') if 'error' in l]
            if not hd and any('C2440' in l or 'C2664' in l or 'C2227' in l or 'C2027' in l for l in er) and headers(z):
                hd=headers(z); V=[(w,hd) for w,_ in V]; k_=0; continue
            pn=r'(?m)^[^\n/]*\binline\s+void\s*\*\s*(?:__cdecl\s+)?operator new\([^)]*,[^)]*\)\s*\{[^}]*\}[^\n]*\n'
            if any('C2084' in l and 'operator new' in l for l in er) and re.search(pn,t): t=re.sub(pn,'',t); k_=0; continue
            mm=re.search(r'\\%s\.cpp\((\d+)\) : error C(2440|2664|2679)'%a,er[0]) if er else None
            if mm and casts<6:   # the row hands a base class pointer to the pointer of a derived class: the same pointer with its type
                ln=z.split('\n')[int(mm[1])-1]; w=re.sub(r'(CIntelligentPointer<(const )?(\w+)>(?: \w+)?)\((?!\(\3|\(const \3)([^;]*?)\)(?=[;,)]|$)',lambda q:'%s((%s%s*)(%s))'%(q[1],q[2] or '',q[3],q[4]) if not re.match(r'[\w&]+$',q[4]) else '%s((%s%s*)%s)'%(q[1],q[2] or '',q[3],q[4]),ln)
                q=re.match(r'(\s*)(?:this->)?(\w+) = (?!\(|CIntell)([^;]+);(.*)$',ln); y=q and re.search(r'CIntelligentPointer<(const )?(\w+)>\s+%s;'%q[2],z)
                if w==ln and y: w='%s%s = (%s%s*)%s;%s'%(q[1],q[2],y[1] or '',y[2],q[3],q[4])
                if w!=ln and ln in t: t=t.replace(ln,w); casts+=1; k_=0; continue
            best=best or ('COMPILE',v+(['HEADERS'] if hd else []),(er[0] if er else 'timeout')[-170:]); break
        Q=C.sect(ob); eq=[k for k,w in Q.items() if k[1].startswith('.text') and m_(w)==m_(own)]
        if eq:
            tb=[]
            for s,b,rl in objsym(ob):
                if any(C.N(s)==C.N(lead(k)) or s==lead(k) for k in eq):
                    for off,y,ty in rl:
                        if y.startswith('??_7') and ty==6:
                            r_=rtti(u(A+off)); w='??_7'+r_[4:]+'6B@'
                            if y!=w: tb.append('%s should be %s'%(y,w))
            best=('EQUAL' if not tb else 'EQUAL_TABLE',v+(['HEADERS'] if hd else []),'; '.join(tb)); break
        sz=[w[0] for k,w in Q.items() if k[1].startswith('.text')]; best=best or ('DIFF',v,'own %d, text sizes %s'%(own[0],sorted(sz,reverse=True)[:4]))
    l='\t'.join([a,best[0],','.join(best[1]),best[2],' / '.join(note)]); print(l[:260]); rep.write(l+'\n'); rep.flush()
