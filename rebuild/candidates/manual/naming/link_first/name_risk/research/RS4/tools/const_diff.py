# const_diff.py: used copies whose instructions are those of Fable.exe one by one but with another constant (member offset, vtable slot, size).
# RS4 rated 0x00917050, 0x009170B0, 0x009652C0 "same": the emulator had reached 2 of 13 blocks. This comparison needs no run and finds them.
# Needs S (scratchpad with lanes/LK2/lp4/obj/<row>.obj, dl/game, research/RS4/COPIES_CAUSES.tsv) and python3 with capstone. Result: $S/pd/offs.tsv.
# Read each hit: a swap of two stores is harmless; a wrong start of a member can be right when the callee adds the rest (0x00A5E9C0).
# copies whose instructions are retail's one by one, but with another constant (member offset, size, immediate)
import sys,os,csv,struct,glob,re,collections
from multiprocessing import Pool
import capstone, capstone.x86 as X
S=os.environ['S']; EXE=S+'/dl/game/Fable The Lost Chapters/Fable.exe'; csv.field_size_limit(1<<30)
d=open(EXE,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,so+40*i+8) for i in range(n)]
def ret(a,k):
    a-=0x400000
    for vs,va,rs,ro in SEC:
        if va<=a<va+max(vs,rs): return d[ro+a-va:ro+a-va+k]
    return b''
def load(p):
    o=open(p,'rb').read(); ns=struct.unpack_from('<H',o,2)[0]; ps,nn=struct.unpack_from('<II',o,8); st=ps+18*nn; out={}
    sec=[]
    for i in range(ns):
        b=20+struct.unpack_from('<H',o,16)[0]+40*i; sz,ro,rl,_,nr=struct.unpack_from('<IIIIH',o,b+16); ch=struct.unpack_from('<I',o,b+36)[0]; sec.append((sz,ro,rl,nr,ch))
    i=0;syms=[]
    while i<nn:
        r=o[ps+18*i:ps+18*i+18]; nm=r[:8]
        if nm[:4]==b'\0\0\0\0': q=struct.unpack('<I',nm[4:])[0]+st; nm=o[q:o.index(b'\0',q)]
        else: nm=nm.rstrip(b'\0')
        v,s,ty,sc,ax=struct.unpack('<IhHBB',r[8:]); syms.append((nm.decode('latin1'),v,s,ty,sc)); i+=1+ax
    for nm,v,s,ty,sc in syms:
        if s>0 and ty==0x20 and sc in(2,3):
            sz,ro,rl,nr,ch=sec[s-1]; ends=[w for m,w,t,y,c in syms if t==s and w>v and y==0x20]; e=min(ends) if ends else sz
            rel={struct.unpack_from('<I',o,rl+10*j)[0]-v for j in range(nr)}
            out[nm]=(o[ro+v:ro+e],rel)
    return out
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def dis(b): return list(md.disasm(b,0))
def cmpf(cb,rel,home):
    A=dis(cb); 
    while A and A[-1].mnemonic in('nop','int3'): A.pop()
    if not A: return None
    hb=ret(home,len(cb)+64); B=dis(hb)[:len(A)]
    if len(A)!=len(B): return None
    diffs=[]
    for x,y in zip(A,B):
        if x.mnemonic!=y.mnemonic or len(x.operands)!=len(y.operands): return None
        if X.X86_GRP_JUMP in x.groups or X.X86_GRP_CALL in x.groups and x.operands and x.operands[0].type==X.X86_OP_IMM: continue
        hasrel=any(x.address<=r<x.address+x.size for r in rel)
        for p,q in zip(x.operands,y.operands):
            if p.type!=q.type: return None
            if p.type==X.X86_OP_REG:
                if p.reg!=q.reg: return None
            elif p.type==X.X86_OP_IMM:
                if p.imm!=q.imm and not hasrel: diffs.append((x.address,'%s %s'%(x.mnemonic,x.op_str),'%s %s'%(y.mnemonic,y.op_str)))
            else:
                if (p.mem.base,p.mem.index,p.mem.scale)!=(q.mem.base,q.mem.index,q.mem.scale): return None
                if p.mem.disp!=q.mem.disp and not hasrel: diffs.append((x.address,'%s %s'%(x.mnemonic,x.op_str),'%s %s'%(y.mnemonic,y.op_str)))
    return diffs
def job(a):
    row,items=a; p=[q for q in (S+'/lanes/LK2/lp4/obj/%s.obj'%row,) if os.path.exists(q)] or glob.glob(S+'/lanes/LK2/lp4/obj/*%s*.obj'%row)
    if not p: return [(row,None,'noobj',None,None,None)]
    try: f=load(p[0])
    except Exception as e: return [(row,None,'err '+str(e)[:40],None,None,None)]
    out=[]
    for sym,home,beh,used in items:
        if sym not in f: out.append((row,sym,'nosym',beh,used,home)); continue
        r=cmpf(f[sym][0],f[sym][1],int(home,16)); out.append((row,sym,'shape' if r is None else ('const' if r else 'equal'),beh,used,home,r))
    return out
if __name__=='__main__':
    by=collections.defaultdict(list)
    for x in csv.DictReader(open(S+'/research/RS4/COPIES_CAUSES.tsv'),delimiter='\t',quoting=3):
        if re.fullmatch('[0-9a-f]{8}',x['retail_address']): by[x['row_with_the_copy']].append((x['function'],x['retail_address'],x['behaviour'],x['used_in_the_object']))
    with Pool(2) as P: R=[y for z in P.imap_unordered(job,by.items(),chunksize=20) for y in z]
    print(collections.Counter(r[2] for r in R)); C=[r for r in R if r[2]=='const']
    print(collections.Counter((r[3],r[4]) for r in C))
    with open(S+'/pd/offs.tsv','w') as f:
        for r in sorted(C,key=lambda r:(r[4]=='no',r[1])): f.write('\t'.join([r[5],r[0],r[3],r[4],r[1],' | '.join('+%x copy: %s  retail: %s'%t for t in r[6][:6])])+'\n')
