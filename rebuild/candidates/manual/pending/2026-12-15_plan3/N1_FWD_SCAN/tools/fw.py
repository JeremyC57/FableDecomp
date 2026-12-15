# fw.py <decorated>... : disassemble a FableWin.exe (debug) function by decorated name, from fablewin_obj_functions code_size; calls resolved
import sys,struct,capstone
D='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/pdb/debug tlc/FableWin.exe'
X=open(D,'rb').read(); pe=struct.unpack_from('<I',X,0x3C)[0]; ns=struct.unpack_from('<H',X,pe+6)[0]; osz=struct.unpack_from('<H',X,pe+20)[0]
base=struct.unpack_from('<I',X,pe+24+28)[0]; sh=pe+24+osz; secs=[]
for i in range(ns):
    o=sh+i*40; vs,va,rs,rp=struct.unpack_from('<IIII',X,o+8); secs.append((base+va,base+va+max(vs,rs),rp))
def rd(a,n):
    for s,e,rp in secs:
        if s<=a<e: return X[rp+a-s:rp+a-s+n]
    return b''
nm={}; procs={}
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_pdb_names.tsv',encoding='utf-8',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: nm.setdefault(int(p[0],16),p[1])
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_obj_functions.tsv',encoding='utf-8',errors='replace'):
    if l.startswith('#'): continue
    p=l.rstrip('\n').split('\t')
    if len(p)>=7: procs.setdefault(p[6] or p[5],[]).append((p[0],int(p[1]),int(p[2],16),int(p[3])))
def res(t,d=0):
    if t in nm: return nm[t]
    b=rd(t,5)
    if b[:1]==b'\xe9' and d<3: return res((t+5+struct.unpack('<i',b[1:5])[0])&0xffffffff,d+1)
    return '%08x'%t
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for q in sys.argv[1:]:
    for obj,idx,va,sz in procs.get(q,[]):
        print('## %s  %s #%d @%08x size %d'%(q,obj,idx,va,sz))
        for i in md.disasm(rd(va,sz),va):
            ex=''
            if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'): ex='   ; '+res(int(i.op_str,16))
            print('  %08x %-14s %s %s%s'%(i.address,i.bytes.hex(),i.mnemonic,i.op_str,ex))
    if q not in procs: print('## %s not a FableWin proc'%q)
