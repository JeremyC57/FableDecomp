#!/usr/bin/env python3
"""pdbvt.py: every class table of the two debug builds that have their exe (FableWin.exe, ego_r.exe), slot by slot with the public names at
the slot's address. Writes work/pdbvt.pkl: {build: {table: [set of names per slot]}} and {build: set of all public names}."""
import os,sys,struct,pickle,collections
S=os.environ['S']; sys.path.insert(0,S+'/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import pdbdata
class Lite(pdbdata.Pdb):
    def _types(self): pass
    def _vars(self):
        dbi=self.stream(3); self.pub=collections.defaultdict(set)
        r=self.stream(struct.unpack_from("<iIIHHHHHH",dbi,0)[7]); o=0
        while o+4<=len(r):
            n,k=struct.unpack_from("<HH",r,o)
            if n<2: break
            if k==0x110E:
                t,off,seg=struct.unpack_from("<IIH",r,o+4); self.pub[(seg,off)].add(r[o+14:r.index(b"\0",o+14)].decode("latin-1"))
            o+=2+n
D=S+'/pdb/debug tlc/'; out={}; names={}
for b,p,e in (('FableWin','FableWin.pdb','FableWin.exe'),('Ego_r','Ego_r.pdb','ego_r.exe')):
    P=Lite(D+p); x=open(D+e,'rb').read(); h=struct.unpack_from("<I",x,0x3C)[0]; n=struct.unpack_from("<H",x,h+6)[0]; base=struct.unpack_from("<I",x,h+24+28)[0]
    secs=[struct.unpack_from("<8sIIIIIIHHI",x,h+24+struct.unpack_from("<H",x,h+20)[0]+40*i) for i in range(n)]
    def off(va):
        r=va-base
        for i,s in enumerate(secs):
            if s[2]<=r<s[2]+max(s[1],s[3]): return i+1,r-s[2],s
        return None
    def u32(va):
        q=off(va)
        return struct.unpack_from("<I",x,q[2][4]+q[1])[0] if q and q[1]+4<=q[2][3] else None
    def func(va):
        for _ in range(3):
            q=off(va)
            if not q or not q[2][9]&0x20: return None
            nm=P.pub.get(q[:2])
            if nm: return nm
            if x[q[2][4]+q[1]]==0xE9: va=(va+5+struct.unpack_from("<i",x,q[2][4]+q[1]+1)[0])&0xffffffff; continue
            return set()
        return set()
    vts={}
    for (seg,o),nm in P.pub.items():
        for t in nm:
            if t.startswith('??_7') and seg<=len(secs): vts[t]=base+secs[seg-1][2]+o
    starts=set(vts.values()); out[b]={}
    for t,va in vts.items():
        L=[]; k=0
        while k==0 or va+4*k not in starts:
            w=u32(va+4*k); f=func(w) if w else None
            if f is None: break
            L.append(f); k+=1
        out[b][t]=L
    names[b]={n for s in P.pub.values() for n in s}
    print(b,len(P.pub),'publics',len(vts),'tables',sum(map(len,out[b].values())),'slots; empty slots',sum(1 for v in out[b].values() for s in v if not s))
names['Ego_d']={l.split('\t')[-1].strip() if '\t' in l else l.strip() for l in open(S+'/wt_gen/ghidra_out/egod_carved_names.tsv',errors='replace')}
pickle.dump((out,names),open(S+'/research/RS2/work/pdbvt.pkl','wb'))
for b in out:
    v=out[b].get('??_7CCombatActionBase@@6B@'); print(b,len(v or [])); print([sorted(s)[:2] for s in (v or [])][:12])
