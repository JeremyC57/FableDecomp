"""memcheck.py KIT|INCLUDE_DIR : own data members of every class that a header of the kit's stage defines, read from the raw class records of Ego_r.pdb and FableWin.pdb, against the header's text.
MISSING = a member of the class itself (not of its base) whose name (or NAME_X ...) the header does not hold; NOREC = no class record in a PDB. Written after C_ACTION_10 (ScorpionTailPlunge without TargetPos)."""
import sys,re,glob,os,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; X=sys.argv[1]; X=X if os.path.isdir(X) else S+'codex_review/kits/%s/stage/rebuild/include'%X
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
def fields(rec,fl,mem,bases):
    if fl not in rec: return
    fb=rec[fl][1]; o=0
    while o<len(fb):
        lk=struct.unpack_from("<H",fb,o)[0]
        if lk==0x1511:
            attr,t=struct.unpack_from("<HI",fb,o+2); q=o+8
            if ((attr>>2)&7) in (4,6): q+=4
            n,q=cstr(fb,q)
        elif lk==0x150f: n,q=cstr(fb,o+8)
        elif lk==0x1400:
            bases.append(struct.unpack_from("<I",fb,o+4)[0]); off,q=numleaf(fb,o+8)
        elif lk==0x1409: q=o+8
        elif lk==0x150d: off,q=numleaf(fb,o+8); n,q=cstr(fb,q); mem.append((n,off))
        elif lk in (0x1510,0x150e): n,q=cstr(fb,o+8)
        elif lk==0x1404: fields(rec,struct.unpack_from("<I",fb,o+4)[0],mem,bases); q=o+8
        else: mem.append(('?leaf%x'%lk,0)); return
        o=pad(fb,q)
want={}
for f in sorted(glob.glob(X+'/**/*.h',recursive=True)):
    t=open(f,errors='replace').read()
    for c in dict.fromkeys(re.findall(r'^\s*(?:class|struct)\s+(\w+)\b[^;{]*\{',t,re.M)): want[c]=t
bad=0; R={}
for pdb in ('Ego_r','FableWin'):
    rec=load(S+'research/tpi/%s.tpi'%pdb); nm={}
    for ti,(k,b) in rec.items():
        if k in (0x1504,0x1505):
            cnt,prop,fl=struct.unpack_from("<HHI",b,0); sz,p=numleaf(b,16); n,p=cstr(b,p); nm[ti]=(n,sz)
            if n in want and not prop&0x80 and (pdb,n) not in R:
                m=[]; bs=[]; fields(rec,fl,m,bs); R[pdb,n]=(sz,m,bs)
    for (p,n),v in list(R.items()):
        if p==pdb: R[p,n]=(v[0],v[1],[next((x for x in [nm.get(i)] if x),('?',0)) for i in v[2]])
for c,t in want.items():
    s=','.join(dict.fromkeys(re.findall(r'sizeof\((?:\w+::)*%s\)\s*==\s*(\w+)'%c,t))) or '-'
    for pdb in ('Ego_r','FableWin'):
        if (pdb,c) not in R: print('NOREC',c,pdb); continue
        sz,m,bs=R[pdb,c]; miss=[x for x in m if not re.search(r'\b%s(_\w+)?\b'%re.escape(x[0]),t)]; bad+=bool(miss)
        print('MISSING' if miss else 'ok',c,pdb,'size',hex(sz),'bases',[b[0] for b in bs],'own',[x[0] for x in m][:12],'header sizeof',s,'missing',miss)
print('classes',len(want),'records with a missing member',bad)
