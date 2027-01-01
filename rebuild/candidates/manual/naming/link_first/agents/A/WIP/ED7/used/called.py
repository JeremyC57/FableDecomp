"""called.py ADDR.. : who calls, jumps to or holds the address in Fable.exe (direct call/jmp in .text, the address as a word anywhere), and the bytes before it"""
import sys,os,struct,re; A=[int(x,16) for x in sys.argv[1:]]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
q=struct.unpack_from('<I',EXE,0x3c)[0]; ns,oh=struct.unpack_from('<H',EXE,q+6)[0],struct.unpack_from('<H',EXE,q+20)[0]; SE=[]
for i in range(ns): h=q+24+oh+40*i; vs,va,rs,rp=struct.unpack_from('<4I',EXE,h+8); SE.append((EXE[h:h+8].rstrip(b'\0').decode(),0x400000+va,EXE[rp:rp+rs]))
n,B,D=next(x for x in SE if x[0]=='.text'); R={a:[] for a in A}
for m in re.finditer(rb'[\xe8\xe9]',D):
    i=m.start()
    if i+5<=len(D):
        t=B+i+5+struct.unpack_from('<i',D,i+1)[0]
        if t in R: R[t].append(('call' if D[i]==0xe8 else 'jmp',B+i))
for a in A:
    for n,b,d in SE:
        p=struct.pack('<I',a); i=d.find(p)
        while i>=0: R[a].append(('word '+n,b+i)); i=d.find(p,i+1)
for a in A: print('%08x'%a,len(R[a]),[(k,'%08x'%x) for k,x in R[a][:6]],'before',D[a-B-4:a-B].hex(),'body',D[a-B:a-B+12].hex())
