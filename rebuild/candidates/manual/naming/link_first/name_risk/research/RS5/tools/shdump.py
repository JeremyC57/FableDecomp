from xref import *
import capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def size(v):
    i=bisect.bisect_right(starts,v); return (starts[i] if i<len(starts) else v+64)-v
def calls(a,n=None):
    v=int(a,16); out=[]
    for i in md.disasm(pe.read(v,min(size(v),n or 4000)),v):
        if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if not (v<=t<v+size(v)): out.append('%08x'%t)
        if i.mnemonic=='mov' and '], 0x' in i.op_str:
            m=re.search(r', 0x([0-9a-f]{7})$',i.op_str)
            if m and int(m.group(1),16) in STO: out.append('vt:0'+m.group(1))
    return out
def dis(a,n=200):
    v=int(a,16); return ['%x %s %s'%(i.address-v,i.mnemonic,i.op_str) for i in md.disasm(pe.read(v,min(size(v),n)),v)]
if __name__=='__main__':
    SH=tsv(ME+'/SHARED.tsv')
    for r in SH:
        if len(sys.argv)>1 and not re.search(sys.argv[1],r[0]): continue
        print('##',r[0],r[1],r[2])
        for a in r[3].split():
            C,T=xr(a)
            print('  ',a,who(a).split(':')[0],'HOT' if a in HOT else '','sz%d'%size(int(a,16)),'| tables',' '.join('%08x[%d]=%s'%(t,k,tname(t)[4:60]) if t else '%08x'%s for s,t,k in T[:4]),'| from',' '.join(c+':'+selfn.get(c,'?')[:46] for c,op in C[:3]),'(%d)'%len(C),'| calls',' '.join(x+'='+selfn.get(x,'?')[:40] if ':' not in x else x+'='+tname(int(x[3:],16))[4:40] for x in calls(a)[:3]))
