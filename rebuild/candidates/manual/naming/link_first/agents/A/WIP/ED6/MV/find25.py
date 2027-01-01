"""find25.py : the 25-byte form of ~CScriptGameResourceObjectMovieBase in .text of Fable.exe, call targets and the class table masked; then with the real targets named"""
import os,re,struct
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; vs,va,rs,ro=struct.unpack_from('<IIII',E,so+8); T=E[ro:ro+rs]; b=0x400000+va
n=0
for m in re.finditer(rb'(?s)\x56\x8b\xf1\x8d\x4e(.)\xe8(....)\xc7\x06(....)\x8b\xce\x5e\xe9(....)',T):
    a=b+m.start(); c=(a+11+struct.unpack('<i',m[2])[0])&0xffffffff; j=(a+25+struct.unpack('<i',m[4])[0])&0xffffffff; n+=1
    print('%08x lea +%x call %08x table %08x jmp %08x%s'%(a,m[1][0],c,struct.unpack('<I',m[3])[0],j,'   <<< THIS FORM' if m[1][0]==8 and c==0x6e7ab0 and j==0x99a430 else ''))
print('found',n); print('calls or jumps to 006e7ab0:',sum(1 for m in re.finditer(rb'(?s)[\xe8\xe9](?=(....))',T) if (b+m.start()+5+struct.unpack('<i',m[1])[0])&0xffffffff==0x6e7ab0), 'to 006e7b80:',sum(1 for m in re.finditer(rb'(?s)[\xe8\xe9](?=(....))',T) if (b+m.start()+5+struct.unpack('<i',m[1])[0])&0xffffffff==0x6e7b80))
