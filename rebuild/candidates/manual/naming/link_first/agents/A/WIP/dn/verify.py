# second proof for body matches: named callees and text constants of both versions
import csv,sys,struct,re,collections
import capstone
S,pre=sys.argv[1:3]
class PE:
    def __init__(s,p):
        s.d=open(p,'rb').read(); d=s.d; e=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,e+6)[0]; o=struct.unpack_from('<H',d,e+20)[0]
        s.b=struct.unpack_from('<I',d,e+52)[0]; s.s=[struct.unpack_from('<IIII',d,e+24+o+40*i+8) for i in range(n)]
    def rd(s,va,n):
        r=va-s.b
        for vs,v,rs,ro in s.s:
            if v<=r<v+min(rs,max(vs,rs)): return s.d[ro+r-v:ro+min(r-v+n,rs)]
        return b''
F=PE(S+'/dl/game/Fable The Lost Chapters/Fable.exe'); E=PE(S+'/pdb/debug tlc/ego_r.exe')
nm={}; st={}
for r in csv.DictReader(open(S+'/prog_now/NAMES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    try: a=int(r['address'],16)
    except ValueError: continue
    nm[a]=r['symbol']; st[a]=r['status']
en=collections.defaultdict(set); ea={}
for r in csv.reader(open('ghidra_out/egor_obj_functions.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    if len(r)>6 and re.fullmatch('(0x)?[0-9a-fA-F]{6,8}',r[2]): en[int(r[2],16)].add(r[6]); ea[r[6]]=(int(r[2],16),int(r[3]))
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def base(k):
    m=re.match(r'(\?\?[0-9A-Z_]|\?\w+)@?((?:\w+@)*)',k); return k.split('@@')[0]
def text(P,v):
    b=P.rd(v,80); z=b.split(b'\0')[0]
    if len(z)>=3 and all(32<=c<127 for c in z): return z.decode()
    w=b[::2].split(b'\0')[0]
    if len(w)>=3 and all(32<=c<127 for c in w) and not any(b[1:2*len(w):2]): return 'L'+w.decode()
def info(P,a,n):
    c=[];t=set();f=set()
    for i in md.disasm(P.rd(a,n),a):
        if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'):
            v=int(i.op_str,16)
            if not a<=v<a+n: c.append(v)
        elif i.mnemonic in('push','mov'):
            m=re.search(r'(?:^|, )(0x[0-9a-f]{7,8})$',i.op_str)
            if m:
                x=text(P,int(m.group(1),16)); 
                if x: t.add(x)
        for m in re.findall(r'\[e(?!sp|bp)\w\w \+ (0x[0-9a-f]+|\d+)\]',i.op_str): f.add(int(m,0))
    return c,t,f
import bisect
starts=sorted(nm)
print('address\tours\tpdb_name\tlikeness\tcallees_same\tcallees_other\ttexts_same\ttexts_only_retail\tmember_offsets_same\tverdict')
for r in csv.DictReader(open(f'{S}/oc/dn/BODY_{pre}.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    a=int(r['address'],16); k=r['pdb_name']
    if k not in ea: continue
    j=bisect.bisect_right(starts,a); n=min(starts[j]-a,8000) if j<len(starts) else 64
    fb=F.rd(a,n).rstrip(b'\xcc'); c1,t1,f1=info(F,a,len(fb)); c2,t2,f2=info(E,*ea[k])
    e2=set(base(x) for v in c2 for x in en.get(v,())); same=set();oth=set()
    for v in c1:
        if v in nm and st[v].startswith('agree_pdb'):
            (same if base(nm[v]) in e2 else oth).add(base(nm[v]))
    L=float(r['likeness']); ts=t1&t2
    big=[x for x in f1&f2 if x>=0x10]
    v='proof' if L>=.75 and (ts or len(same)>=2 or (same and L>=.85)) and len(oth)<=len(same)+len(ts) else 'lead'
    print('\t'.join([r['address'],r['ours'],k,r['likeness'],' '.join(sorted(same))[:200],' '.join(sorted(oth))[:200],' | '.join(sorted(ts))[:120],' | '.join(sorted(t1-t2))[:80],'%d/%d'%(len(f1&f2),len(f1|f2)),v]))
