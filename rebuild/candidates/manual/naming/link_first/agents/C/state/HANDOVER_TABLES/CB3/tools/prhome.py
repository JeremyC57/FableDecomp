# prhome.py KIT [OBJPATTERN] [readme]: the predicate classes' copies in the kit's new objects against their homes: Fable.exe (??_GCIsThingAlive 0x00CDF160, ??1CIsThingAlive 0x00E241B0, ??_GCPredicateBase 0x00CDDB40) or, where Fable.exe has
# no body of its own (??0 and ??1CPredicateBase, inline everywhere), the landed objects 0x00E799F0 and 0x00CDD6B0; the table ??_7CPredicateBase slot by slot with the one of 0x00CDD6B0 and Fable.exe's 0x012C2FF4. Compared: bytes and the address of every called or named thing
import os,sys,re,struct,subprocess,collections; L=os.environ['L']; os.chdir(os.environ['W']); sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC, census_pairs as CP
K=sys.argv[1]; O=f'{L}/b/{K}/_work/obj/'; ent=CP.catalog('.'); N='@NScript@@'
AD={'??_7CIsThingAlive'+N+'6B@':0x12c32f0,'??1CScriptThing@@UAE@XZ':0x4aa840,'??_7CScriptThing@@6B@':0x1238c8c,'??_7CPredicateBase'+N+'6B@':0x12c2ff4,'??3@YAXPAX@Z':0xbfe9bc,'??1CIsThingAlive'+N+'UAE@XZ':0xe241b0,'??1CBaseClass@@UAE@XZ':0x99a2e0,'__purecall':None}
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SE=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def rd(a,n):
    for vs,va,rs,ro in SE:
        if va<=a-0x400000<va+max(vs,rs): return E[ro+a-0x400000-va:][:n]
def g(p):
    s,y=DC.read(p); D={}
    for k,i in DC._key(s).items():
        if isinstance(k[2],str) and (k[1].startswith('.text') or k[2].startswith('??_7')): D[k[2]]=(bytes(s[i]['raw']).rstrip(b'\x90\xcc') if k[1].startswith('.text') else bytes(s[i]['raw']),tuple((o,y[j]['name'],t) for o,j,t in s[i]['rel']))
    return D
def ref(a):
    o=f'{L}/nv/ref_{a}.obj'
    if not os.path.exists(o): subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True)
    return g(o)
def exe(c,a):
    b,r=c; e=bytearray(rd(a,len(b))); m=bytearray(b); why=[]
    if rd(a+len(b),1) not in(b'\xcc',b'\x90',b''): why.append('Fable.exe goes on')
    for o,n,t in r:
        v=struct.unpack_from('<I',e,o)[0]; tgt=v if t==6 else (v+a+o+4)&0xffffffff
        if AD.get(n)!=tgt: why.append(f'{n} for 0x{tgt:08X}')
        m[o:o+4]=e[o:o+4]
    if bytes(m)!=bytes(e) or 'goes on' in ''.join(why): return 'DIFFERS: %d bytes, %s'%(len(b),', '.join(n for _,n,_ in r) or 'no name')
    return '; '.join(why) or 'EQUAL'
R9,RB=ref('00e799f0'),ref('00cdd6b0'); G=collections.OrderedDict()
H=[('??_GCIsThingAlive'+N+'UAEPAXI@Z','0x00CDF160 in Fable.exe',0xcdf160),('??1CIsThingAlive'+N+'UAE@XZ','0x00E241B0 in Fable.exe',0xe241b0),('??_GCPredicateBase'+N+'UAEPAXI@Z','0x00CDDB40 in Fable.exe',0xcddb40),
 ('??1CPredicateBase'+N+'UAE@XZ','the copy in 0x00E799F0 (no body in Fable.exe)',R9),('??0CPredicateBase'+N+'QAE@XZ','the copy in 0x00CDD6B0 or 0x00E799F0 (no body in Fable.exe)',(RB,R9)),('??_7CPredicateBase'+N+'6B@','the table in 0x00CDD6B0 (0x012C2FF4 in Fable.exe)',RB)]
print('refs',[(f[:24],f in R9,f in RB) for f,_,_ in H])
for a in [l.split('\t')[0] for l in open(f'{L}/b/{K}/OWNERS.tsv').read().splitlines()[1:]]:
    x=g(os.environ.get('OB','%s').replace('%s',O+a+'.new.obj').replace('ROW',a))
    for f,h,w in H:
        if f not in x: v='no copy'
        elif isinstance(w,int): v=exe(x[f],w)
        else: v='EQUAL' if any(x[f]==z.get(f) for z in(w if isinstance(w,tuple) else (w,))) else 'DIFFERS: %d bytes, %s'%(len(x[f][0]),','.join(n for _,n,_ in x[f][1]) or 'no name')
        G.setdefault((f,h),collections.defaultdict(list))[v].append(a)
T='| Copy | Home | Result | Rows |\n|---|---|---|---|\n'
for (f,h),d in G.items():
    for v,r in sorted(d.items(),key=lambda z:-len(z[1])): 
        print(f,h,v,len(r),' '.join(r)[:200]); T+=f"| `{f}` | {h} | {'equal' if v=='EQUAL' else v} | {len(r)}{': '+' '.join('0x'+a.upper() for a in r) if v!='EQUAL' and len(r)<20 else ''} |\n"
if 'readme' in sys.argv:
    p=f"{os.environ['KITS']}/{K}/README.md"; t=open(p).read(); S='## The predicate classes, copy by copy\n'; t=re.sub(re.escape(S)+r'.*?(?=\n## )','',t,flags=re.S).replace('\n\n\n','\n\n')
    i=t.index('\n## 3. Counts'); open(p,'w').write(t[:i].rstrip('\n')+'\n\n'+S+'\nCompared: the bytes, and the address of everything that is called or named.\n\n'+T+t[i:])
