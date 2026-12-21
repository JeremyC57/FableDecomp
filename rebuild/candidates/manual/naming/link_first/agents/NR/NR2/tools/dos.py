import pickle,os,sys,struct,csv,re,bisect,collections
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0,'tools/decomp_pipeline')
import naming_status as N
I=pickle.load(open(S+'/gen1/idx_new/idx.pkl','rb'))
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n,=struct.unpack_from('<H',d,pe+6); oh,=struct.unpack_from('<H',d,pe+20)
sec=[]
for i in range(n):
    o=pe+24+oh+40*i; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); sec.append((0x400000+va,rs,rp))
def rd(a,k):
    for v,rs,rp in sec:
        if v<=a<v+rs: return d[rp+a-v:rp+a-v+k]
    return b''
u=lambda a: struct.unpack('<I',(rd(a,4)+b'\0'*4)[:4])[0]
selfs={}; own=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t'); selfs[p[0]]=p[1]; own[p[1]].add(p[0])
desc={}
for l in open('rebuild/oracles/descriptive_names.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t'); desc[p[0]]=p
def st(a): 
    h='%08x'%a; t=I['trk'].get(h,{})
    return '%s [%s%s]'%(selfs.get(h) or '-',t.get('status'),(';'+desc[h][2]) if h in desc else '')
def smap(a): return I['smap'].get('%08x'%a)
def calls(a,size):
    b=rd(a,size); r=[];i=0
    import capstone
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
    for x in md.disasm(b,a):
        if x.mnemonic in('call','jmp') and x.op_str.startswith('0x'):
            t=int(x.op_str,16)
            if not a<=t<a+size: r.append((x.mnemonic,t))
    return r
def dis(a,size):
    import capstone
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
    return '; '.join((x.mnemonic+' '+x.op_str).strip() for x in md.disasm(rd(a,size),a))
import json
J=json.load(open(S+'/census/out/trk/real.json'))
used=collections.defaultdict(set); selfown=collections.defaultdict(set)
for a,r in J.items():
    if r.get('self_leaf'): selfown[r['self_leaf']].add(a)
    for x in r.get('names') or []: used[x].add(a)
def sf(a): return J.get('%08x'%a,{}).get('self_leaf') or '-'
def st(a):
    h='%08x'%a; t=J.get(h,{})
    return '%s [%s%s%s]'%(sf(a),t.get('status'),':'+t['pdb_sets'] if t.get('pdb_sets') else '',(';'+desc[h][2][:140]) if h in desc else '')
# raw scan: every 56 8B F1 E8 (push esi; mov esi,ecx; call) deleting destructor -> callee
v0,rs0,rp0=sec[0]; TX=d[rp0:rp0+rs0]
GD=collections.defaultdict(list)
for m in re.finditer(rb'(?s)\x56\x8b\xf1\xe8(....)\xf6\x44\x24\x08\x01\x74',TX):
    a=v0+m.start(); GD[(a+8+struct.unpack('<i',m[1])[0])&0xffffffff].append(a)
IMMF=S+'/nr/NR2/w/imm.pkl'
if os.path.exists(IMMF): IMM=pickle.load(open(IMMF,'rb'))
else:
    import numpy as np
    IMM=collections.defaultdict(list)
    lo,hi=sec[1][0],sec[1][0]+sec[1][1]
    print('rdata %x %x'%(lo,hi))
    for k in range(4):
        b=TX[k:]; b=b[:len(b)//4*4]; ar=np.frombuffer(b,'<u4'); w=np.nonzero((ar>=lo)&(ar<hi))[0]
        for i in w.tolist(): IMM[int(ar[i])].append(v0+k+4*i)
    IMM=dict(IMM); pickle.dump(IMM,open(IMMF,'wb'))
