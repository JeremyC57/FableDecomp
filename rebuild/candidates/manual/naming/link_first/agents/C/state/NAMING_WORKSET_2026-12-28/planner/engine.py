"""engine.py: compiles any text of a row against the finished headers (tree + ready_fixed/ + ready/) and says what its object calls. Used by auto.py. One cl at a time; waits while the load is above 12."""
import os,sys
S='/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export CP_ENV=1; exec nice -n 15 python3 "$@"'%S,'x',os.path.abspath(sys.argv[0])]+sys.argv[1:])
ARGV=sys.argv[:];sys.path.insert(0,S+'/tmp1/ord')
import conf as Q,shutil,pickle,time,hashlib
ORD=Q.ORD;BD=ORD+'eng/';INC=BD+'include/'
def headers():
    """the include tree of the finished state; returns its hash"""
    os.makedirs(BD+'o/_t',exist_ok=True);h=hashlib.md5();src=[]
    for k in sorted(os.listdir(ORD+'ready_fixed')) if os.path.isdir(ORD+'ready_fixed') else ():
        for d,_,fs in os.walk(ORD+'ready_fixed/'+k+'/rebuild/include'):src+=[(os.path.join(d,f)) for f in sorted(fs)]
    for d,_,fs in os.walk(ORD+'ready/rebuild/include'):src+=[os.path.join(d,f) for f in sorted(fs)]
    m={p.split('/rebuild/include/')[1]:p for p in src}                         # ready/ last: it stands on the fixed kits
    for r in sorted(m):h.update(r.encode()+open(m[r],'rb').read())
    h=h.hexdigest()
    if not os.path.exists(BD+'h') or open(BD+'h').read()!=h:
        shutil.rmtree(INC,ignore_errors=True);os.system('cp -rs %srebuild/include %sinclude'%(Q.W,BD))
        for r,p in m.items():
            if os.path.lexists(INC+r):os.remove(INC+r)
            Q.wr(INC+r,Q.rd(p))
        open(BD+'h','w').write(h)
    return h
HH=headers()
mt=open(Q.CP+'mech.py').read();assert 'cl(v,45)' in mt and 't0>44' in mt;mt=mt.replace('cl(v,45)','cl(v,20)').replace('t0>44','t0>19')          # a text that keeps cl busy: go on sooner
sys.argv=['x','-',BD+'o','1'];exec(mt[mt.index('import sys,os'):mt.index('# --- header switches that name')],globals())
os.environ['FABLE_HDR_OVERLAY']=BD+'include'
exec(mt[mt.index("V.use_toolset('')"):mt.index("if __name__=='__main__':")].replace("if y[2]>0 and y[3]==2 and s[y[2]][0]","if y[2]>0 and (y[3]==2 or y[0][:3]=='_$E') and s[y[2]][0]"),globals());TD=BD+'o/_t'
D=Q.naming();u=bind()[1];OLD={};SXF,TXF=Q.index()
LATN={l.split('\t')[1] for l in open(ORD+'LATER.tsv').read().split('\n')[1:] if l[:1]=='N'}
DEC={a:d['right'] for a,d in D.items() if a not in LATN and d.get('right')}
for a,r in DEC.items():
    for n in set(u.get(a,()))|{own.get(a),LH.get(a)}:
        if n and n!=r:OLD.setdefault(n,set()).add(a);t.get(n,set()).discard(a)
    t[r].add(a)
    if a in own:own[a]=r
OLD={n:A for n,A in OLD.items() if not t.get(n)}                             # a name that is still right for another address is no old name
M.clear()
for n,X in t.items():
    if '?A0x' in n:M.setdefault(mk(n),set()).update(X)
ge=lambda n:n.replace('??_E','??_G',1)
def load():
    while os.getloadavg()[0]>12:time.sleep(10)
def flags(a,txt=None):
    f=CATF.get(a);return tuple(q for q in f.split() if q not in DROP|{'-'}) if f is not None else flg(a) if a in c else ()
