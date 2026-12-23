"""prove.py [plan.pkl] [ROW...]: compile every planned row text (one cl at a time) and write PROVEN.tsv.
A row is proven when (1) its own function has retail's bytes at its address (address fields masked) and every call or data target is retail's by name,
(2) every table the edit is for has retail's functions slot by slot, (3) no table that was right before is wrong now. Columns: row, compiled, own function, tables, other
copies in the object that differ from retail (new ones only), verdict."""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from trial import *; import hashlib, objtab
VERD={(q['table'],q['object']):q for q in R(O+'vft/vft_copies.tsv')}
NM=names
_h=ME+'work/handplan.pkl'
if os.path.exists(_h): PL.update(pickle.load(open(_h,'rb')))      # texts written by hand win
ALIAS=lambda n:re.sub(r'^\?\?_E','??_G',L.blank(n))
def slotok(s,a):
    r=rowname(a) or ''
    if s=='__purecall': return a=='00bfea08'
    if ALIAS(s)==ALIAS(r): return True
    if any(ALIAS(s)==ALIAS(x) for x in NM.get(a,())): return True
    c=pdbat.get(L.blank(s)); 
    if c and int(c,16)==int(a,16): return True
    m=re.match(r'\?\?_E(\w+(?:@\w+)*)@@(?:W|G)\w*@?AEPAXI@Z',s)               # deleting destructor through a second base: sub ecx,n ; jmp ??_G
    if m:
        d=pe.read(int(a,16),12); k=3 if d[:2]==b'\x83\xe9' else 6 if d[:2]==b'\x81\xe9' else None
        if k and d[k]==0xe9:
            t='%08x'%((int(a,16)+k+5+int.from_bytes(d[k+1:k+5],'little',signed=True))&0xffffffff); return ALIAS(rowname(t) or '').startswith('??_G'+m.group(1)+'@@') or any(x.startswith(('??_G'+m.group(1)+'@@','??_E'+m.group(1)+'@@')) for x in NM.get(t,()))
    return False
def tabcheck(sl,addr):
    rr=retail(addr)
    if len(rr)!=len(sl): return '%d slots, retail %d'%(len(sl),len(rr))
    bad=['slot %d %s, retail 0x%s %s'%(i,s,f.upper(),rowname(f)) for i,(s,f) in enumerate(zip(sl,rr)) if not slotok(s,f)]
    return '; '.join(bad[:3]) if bad else ''
def tabaddr(n): return [int(x,16) for x in va.get(n) or []]
COMP_=[]
def leafcheck(o,new,old,tabs):
    leaf=L.blank(slf[o])
    if leaf not in new:                                         # the class got its true name: the row's own name follows
        b0=re.match(r'\?(\?_?[A-Z0-9]|\??\w+)',leaf).group(1); od0,orel0=old.get(leaf,(b'',[])); k=[x for x in new if x not in old and re.match(r'\?(\?_?[A-Z0-9]|\??\w+)',x) and re.match(r'\?(\?_?[A-Z0-9]|\??\w+)',x).group(1)==b0 and mask(*new[x])==mask(od0,orel0)]
        if len(k)!=1: return 'own function gone: '+leaf
        COMP_.append('own function: %s -> %s%s'%(slf[o],k[0],' (PDB)' if k[0] in NM.get(o,()) else '')); leaf=k[0]; old=dict(old); old[leaf]=(od0,orel0)
    d,rel=new[leaf]; n=len(d); r=pe.read(int(o,16),n); base=int(o,16)
    od,orel=old.get(leaf,(b'',[]))
    if mask(d,rel)!=mask(r,rel):
        while n and d[n-1] in(0xcc,0x90): n-=1
        if mask(d[:n],rel)!=mask(r[:n],rel): return 'bytes differ from retail'+(' (as the landed row does)' if mask(d,rel)==mask(od,orel) else '')
    on={a:w for a,t,w in orel}; T_=dict((L.blank(x),y) for x,y in tabs)
    for a,t,w in rel:
        if a+4>len(d): continue
        v=int.from_bytes(r[a:a+4],'little'); add=int.from_bytes(d[a:a+4],'little')
        tgt=(base+a+4+v+(0))&0xffffffff if t==20 else (v-add)&0xffffffff
        w2=L.blank(w)
        if on.get(a)==w: continue
        if w=='?NullChar@CCharString@@1DB' and tgt==0x129aaf4: COMP_.append('0x0129AAF4: %s -> %s (fable_string.h)'%(on.get(a),w)); continue   # the header's name of the shared empty text
        if w2.startswith('$') and on.get(a,'').startswith('$'): continue
        ok=(w2 in T_ and T_[w2]==tgt) or tgt in tabaddr(w) or pdbat.get(w2)=='%08x'%tgt or '%08x'%tgt in byname.get(w2,())
        if not ok and on.get(a) and re.match(r'\??\??[\w$]+',w).group(0)==re.match(r'\??\??[\w$]+',on[a]).group(0) and re.sub(r'@.*','',w)==re.sub(r'@.*','',on[a]) and '%08x'%tgt in byname.get(L.blank(on[a]),('%08x'%tgt,)):
            COMP_.append('0x%08X: %s -> %s%s'%(tgt,on[a],w,' (PDB)' if w in NM.get('%08x'%tgt,()) else '')); continue
        if not ok: return 'target at +0x%x: %s, retail 0x%08X (landed: %s)'%(a,w,tgt,on.get(a))
    return ''
