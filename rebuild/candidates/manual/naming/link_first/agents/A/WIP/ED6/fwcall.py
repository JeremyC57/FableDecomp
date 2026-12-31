"""fwcall.py NAMEPART.. : the FableWin.exe function(s) of that name: calls (names through thunks) and data loads, in order"""
import sys,os
exec(open(os.path.dirname(os.path.abspath(__file__))+'/pdbdata.py').read().replace('sys.argv[1]',"'fablewin'").replace('int(sys.argv[2],16)','0').replace('int(sys.argv[3]) if len(sys.argv)>3 else 200','0').split("if __name__")[0])
NM={}; 
for l in open(S+'/wt_ed2/ghidra_out/fablewin_pdb_names.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    try: NM.setdefault(int(q[0],16),q[1])
    except: pass
def th(v):
    q=sec(v)
    if q and q[2] and E[q[2]]==0xe9 and v not in NM: return v+5+struct.unpack_from('<i',E,q[2]+1)[0]
    return v
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; so_=sorted(NM)
import bisect
for part in sys.argv[1:]:
    for va in [v for v in so_ if part in NM[v]]:
        en=so_[bisect.bisect_right(so_,va)]; f=sec(va)[2]; print('##',NM[va],'%08x'%va,en-va)
        for i in md.disasm(E[f:f+min(en-va,6000)],va):
            if i.mnemonic=='call' and i.op_str.startswith('0x'): print('  call',NM.get(th(int(i.op_str,16)),i.op_str)[:110])
            else:
                for o in i.operands:
                    if o.type==CS_OP_MEM and o.mem.base==0 and (o.mem.disp&0xffffffff)>base:
                        print('  %s %s %s'%(i.mnemonic,i.op_str,names(o.mem.disp&0xffffffff)))
            if i.mnemonic.startswith('ret'): break
