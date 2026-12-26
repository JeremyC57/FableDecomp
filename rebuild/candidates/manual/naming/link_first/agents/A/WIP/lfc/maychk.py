import sys,struct,glob,re,collections
from capstone import *
exe,S,tsv=sys.argv[1:4]; want=[a.lower().replace('0x','') for a in sys.argv[4:]]
d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(v):
    for vs,va,rs,rp in sec:
        if va<=v-0x400000<va+max(vs,rs): return v-0x400000-va+rp
md=Cs(CS_ARCH_X86,CS_MODE_32)
def body(v,lim=0x200):
    out=[]
    for i in md.disasm(d[off(v):off(v)+lim],v):
        out.append(i)
        if i.mnemonic in('ret','int3') or (i.mnemonic=='jmp' and i.op_str.startswith('0x') and not v<=int(i.op_str,16)<v+lim): break
    return out
F=collections.defaultdict(dict)
for k in 'rf':
    cur=None
    for l in open(S+'/tpi_%s.txt'%k,encoding='utf-8',errors='replace'):
        m=re.match(r'== (\S+)',l)
        if m: cur=m[1]; continue
        if cur:
            m=re.match(r'\s+(\w+) void \(\) \[(\w+)\]',l)
            if m and m[1]==cur.split('::')[-1]: F[cur][k]=m[2]
def rtti(vt):
    try:
        col=struct.unpack_from('<I',d,off(vt-4))[0]; td=struct.unpack_from('<I',d,off(col+12))[0]; b=d[off(td+8):off(td+8)+200]; return b.split(b'\0')[0].decode()
    except Exception: return '?'
def stores(b):
    r=[]
    for i in b:
        m=re.match(r'dword ptr \[\w+\], (0x[0-9a-f]+)$',i.op_str)
        if i.mnemonic=='mov' and m and off(int(m[1],16)): r.append(int(m[1],16))
    return r
rows={}
for l in open(tsv,encoding='utf-8'):
    p=l.rstrip('\n').split('\t'); rows[p[0].lower().replace('0x','')]=p
bad=0; nc=collections.Counter(); nl=collections.Counter()
for a in want:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); leaf=re.search(r'(?m)^// Leaf: \?\?0(\S+?)@@QAE@XZ',open(f[0],errors='replace').read()) if f else None
    st=stores(body(int(a,16))); g0=rows.get(a,['',''])[1][3:].replace('@@QAE@XZ',''); own=[x for x in st if rtti(x)=='.?AV%s@@'%g0] or (st[-1:] if st and rtti(st[-1]).startswith('.?AV') else [])
    q=rtti(own[0])[4:-2] if own else '?'; n1='::'.join(reversed(q.split('@')))
    given=rows.get(a,['',''])[1]
    if leaf and leaf[1]!=q: print('LANDED NAME',a,leaf[1],q); own=[]
    if given!='??0%s@@QAE@XZ'%q: print('GIVEN NAME',a,given,q); own=[]
    nl[bool(f)]+=1
    al=re.findall(r'\b(?:0x)?(00[0-9a-fA-F]{6})\b',' '.join(rows.get(a,[''])[1:])); al=[x.lower() for x in al if x.lower()!=a]
    exp=[x for x in al if own and off(int(x,16)) and own[-1] in stores(body(int(x,16)))]
    fl=(F[n1].get('r'),F[n1].get('f')); nc[a in open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read()]+=1
    ok=fl==('COMPGEN','COMPGEN') and own and exp
    if not ok: bad+=1; print('CHECK',a,n1,fl,[hex(x)+rtti(x) for x in st],al[:4],exp)
print('checked',len(want),'bad',bad,'already in list',nc[True],'landed rows',nl[True])
