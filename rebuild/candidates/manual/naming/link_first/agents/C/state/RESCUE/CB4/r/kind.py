"""kind.py ROW...: the row's own function in q/ROW.h.obj and q/ROW.n.obj: storage class, COMDAT selection, length"""
import sys,struct,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
def load(p):
    d=open(p,'rb').read(); ns,=struct.unpack_from('<H',d,2); so,n=struct.unpack_from('<II',d,8); st=so+18*n; sel={}; out={}; i=0; secs={}
    for k in range(ns):
        o=20+40*k; secs[k+1]=(struct.unpack_from('<I',d,o+16)[0],struct.unpack_from('<I',d,o+36)[0])
    while i<n:
        o=so+18*i; nm=d[o:o+8]; nm=d[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0')
        v,sec,ty,sc,na=struct.unpack_from('<IhHBB',d,o+8)
        if sc==3 and na and v==0 and sec>0 and sec not in sel: sel[sec]=d[o+18+14]
        elif sec>0 and sc==2: out[nm.decode()]=(sel.get(sec,0),secs[sec][0])
        i+=1+na
    return out
if __name__=='__main__':
    leaf=dict(l.strip().split('=',1) for l in open(L+f'in/{sys.argv[1]}/names.txt'))
    for r in sys.argv[2:] or sorted(leaf):
        try: a=load(L+f'q/{r}.h.obj'); b=load(L+f'q/{r}.n.obj')
        except Exception as e: print(r,'?',e); continue
        s=leaf[r]; print(r,a.get(s),b.get(s),'' if a.get(s)==b.get(s) else '<<',s)
