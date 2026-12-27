# need.py : for every class of sw/ais_hdr.txt : base chain, own slots (Fable.exe's table against its base's), the name of each at HEAD, and the PDB's declaration (access, text)
import re,sys,struct,subprocess,collections,json
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_cb2_h/'
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
from tpi import numleaf,cstr
def load(path):
    d=open(path,"rb").read(); hs=struct.unpack_from("<I",d,4)[0]; ti=struct.unpack_from("<I",d,8)[0]; o=hs; rec={}
    while o<len(d)-4:
        ln,k=struct.unpack_from("<HH",d,o); rec[ti]=(k,d[o+4:o+2+ln]); o+=ln+2; ti+=1
    return rec
def pad(b,o):
    while o<len(b) and b[o]>=0xf0: o+=b[o]&0xf
    return o
tab=collections.defaultdict(dict); va={}
for l in open(L+'tt/rttivt.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class': continue
    tab[q[0]][int(q[2])]=q[3]; va[q[0]]=q[1]
nm={}
for l in open(W+'rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: nm.setdefault(q[0].lower().replace('0x',''),q[1])
rec=load(S+'research/tpi/FableWin.tpi'); name={}; cls={}
for ti,(k,b) in rec.items():
    if k in (0x1504,0x1505):
        cnt,prop,fl=struct.unpack_from("<HHI",b,0); sz,p=numleaf(b,16); n,p=cstr(b,p); name[ti]=n
        if not prop&0x80: cls.setdefault(n,(fl,sz))
def meth(c):
    fl,sz=cls[c]; fb=rec[fl][1]; o=0; out=[]; base=[]; mem=[]
    while o<len(fb):
        lk=struct.unpack_from("<H",fb,o)[0]
        if lk==0x1511:
            at,t=struct.unpack_from("<HI",fb,o+2); q=o+8
            if ((at>>2)&7) in (4,6): q+=4
            n,q=cstr(fb,q); n!='__vecDelDtor' and out.append((n,at&3,(at>>2)&7,(at>>8)&1))
        elif lk==0x150f:
            c_,ml=struct.unpack_from("<HI",fb,o+2); n,q=cstr(fb,o+8); mb=rec[ml][1]; z=0
            while z+8<=len(mb):
                at,_,ty=struct.unpack_from("<HHI",mb,z); z+=8
                if ((at>>2)&7) in (4,6): z+=4
                n!='__vecDelDtor' and out.append((n,at&3,(at>>2)&7,(at>>8)&1))
        elif lk==0x1400: base.append(name.get(struct.unpack_from("<I",fb,o+4)[0])); _,q=numleaf(fb,o+8)
        elif lk==0x1409: q=o+8
        elif lk==0x150d: _,q=numleaf(fb,o+8); n,q=cstr(fb,q); mem.append(n)
        elif lk in (0x1510,0x150e): n,q=cstr(fb,o+8)
        else: out.append(('?leaf%x'%lk,0,0,0)); break
        o=pad(fb,q)
    return base,out,mem
if __name__=='__main__':
    pn=collections.defaultdict(list)
    for f in ('FableWin','Ego_r'):
        for l in open(S+'research/pdbnames/%s.txt'%f,errors='replace'):
            for m in re.finditer(r'\?(\w+)@(CAIStateGroup\w+)@@[A-Z]\S*',l):
                if m.group(0) not in pn[m.group(2),m.group(1)]: pn[m.group(2),m.group(1)].append(m.group(0))
    res={}
    for l in open(L+'sw/ais_hdr.txt'):
        h,n,c=l.split()
        if c not in cls or c not in tab: print('NO RECORD OR TABLE',c,c in cls,c in tab); continue
        base,ms,mem=meth(c); b=base[0]; bt=tab.get(b,{}); own={s:a for s,a in tab[c].items() if bt.get(s)!=a}
        virt=[m for m in ms if m[2] in (1,4,5,6)]
        res[c]=dict(hdr=h=='H',base=b,slots=len(tab[c]),va=va[c],own={s:(a,nm.get(a,'?')) for s,a in sorted(own.items())},virt=virt,mem=mem,names={m[0]:pn.get((c,m[0]),[]) for m in virt})
    json.dump(res,open(L+'r/AIS/need.json','w'),indent=0)
    print(len(res)); print(collections.Counter(r['base'] for r in res.values()).most_common())
    bad=0
    for c,r in res.items():
        o=[x for s,x in r['own'].items() if s]; w=[m for m in r['virt'] if not m[0].startswith('~')]
        if len(o)!=len(w):
            bad+=1
            if bad<12: print(c,'own slots',len(o),'PDB virtuals',len(w),[(s,x[1][:60]) for s,x in r['own'].items() if s],[m[0] for m in w])
    print('count differs',bad)