CATF={l.split('\t')[0]:l.split('\t')[3] for l in open(ORD+'CATALOG.tsv').read().split('\n')[1:] if l}
def sites(a,o,leaf):
    """-> dict(own='equal'/'DIFFERENT'/'NONE', bytes, calls={(target,name)} of every function of the object whose home is known, syms, old={old names in use}, unk={names without a home in use}, ncopies, copies)"""
    e=ev((a,o,leaf))
    if e is None:return None
    oe,U,X,st=e;s,Y=read(o);r=dict(own='NONE' if not oe else 'equal' if oe[0] else 'DIFFERENT',size=oe[1] if oe else 0,wrong=sorted(U),unused=len(X),calls=set(),mine=set(),old=set(),unk=set(),syms={y[0] for y in Y})
    N={mk(x) for x in(leaf,own.get(a),LH.get(a)) if x};r['ownname']=None
    for y in Y:
        if y[2]<=0 or not s[y[2]][0].startswith('.text') or y[3] not in(2,3) or y[0][:1] in'.$':continue
        me=mk(y[0]) in N or y[0][:1]=='_' and y[0][1:] in N
        h=a if me else None
        if me:r['ownname']=y[0]
        if me and not(oe and oe[0]):continue
        if not me:
            q=t.get(y[0],set());h=next(iter(q)) if len(q)==1 else None
            if h is None or any(y[0]==n for _,n in U|X):continue
        b=s[y[2]][1];z=y[1]
        for k,sn,ty in s[y[2]][2]:
            if k<z or sn[:1] in'$.' or sn[:4] in('__re','__im','??_C'):continue
            x=dw(int(h,16)+k-z)
            if x is None:continue
            ad=struct.unpack_from('<i',b,k)[0];x='%08x'%((x-ad)&0xffffffff if ty!=20 else (x+int(h,16)+k-z+4-ad)&0xffffffff)
            r['calls'].add((x,sn))
            if me:r['mine'].add((x,sn))
    refs={sn for q in s.values() if q[0][:6]!='.debug' for k,sn,ty in q[2]}
    r['old']={n for n in r['syms'] if n in OLD};r['unk']={n for n in refs if n[:1] in'?_@' and not t.get(n) and not M.get(mk(n)) and n not in OLD and n[:4] not in('??_C','__re') and n[:3]!='_$E'}
    return r
def fits(x,sn):
    """does the name sn fit the retail address x? None: nothing known"""
    if x in DEC:return ge(sn)==ge(DEC[x]) or mk(sn)==mk(DEC[x])
    if t.get(sn):return x in t[sn] or x in t.get(ge(sn),())
    if sn in OLD:return False
    return None
CACHE=BD+'cache.pkl';CA=pickle.load(open(CACHE,'rb')) if os.path.exists(CACHE) else {}
def msg(a,x,fl):
    open(TD+'/%s.cpp'%a,'w',errors='surrogateescape',newline='').write(x);g=V.BASE_FLAGS+list(fl);z=V.cl(['/nologo','/c']+g+V.row_defines(g)+['/Fo'+TD+'/',TD+'/%s.cpp'%a],dict(E,MECH_LIMIT='6'))
    os.path.exists(TD+'/%s.cpp'%a) and os.remove(TD+'/%s.cpp'%a)
    if os.path.exists(TD+'/%s.obj'%a):return None
    t_=(getattr(z,'stdout','') or '')+(getattr(z,'stderr','') or '');l=[q.strip() for q in t_.split('\n') if 'error' in q][:2];return ' // '.join(re.sub(r'^.*[\\/]','',q)[:240] for q in l) or 'no message: '+t_[-200:]
def bare(x):
    """the text with comments, strings and #else arms blanked, same length"""
    z=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',lambda m:re.sub(r'[^\n]',' ',m[0]),x,flags=re.S);o=[];st=[]
    for l in z.split('\n'):
        m=re.match(r'\s*#\s*(\w+)',l)
        if m and m[1][:2]=='if':st.append(0)
        elif m and m[1] in('else','elif') and st:st[-1]=1
        elif m and m[1]=='endif' and st:st.pop()
        o.append(' '*len(l) if any(st) or m else l)
    return '\n'.join(o)
def reap():
    """a cl that ran into its time limit stays behind: end it (only processes of this folder: their command line names BD)"""
    import signal
    for p in os.listdir('/proc'):
        if p.isdigit():
            try:x=open('/proc/%s/cmdline'%p,'rb').read()
            except OSError:continue
            if b'cl.exe' in x[:200] and rb'\tmp1\ord\eng\o' in x:
                try:os.kill(int(p),signal.SIGTERM)
                except OSError:pass
def braces(x):
    z=bare(x);return z.count('{')-z.count('}')
_ok=set()
def lack(x):
    """#include lines that find nothing: cl waits without end for them"""
    o=[]
    for h in re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"',x,re.M):
        if h in _ok or '/' not in h:continue
        p=INC+h if '..' not in h else Q.W+'rebuild/'+h[3:] if h.startswith('../src/compiled/') else None
        if p and os.path.exists(p):_ok.add(h)
        elif not (h.startswith('../src/compiled/') and os.path.exists(BD+h[3:])):o.append(h)
    return o
