"""refs.py ADDR...: places in Fable.exe that hold the address as a dword, and E8/E9 sites that reach it"""
import sys,os,struct,re
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[(struct.unpack_from('<IIII',b,o+40*i+8)) for i in range(n)]
va=lambda f:next((0x400000+s[1]+f-s[3] for s in S if s[3]<=f<s[3]+s[2]),0)
s=S[0]; t=b[s[3]:s[3]+s[2]]; base=0x400000+s[1]; W={int(a,16):[] for a in sys.argv[1:]}
for m in re.finditer(b'[\xe8\xe9](?=(....))',t,re.S):
    x=base+m.start()+5+struct.unpack('<i',m.group(1))[0]
    if x in W: W[x].append(hex(base+m.start()))
for A in W: print('%08x'%A,'dword',[hex(va(m.start())) for m in re.finditer(re.escape(struct.pack('<I',A)),b,re.S)],'call/jmp',W[A])
