import sys; sys.argv=['x','2e1c2e0','1','1','0']
exec(open('fw.py').read())
SY={}
for l in open(os.environ['W']+'/ghidra_out/fablewin_obj_functions.tsv',encoding='latin1'):
    c=l.rstrip('\n').split('\t')
    if len(c)>6:
        try: SY.setdefault(int(c[2],16),c[6])
        except ValueError: pass
def nm(a):
    for _ in range(4):
        if a in SY: return SY[a]
        x=rd(a,5)
        if x and x[0]==0xe9: a=a+5+struct.unpack_from('<i',x,1)[0]
        else: break
    return hex(a)
def calls(va,k):
    return [nm(int(i.op_str,16)) for i in md.disasm(rd(va,k),va) if i.mnemonic=='call' and i.op_str.startswith('0x')]