def REFQ(t): return t.startswith('??_7?$CIntelligentPointer@')
def prove(o,r):
    f=ME+'rows/'+os.path.basename(r['src']); open(f,'w').write(r['new']); obj=ME+'rows/'+o+'.obj'
    if os.path.exists(obj): os.unlink(obj)
    flags=[x for x in fl[o][3].split() if x not in('/O2','/Oy','/W3','/D_USE_ANSI_CPP')]; env=dict(os.environ)
    if fl[o][2]: env['C32X_TOOLSET']=fl[o][2]
    p=subprocess.run([ME+'tools/cc.sh',f,obj]+flags,capture_output=True,text=True,env=env,timeout=110)
    if not os.path.exists(obj): return dict(compiled='no',leaf='',tabs='',copies='',verdict='hand',why='compile: '+' | '.join(re.sub(r'^.*?\(','(',l) for l in p.stdout.splitlines() if 'error' in l)[:300])
    lo=objpath(o) if os.path.exists(objpath(o)) else objpath(fl[o][4]) if fl[o][4] else None
    old=funcs(lo) if lo and os.path.exists(lo) else {}; new=funcs(obj)
    COMP_.clear(); lf=leafcheck(o,new,old,r['tabs'])
    objtab.objpath=lambda x:obj; T=objtab.read('x'); objtab.objpath=lambda x:lo; T0=objtab.read('x') if old else {}
    bad=[];done=0
    for t,a in r['tabs']:
        if t not in T: 
            k=[x for x in T if x.split('@@6B')[0]==t.split('@@6B')[0]]
            if len(k)==1: t=k[0]
            else: bad.append('%s is not in the object'%t); continue
        z=tabcheck(T[t],a); done+=1
        if z: bad.append('%s: %s'%(t,z))
    lf_={x[0] for x in r.get('left',())}
    for t,s in T.items():
        if t in lf_ or any(t==x for x,_ in r['tabs']): continue
        ad=tabaddr(t); was=VERD.get((t,o),{}).get('verdict')
        if t in T0 and T0[t]==s: continue
        if len(ad)==1:
            z=tabcheck(s,ad[0])
            if z and (was=='right' or t not in T0): bad.append('%s %s: %s'%('no longer right' if was=='right' else 'new table',t,z))
        elif t not in T0 and not ad: bad.append('new table %s has no retail address'%t) if not REFQ(t) else None
        elif was=='right': bad.append('no longer right: '+t)
    leaf=L.blank(slf[o]); neq=[k for k in new if k!=leaf and (k not in old or mask(*old[k])!=mask(*new[k])) and same_as_retail(k,*new[k]) is False]
    v='proven' if not lf and not bad else 'hand'
    if v=='proven' and neq: v='proven, copy differs'
    if COMP_ and v!='hand': v+=', with respell'
    return dict(respell=' ; '.join(dict.fromkeys(COMP_)),compiled='yes',leaf='equal' if not lf else lf,tabs='right (%d)'%done if not bad else ' || '.join(bad),copies=' '.join(neq),verdict=v,why='' if v!='hand' else (lf or bad[0]))
COL=['row','own_function_name','compiled','leaf','tabs','copies','verdict','why','respell','sha']
def main(rows,out):
    old={}
    if os.path.exists(out): old={q['row']:q for q in R(out)}
    n=0
    for o in rows:
        r=PL[o]
        if 'new' not in r or not r['status'].startswith('auto'): continue
        h=hashlib.sha1(r['new'].encode()).hexdigest()[:12]
        if o in old and old[o]['sha']==h: continue
        try: q=prove(o,r)
        except Exception as e: q=dict(compiled='?',leaf='',tabs='',copies='',verdict='hand',why='tool: %r'%e)
        q.update(row=o,own_function_name=slf[o],sha=h); old[o]=q; n+=1
        if n%10==0: save(old,out)
    save(old,out); print(n,'compiled;',C.Counter(q['verdict'] for q in old.values()))
def save(old,out):
    with open(out+'.tmp','w') as f:
        f.write('\t'.join(COL)+'\n')
        for o in sorted(old): f.write('\t'.join(str(old[o].get(c,'')).replace('\t',' ').replace('\n',' ') for c in COL)+'\n')
    os.replace(out+'.tmp',out)
def inC(o): return '00980000'<=o<'00c00000' or '00cd0000'<=o<'00f40000'
if __name__=='__main__':
    a=sys.argv[1:]
    if a and a[0]=='-o': main(a[2:],a[1])
    elif a and a[0]=='C': main([o for o in sorted(PL) if inC(o)],ME+'for_c/PROVEN.tsv')
    elif a and a[0]=='all': main([o for o in sorted(PL) if not inC(o)],ME+'PROVEN.tsv')
    else: main(a,ME+'work/PROVEN_test.tsv')
