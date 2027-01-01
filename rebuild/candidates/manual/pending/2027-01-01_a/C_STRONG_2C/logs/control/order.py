"""order.py OBJ.. : every function of the object in its section order: storage class, COMDAT selection, address in Fable.exe of that function, equal or how many bytes differ (addresses left out)"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
AD=[('','??0PKCFileManager@',0xc1ada0),('','??0?$PKCQueue@',0xc1b1d0),('','??0?$CMapNodeAllocator@',0xc1b310),('','?GetMailbox',0xc1ae00),('PKCDefaultFileManager@','GetUnitSize',0xc19f90),('','ReleaseFileObject',0xc19fa0),('','GetFileSize@PKC',0xc1a070),('','QueueRead',0xc1a110),('','??1PKCDefaultFile',0xc1a230),('','CloseFile',0xc1a370),('','?OpenFile@PKC',0xc1a510),('','?ReleaseFile@',0xc1a870),('','AsyncRead',0xc1a9c0),('','?Open@PKCDefault',0xc1abb0),('','ThreadProc',0xc1ac30),('','??0PKCDefaultFile',0xc1ac40),
('','??1?$PKCMailbox',0xc1adb0),('','??0PKCTRRedblackMap@',0xc1ae20),('','??0?$PKCTRRedblackMap@',0xc1ae20),('','??0?$IMapNodeAllocator',0xc1ae10),('','??0?$PKCTRRedblackMapT',0xc1ae20),('','?Find@',0xc1ae50),('','??1?$PKCStaticQueue',0xc1aea0),('','?Push@',0xc1aec0),('','GetCount@?$PKCStaticQueue',0xc1afb0),('','IsFull@?$PKCStaticQueue',0xc1afc0),('','??0?$PKCMailbox',0xc1afd0),('','?Receive@',0xc1b030),('','?Send@',0xc1b130),
('','?Release@CMap',0xc1b1e0),('','?Release@?$CMap',0xc1b1e0),('','?Release@?$IMap',0xc1b1e0),('','RotateLeft',0xc1b200),('','RotateRight',0xc1b250),('','??1CRequestQueue',0xc1b2a0),('','?Free@',0xc1b320),('','?Allocate@',0xc1b330),('','??0?$PKCStaticQueue',0xc1b340),('','?Pop@?$PKCStaticQueue',0xc1b370),('','OldestIndex',0xc1b460),('','InsertFixup',0xc1b470),('','DeleteFixup',0xc1b560),('','??_GPKCDefaultFile',0xc1b6b0),('','??_EPKCDefaultFile',0xc1b6b0),('','??0CRequestQueue',0xc1b6d0),('','?Insert@',0xc1b720),('','?Remove@',0xc1b7d0),('','??1PKCFileManager',0xc19f60),('','??_GPKCFileManager',0xc19f70)]
for p in A:
    Y,sec=parse(p); print('##',p); last=0
    for s in sorted(sec):
        if not sec[s][0].startswith('.text'): continue
        n=[(x,v,c) for x,v,ss,c,i in Y if ss==s and v==0 and c in(2,3) and not x.startswith('.')]
        if not n: continue
        x=n[0][0]; b=bytearray(sec[s][1]); va=next((a for q,k,a in AD if k in x and q in x),0); d='?'
        if va:
            y=bytearray(rd(va,len(b)))
            for o,t,_ in sec[s][2]: b[o:o+4]=b'\0'*4; y[o:o+4]=b'\0'*4
            k=sum(i!=j for i,j in zip(b,y)); d='equal' if not k else '%d bytes differ'%k
        print('%3d sel %-4s %4d %08x %-5s %-16s %s'%(s,sec[s][3],len(b),va,'' if not va else ('up' if va>last else 'DOWN'),d,x[:60])); last=va or last
