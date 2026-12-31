"""fwdis.py NAMEPART [from to] : plain disassembly of a FableWin.exe function with call names and data names"""
import sys,os
a_=sys.argv[1:]; sys.argv=['x','zzz_none']
exec(open(os.path.dirname(os.path.abspath(__file__))+'/fwcall.py').read())
va=[v for v in so_ if a_[0] in NM[v]][0]; en=so_[bisect.bisect_right(so_,va)]; f=sec(va)[2]; k=0; lo,hi=(int(a_[1]),int(a_[2])) if len(a_)>2 else (0,9999)
for i in md.disasm(E[f:f+min(en-va,6000)],va):
    x=''
    if i.mnemonic=='call' and i.op_str.startswith('0x'): x=NM.get(th(int(i.op_str,16)),'')[:90]
    else:
        for o in i.operands:
            if o.type==CS_OP_MEM and o.mem.base==0 and (o.mem.disp&0xffffffff)>base:
                q=sec(o.mem.disp&0xffffffff); r=E[q[2]:q[2]+8] if q and q[2] else b''; x='%s f=%s'%(names(o.mem.disp&0xffffffff),struct.unpack('<f',r[:4])[0] if len(r)==8 else '')
    if lo<=k<=hi: print(k,i.mnemonic,i.op_str,x)
    k+=1
