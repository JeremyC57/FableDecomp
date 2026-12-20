# objsec.py OBJ [ADDR SYMBOL...] (CX1g): list external symbols with their section bytes/relocs; with SYMBOL ADDR pairs, compare the
# symbol's section bytes to retail at ADDR (relocation fields masked) and print the relocation names.
import sys, os
S=os.environ['S']; sys.path.insert(0,S+'/wt_cx1/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
sys.path.insert(0,S+'/wt_p2/tools/decomp_pipeline/libsig'); from coff_lib import CoffObject
data=open(sys.argv[1],'rb').read(); o=CoffObject(data) if hasattr(CoffObject,'__init__') else None
for cs in o.code_sections():
    names=[n for off,n,st in cs.symbols]
    print('SEC', cs.name, 'len', len(cs.data), 'comdat', cs.comdat, names)
    print('   relocs:', ', '.join('+%x:%s'%(r.offset,r.symbol) for r in cs.relocs))
    args=sys.argv[2:]
    for i in range(0,len(args),2):
        a,sym=int(args[i],16),args[i+1]
        if sym in names:
            b=bytearray(cs.data); r=pk_all.rd(a,len(b)); m=set()
            for x in cs.relocs: m.update(range(x.offset,x.offset+4))
            d=[j for j in range(len(b)) if j not in m and b[j]!=r[j]]
            print('   CMP %s v %08x: %d bytes, nonreloc diffs %d %s'%(sym,a,len(b),len(d),d[:12])); print('   new ',b.hex()); print('   ret ',r.hex())