LEAF=re.compile(r'^// Leaf:\s*(\S+)',re.M)
INCS=re.compile(r'^[ \t]*#[ \t]*include[ \t]+"\.\./(src/compiled/[^"]+)"',re.M)
def srcfile(p,t=None):
    """the finished text of another row's source, as an #include of a thin row finds it; t: put a better text in its place"""
    q=BD+p
    if t is not None:
        if os.path.lexists(q):os.remove(q)
        Q.wr(q,t);return
    return Q.rd(q) if os.path.exists(q) else Q.wt('rebuild/'+p) or ''
def syncsrc():
    """eng/src: the finished sources"""
    shutil.rmtree(BD+'src',ignore_errors=True);os.system('cp -rs %sready/rebuild/src %ssrc'%(ORD,BD))
_adj={};_md={};_clo={}
def _incs(p):
    """headers that the file p names (whatever #if they stand under), found as cl finds them"""
    if p not in _adj:
        b=Q.rd(p);_md[p]=hashlib.md5(b.encode('utf8','surrogateescape')).hexdigest();o=set()
        for h in re.findall(r'^[ \t]*#[ \t]*include[ \t]+["<]([^">]+)[">]',b,re.M):
            for q in(os.path.normpath(os.path.dirname(p)+'/'+h),os.path.normpath(INC+h)):
                if os.path.isfile(q):o.add(q)
        _adj[p]=o
    return _adj[p]
def _reach(p):
    if p not in _clo:
        S_={p};st=[p]
        while st:
            for q in _incs(st.pop()):
                if q not in S_:S_.add(q);st.append(q)
        _clo[p]=S_
    return _clo[p]
def closure(x):
    """hash of every header that the text can reach: a change of another header leaves its result valid"""
    S_=set()
    for h in re.findall(r'^[ \t]*#[ \t]*include[ \t]+["<]([^">]+)[">]',x,re.M):
        q=os.path.normpath(INC+h)
        if os.path.isfile(q) and '/src/compiled/' not in h:S_|=_reach(q)
    return hashlib.md5(''.join(sorted(p+_md[p] for p in S_)).encode()).hexdigest()
def run(J,keep=False,say=None,FL={}):
    """J: {address: text} -> {address: result of sites() or str = error}. Results are cached by text, flags and headers"""
    R={};K={};B=[]
    for a,x in J.items():
        fl=flags(a) if FL.get(a) is None else tuple(FL[a]);m=LEAF.search(x);leaf=m[1] if m else None
        k=(a,hashlib.md5((x+repr(fl)+HH+repr(DEC.get(a))+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest());K[a]=k
        h_=[srcfile(p) for p in INCS.findall(x)];k2=(a,'c'+hashlib.md5((x+repr(fl)+closure(x)+repr(DEC.get(a))+''.join(z+closure(z) for z in h_)).encode('utf8','surrogateescape')).hexdigest())
        if k in CA and k2 not in CA:CA[k2]=CA[k]
        K[a]=k2
        if k2 in CA and not keep:R[a]=CA[k2];continue
        if a not in c or c[a].get('Compiler'):R[a]='other toolset';continue
        if braces(x)!=0:R[a]='braces do not match (%+d)'%braces(x);continue          # cl waits without end for the missing one
        q=lack(x)
        if q:R[a]='missing header '+', '.join(q);continue
        B.append((a,x,fl,leaf))
    B.sort(key=lambda z:z[2])
    for i in range(0,len(B),24):
        load();P=B[i:i+24]
        for a,*_ in P:
            if os.path.exists(TD+'/%s.obj'%a):os.remove(TD+'/%s.obj'%a)
        comp([z[:3] for z in P])
        reap()
        for a,x,fl,leaf in P:
            o=TD+'/%s.obj'%a;m=msg(a,x,fl) if not os.path.exists(o) else None
            if m:R[a]='no object: '+m
            else:
                if leaf and leaf[0] not in'?_@':
                    q={y[0] for y in read(o)[1] if y[2]>0 and y[3]==2 and re.match(r'\?(\?\$)?%s@'%re.escape(leaf),y[0])}
                    if len(q)==1:leaf=q.pop()
                try:R[a]=sites(a,o,leaf) or 'the object cannot be read'
                except Exception as e_:R[a]='the object cannot be read: '+repr(e_)[:80]
            CA[K[a]]=R[a]
            if not keep and os.path.exists(o):os.remove(o)
        if say:print('%s %d of %d'%(say,min(i+24,len(B)),len(B)),time.strftime('%H:%M:%S'),flush=True)
        if i//24%5==4:save()
    save();return R
def save():pickle.dump(CA,open(CACHE+'.n','wb'));os.replace(CACHE+'.n',CACHE)
