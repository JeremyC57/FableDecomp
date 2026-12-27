import sys,os
sys.argv=[sys.argv[0]]+sys.argv[1:]
src=open(os.path.dirname(os.path.abspath(__file__))+'/pushstr.py').read().split('\nfor a in')[0]
exec(src)
va=int(sys.argv[1],16)
for i in m.disasm(rd(va,int(sys.argv[2],16)),va):
    c=''
    for t in i.op_str.replace('[',' ').replace(']',' ').split():
        if t.startswith('0x') and int(t,16)>0x1200000:
            s=rd(int(t,16),70).split(b'\0')[0]; c=repr(s)[:80]
    print(hex(i.address),i.mnemonic,i.op_str,c)
