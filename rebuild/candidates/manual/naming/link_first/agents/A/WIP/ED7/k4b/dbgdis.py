"""dis.py ADDR SIZE L1 L2 : the debug body's code with source lines"""
import sys,os; a=sys.argv[:]; sys.argv=a[:3]; import io,contextlib
g={}; 
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.path.dirname(os.path.abspath(__file__))+'/calls.py').read(),g)
L=g['L']; A=g['A']; i=0; cur=None; lo,hi=int(a[3]),int(a[4])
for x in g['md'].disasm(g['at'](A,g['n']),A):
    while i<len(L) and L[i][0]<=x.address: cur=L[i][1]; i+=1
    if cur and lo<=cur<=hi:
        t=x.op_str
        if x.mnemonic=='call' and t.startswith('0x'):
            v=int(t,16); b=g['at'](v,5)
            if v not in g['N'] and b[:1]==b'\xe9': v=v+5+g['struct'].unpack('<i',b[1:])[0]
            t=g['N'].get(v,(t,))[0][:90]
        print(cur,x.mnemonic,t)
