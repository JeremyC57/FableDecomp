import sys,csv,glob,os
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit')
import capstone,struct
K=sys.argv[1]; S=os.environ['S']
exe=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]; n=struct.unpack_from('<H',exe,pe+6)[0]; o=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',exe,o+40*i) for i in range(n)]
def rd(va,l):
    r=va-0x400000
    for nm,vs,rv,rs,rp in secs:
        if rv<=r<rv+max(vs,rs): return exe[rp+r-rv:rp+r-rv+l]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
import home_change
for r in csv.DictReader(open(K+'/NEW_ROWS.tsv'),delimiter='\t'):
    a=int(r['address'],16); l=int(r['length']); b=bytes.fromhex(r['bytes'].replace(' ',''))
    f=rd(a,l); ob=S+'/oc/%08x.obj'%a
    print(r['address'],l,'column==Fable.exe',b==f and len(b)==l,'before',rd(a-2,2).hex(),'after',rd(a+l,3).hex(), 'obj',os.path.exists(ob))
    for i in md.disasm(f,a): print('     %08x %s %s'%(i.address,i.mnemonic,i.op_str))
