"""members.py : the members each Transfer function of C_USED_4 handles, read from the code of Fable.exe: order, offset and kind (B bool, L long, F float, D definition string, E enum, V vector<long>)"""
import sys; sys.argv=['x','x','x']; import capstone; from lib7 import rd
N={'006773f0':232,'006bc290':184,'0074c5f0':218,'0077ce00':445,'007b1f10':1016,'007b5740':124,'007b7d20':184,'007d0070':125,'007d0a40':1159,'007e81b0':69}
IN={0x403eb0:'B',0x40fe60:'L',0x40efb0:'F',0x44fc00:'D',0x40fef0:'E',0x466aa7:'V'}
def table(a):
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); at=int(a,16); M=[]; off=None; reg={}
    for i in md.disasm(rd(at,N[a]),at):
        p=i.op_str
        if i.mnemonic=='lea' and '[edi + ' in p or i.mnemonic=='add' and p.startswith('edi, 0x'): off=int(p.split('0x')[-1].rstrip(']'),16)
        elif i.mnemonic=='lea' and '[ebx' in p: print('??',p)
        elif i.mnemonic=='call':
            t=int(p,16) if p.startswith('0x') else 0
            if t==0x404500: M.append([off,None])
            elif t in IN: M[-1][1]=IN[t]
    return M
if __name__=='__main__':
    for a in N: m=table(a); print(a,len(m),' '.join('%s%x'%(k,o or -1) for o,k in m))
