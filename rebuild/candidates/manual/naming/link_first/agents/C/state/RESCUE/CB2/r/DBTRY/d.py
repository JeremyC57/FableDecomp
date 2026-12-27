import sys,struct,re,os,capstone
S='/tmp/claude-0/s/912842151751/scratchpad/'; d=open(sys.argv[1],'rb').read(); A=int(sys.argv[2],16); n,=struct.unpack_from('<H',d,2); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
def nm(o):
    if d[o:o+4]==b'\0\0\0\0':
        p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
    return d[o:o+8].rstrip(b'\0').decode('latin1')
x=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); i=0
while i<ns:
    s=nm(st+18*i); v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
    if cl==2 and sec>0 and re.search(sys.argv[3],s):
        h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32); b=bytearray(d[rp:rp+sz]); e=bytearray(x[A-0x400000:A-0x400000+sz])
        for j in range(nr): o,=struct.unpack_from('<I',d,rr+10*j); b[o:o+4]=e[o:o+4]=b'\0'*4
        f=lambda q:[(k.address,k.mnemonic+' '+k.op_str) for k in m.disasm(bytes(q),A)]
        import difflib; p,q=f(e),f(b); 
        for l in difflib.unified_diff([y for _,y in p],[y for _,y in q],'retail','ours',n=2,lineterm=''): print(l)
        break
    i+=1+aux
