# kitcallee.py KIT : for every row of an unbuilt kit, the callee names of q's new object against the home at the address that Fable.exe calls (home = the kit's own new name, else self_symbols.tsv, else reloc_bindings)
import sys,os,re,struct,collections
W=os.environ.get('W') or os.getcwd(); LT=os.environ['LT']; sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC
from objeq_rename import N as NM
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]; rows=open(f'{L}in/{K}/rows.txt').read().split()
H={};B=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv'): q=l.rstrip('\n').split('\t'); H[q[0]]=q[1]
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: B[q[1]].add(q[0])
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
SEC=[(struct.unpack_from('<I',b,o+i*40+12)[0]+0x400000,struct.unpack_from('<I',b,o+i*40+16)[0],struct.unpack_from('<I',b,o+i*40+20)[0]) for i in range(n)]
def rd(a,k):
    for v,s,r in SEC:
        if v<=a<v+s: return b[r+a-v:r+a-v+k]
own={};obj={}
for r in rows:
    p=f'{L}q/{r}.n.obj'
    if not os.path.exists(p): print(r,'no object'); continue
    leaf=re.findall(r'^// *Leaf: *(\S+)',open(f'{L}in/{K}/src/{r}.cpp').read(),re.M)
    s,y=DC.read(p); c={k[2]:i for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
    full=[k for k in c if leaf and k==leaf[0]] or [k for k in c if k==H.get(r)] or [k for k in c if leaf and leaf[0].strip('?_').split('@')[0] in k and s[c[k]].get('sel') in (None,1)] 
    if not full: print(r,'NO OWN',leaf,list(c)[:4]); continue
    own[r]=full[0]; obj[r]=(s,y,c[full[0]])
    if not leaf or leaf[0]!=full[0]: print(r,'leaf',leaf,'!=',full[0])
seen=set()
for r,(s,y,i) in obj.items():
    for of,j,ty in s[i]['rel']:
        d=y[j]['name']
        if d.startswith(('$','__real','??_C@','.')): continue
        x=struct.unpack('<I',rd(int(r,16)+of,4))[0]; t='%08x'%((x+int(r,16)+of+4)&0xffffffff if ty==20 else x)
        h=own.get(t) or H.get(t)
        if h:
            if NM(h)!=NM(d) and (r,d,t) not in seen: print(r,t,'IN KIT' if t in own else 'landed','| calls',d,'| home',h)
        elif ty==20 and d not in B.get(t,()): print(r,t,'no home | calls',d,'| bindings',sorted(B.get(t,()))[:3])
        seen.add((r,d,t))
