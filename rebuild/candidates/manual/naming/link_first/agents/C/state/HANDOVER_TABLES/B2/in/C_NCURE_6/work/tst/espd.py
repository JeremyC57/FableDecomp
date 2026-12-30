"""espd.py: depth of esp at every instruction of a function without a frame pointer; bytes that a called function takes off come from its name, for calls through a table from the pushes since the last call"""
import re
from capstone.x86 import *
def argb(u,t):
    import tg
    if u in('_free','_malloc','??2@YAPAXI@Z','??3@YAXPAX@Z','__ftol2','_memmove','__purecall','_puts'):return 0
    if u in tg.HAND and not isinstance(tg.HAND[u],str):return 4*tg.HAND[u][1]
    try:return tg.standin(u,t,set(),[])[1]-8
    except SystemExit:return None
def depths(I,und):
    names=list({y for z,y in I if z.mnemonic=='call' and y});T=und(names);A={u:argb(u,T.get(u,u)) for u in names}
    first=next((i for i,(z,_) in enumerate(I) if z.mnemonic=='call'),0)
    ix={z.address:i for i,(z,_) in enumerate(I)};D={0:0};todo=[(0,0,[])];bad=[]
    while todo:
        i,d,P=todo.pop()
        while i<len(I):
            z,y=I[i];n=d
            if z.mnemonic=='push':n=d+4;P=P if i<first and z.op_str in('ebx','esi','edi','ebp') else P+[4]
            elif z.mnemonic=='pop':n=d-4;P=P[:-1]
            elif z.mnemonic in('sub','add') and z.operands[0].type==X86_OP_REG and z.operands[0].reg==X86_REG_ESP:
                v=z.operands[1].imm;n=d+v if z.mnemonic=='sub' else d-v;P=P[:-(v//4)] if z.mnemonic=='add' else P+[4]*(v//4) if v<0x20 else []
            elif z.mnemonic=='call':
                a=A.get(y) if y else None
                if a is None:a=4*len(P)
                n=d-a;P=P[:len(P)-a//4] if a else P
                if y in('__alloca_probe','__chkstk'):n=d
            elif z.mnemonic.startswith('ret'):
                if d:bad.append(('ret',z.address,d))
                break
            def go(j):
                if j in D:
                    if D[j]!=n:bad.append((hex(I[j][0].address),D[j],n))
                    return False
                D[j]=n;return True
            if z.mnemonic[0]=='j':
                if z.operands[0].type==X86_OP_IMM:
                    t=ix.get(z.operands[0].imm)
                    if t is not None and go(t):todo.append((t,n,list(P)))
                if z.mnemonic=='jmp':break
            if not go(i+1):break
            i+=1;d=n
    return D,bad
