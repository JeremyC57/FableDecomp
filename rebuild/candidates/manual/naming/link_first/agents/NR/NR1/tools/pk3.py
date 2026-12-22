import re
from pk2 import *
def isG(v):
    if not 0x401000<=v<0x1210000:return False
    i=[(z.mnemonic,z.op_str) for z in body(v,60)[:4]]
    return len(i)==4 and i[0]==('push','esi') and i[1]==('mov','esi, ecx') and i[2][0]=='call' and i[3]==('test','byte ptr [esp + 8], 1')
N=['IsEqual','IsLess','IsKeyEqual','IsKeyLess']
def info(a):
    out=[]
    for s,x in dr[int(a,16)]:
        if s!='.rdata' or x%4 or not 0x12b1000<x<0x12b9000:continue
        k=next((k for k in range(1,6) if isG(u(x+4*k))),None);sl=None if k is None else 4-k
        out.append((x-4*sl if sl is not None else x,sl))
    return out
def kind(a):
    h=d[off(int(a,16)):off(int(a,16))+18].hex()
    if h.startswith('8b4c24048b54240833c03bca0f94c0'):return 'ptr=='
    if h.startswith('8b4424043b4424081bc0f7d8'):return 'ptr<'
    o=[(i.mnemonic,i.op_str) for i in body(int(a,16))]
    return ' ; '.join(m+' '+p for m,p in o[1:6]).replace('dword ptr ','')
if __name__=='__main__':
    c=collections.Counter()
    for a in R:
        i=info(a);sl={s for _,s in i};c[(tuple(sl),re.sub('0x[0-9a-f]+|\+ \d+','N',kind(a)) if 0 else kind(a)[:0])]+=1
        print(a,[('%08x'%v,s) for v,s in i],kind(a))
    print(c)
