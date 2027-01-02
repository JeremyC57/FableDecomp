import sys,os,struct; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); out=open('w/SL1/callee.tsv','w')
for l in open(S+'/keep/ED6/M/lists/SLOT_NAMES.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]!='landed name is a made-up free function' or not p[3].startswith('??_E'): continue
    c=[];n=0
    for i in md.disasm(rd(int(p[0],16),200),int(p[0],16)):
        n=i.address+i.size-int(p[0],16)
        if i.mnemonic=='call' and i.op_str.startswith('0x'): z='%08x'%int(i.op_str,16); c.append(z+' '+sorted(BY.get(z,['-']))[0][:70])
        elif i.mnemonic=='call': c.append(i.op_str)
        if i.mnemonic=='ret': break
    print(p[0],p[3][4:44],n,c); out.write('\t'.join((p[0],p[3],str(n),';'.join(c),p[4]))+'\n')
