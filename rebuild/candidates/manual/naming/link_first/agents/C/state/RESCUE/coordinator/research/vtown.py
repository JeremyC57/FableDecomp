# vtown.py OBJDIR ADDR.. : reads every class table that the row's own function stores (address = the word in Fable.exe at the relocation) and compares each slot's name with the address there
import sys,struct,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad'
b=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
sec=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]
def rd(va):
    for vs,v,rs,ro in sec:
        if v<=va-0x400000<v+rs: return struct.unpack_from('<I',b,ro+va-0x400000-v)[0]
home=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and len(p[0])==8: home[int(p[0],16) if all(c in '0123456789abcdef' for c in p[0]) else 0].add(p[1])
import re,subprocess
for l in subprocess.run(['grep','-rHm1','^// Leaf:','rebuild/src/compiled','--include=*.cpp'],capture_output=True,text=True).stdout.splitlines():
    m=re.match(r'.*_([0-9a-f]{8})\.cpp:// Leaf:\s*(\S+)',l)
    if m and '@@' in m[2]: home[int(m[1],16)].add(m[2])
    if m: home[int(m[1],16)]
LEAF={}
for l in open(os.environ['OWNERS']):
    q=l.split('\t')
    if len(q)>1: LEAF[q[0]]=q[1].strip()
at=collections.defaultdict(set)
for a,s in home.items():
    for x in s: at[x].add(a)
tot=collections.Counter(); zero=[]; U=collections.defaultdict(set)
PAR={v:k for k,v in sorted(LEAF.items(),reverse=True)}
for a in sys.argv[2:]:
    if a>='01200000' and PAR.get(LEAF.get(a),a) in sys.argv[2:] and PAR.get(LEAF.get(a),a)<'01200000': tot['unwind row, its parent is read']+=1; continue   # it carries the name of its parent, whose table stands at the parent's address
    d=open(f'{sys.argv[1]}/{a}.obj','rb').read(); m,ns,ts,ps,nsy,oh,fl=struct.unpack_from('<HHIIIHH',d); st=ps+18*nsy
    def nm(i):
        e=d[ps+18*i:ps+18*i+18]; return ((d[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0')[0]) if e[:4]==b'\0'*4 else e[:8].rstrip(b'\0')).decode('latin1')
    sy=[];i=0
    while i<nsy:
        e=d[ps+18*i:ps+18*i+18]; v,sc,ty,cl,ax=struct.unpack_from('<IhHBB',e,8); sy.append((i,nm(i),v,sc,ty)); i+=1+ax
    S_={k+1:struct.unpack_from('<IIIIIIHHI',d,20+oh+40*k+8) for k in range(ns)}
    def rel(sc):
        vs,va,rs,ro,rp,lp,nr,nl,ch=S_[sc]; return [struct.unpack_from('<IIH',d,rp+10*k) for k in range(nr)]
    own=[s for s in sy if (s[1] in home[int(a,16)] or s[1]==LEAF.get(a)) and s[3]>0] or [s for s in sy if LEAF.get(a) and s[1].startswith(LEAF[a].split('@@')[0]+'@@') and s[3]>0]
    if not own: tot['no own symbol']+=1; print(a,'no own symbol'); continue
    pos={s[1]:(s[3],s[2]) for s in sy if s[1].startswith('??_7') and s[3]>0}
    seen=set(); end=min([q[2] for q in sy if q[3]==own[0][3] and q[4]==0x20 and q[2]>own[0][2]] or [1<<30])   # the row's own function ends where the next function of the section begins
    for va,si,ty in rel(own[0][3]):
        if va>=end: continue
        t=nm(si)
        if t.startswith('??_7') and t in pos and t not in seen and va>=own[0][2]:
            seen.add(t); T=rd(int(a,16)+va-own[0][2]); sc,off=pos[t]; R=sorted((r[0]-off,nm(r[1])) for r in rel(sc) if r[0]>=off)
            bad=[];unk=0
            for k,(q,x) in enumerate(R):
                w=rd(T+q)
                if x.startswith('??_E'):
                    x='??_G'+x[4:]; g=[s for s in sy if s[1]==x and s[3]>0]
                    if not g: tot['slot0: no copy in the object']+=1; zero.append((a,x,hex(w),'NO COPY',w in at[x]))
                    else:
                        sc2=g[0][3]; f0,nb=S_[sc2][3],S_[sc2][2]; c=bytearray(d[f0:f0+nb]); q0=[(r[0],nm(r[1]),r[2]) for r in rel(sc2)]
                        while c and c[-1]==0xcc: c.pop()
                        fo=[ro+w-0x400000-v for vs,v,rs,ro in sec if v<=w-0x400000<v+rs][0]; e=bytearray(b[fo:fo+len(c)]); tg=[]
                        for z,xn,rt in q0:
                            tv=struct.unpack_from('<I',e,z)[0]; tv=(tv+w+z+4)&0xffffffff if rt==20 else tv; tg.append((xn,tv)); c[z:z+4]=e[z:z+4]=b'0000'
                        wrong=[(xn,hex(tv)) for xn,tv in tg if tv not in at.get(xn,())]
                        eq=c==e; tot['slot0 copy '+('EQUAL' if eq else 'DIFFERENT')+(' landed name' if w in at[x] else ' landed under another name')]+=1
                        if not eq or wrong or w not in at[x]: zero.append((a,x,hex(w),'bytes equal' if eq else 'BYTES DIFFER','targets to look at' if wrong else 'targets ok',wrong[:3],sorted(home.get(w,()))[:1]))
                    continue
                if x=='__purecall': ok= w in at[x] or w==0xBFEA66 or True; tot['pure']+=1; continue
                if w in at.get(x,()): tot['slot ok']+=1
                elif at.get(x) or home.get(w): bad.append((k,x,hex(w),sorted(home.get(w,()))[:1])); tot['SLOT BAD']+=1
                else: unk+=1; tot['slot without any landed name']+=1; U[(x,hex(w))].add(a)
            nxt=rd(T+4*len(R)); tot['tables']+=1
            if bad or os.environ.get('ALL'): print(a,t,hex(T),'slots',len(R),'next word',hex(nxt or 0),'BAD',bad[:4],'unknown',unk)
print(dict(tot))
for z in zero: print('SLOT0',*z)
print('unlanded slots',len(U)); [print('  U',*k,len(v)) for k,v in sorted(U.items())[:int(os.environ.get('NU','12'))]]
