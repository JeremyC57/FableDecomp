# functions of an address range without any call, jump or word reference in Fable.exe, and the padding before each
import sys,struct
S=sys.argv[1]; lo,hi=int(sys.argv[2],16),int(sys.argv[3],16)
d=open(S+"/dl/game/Fable The Lost Chapters/Fable.exe","rb").read()
pe=struct.unpack_from("<I",d,0x3c)[0]; n=struct.unpack_from("<H",d,pe+6)[0]; o=pe+24+struct.unpack_from("<H",d,pe+20)[0]
secs=[struct.unpack_from("<8sIIII",d,o+40*i) for i in range(n)]
tx=secs[0]; base=0x400000+tx[2]; t=d[tx[4]:tx[4]+tx[3]]
import re
ref={}
for m in re.finditer(rb"[\xe8\xe9]",t):
    i=m.start()
    if i+5<=len(t):
        v=(base+i+5+struct.unpack_from("<i",t,i+1)[0])&0xffffffff
        if lo<=v<hi: ref[v]=ref.get(v,0)+1
words=set()
for v in range(lo,hi):
    if v%16==0 and d.find(struct.pack("<I",v))>=0: words.add(v)
for v in range(lo,hi,16):
    b=t[v-base-1]
    if b in(0x90,0xcc,0xc3) or t[v-base-3]==0xc2:
        print("%08x refs %d word %d prev %02x"%(v,ref.get(v,0),v in words,b))
