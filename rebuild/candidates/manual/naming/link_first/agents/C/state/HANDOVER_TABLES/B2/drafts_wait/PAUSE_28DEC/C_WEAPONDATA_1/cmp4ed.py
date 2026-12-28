import sys,os; L='$S/lanes/CD2/'; sys.path[:0]=[L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/coordinator',L+'x5']
import decl_check as DC,fn,capstone
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); a=0x5bf4ed
for p in sys.argv[1:]:
    s,y=DC.read(p)
    for k,i in DC._key(s).items():
        if '?OnItemReturnedToInventory@CTCInventoryBase' in str(k[2]):
            b=bytearray(s[i]['raw']); m=bytearray(fn.rd(a,105)); R=[o for o,_,_ in s[i]['rel']]; q=bytearray(b)
            for o in R: q[o:o+4]=bytes(4); m[o:o+4]=bytes(4)
            print(os.path.basename(p),len(b),'EQUAL' if q==m else 'DIFF',[y[j]['name'][:60] for o,j,_ in s[i]['rel']])
            if q!=m and '-v' in os.environ.get('V',''):
                x=[f'{z.mnemonic} {z.op_str}' for z in c.disasm(bytes(b),0)]; print('  '+'\n  '.join(x))
    print('  others',[ (str(k[2])[:50],s[i]['size']) for k,i in DC._key(s).items() if k[1].startswith('.text') and '?OnItemReturnedToInventory@CTCInventoryBase' not in str(k[2])][:12])
