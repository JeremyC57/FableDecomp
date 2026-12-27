import sys,struct
d=open(sys.argv[1],'rb').read()
pe=struct.unpack_from('<I',d,60)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<4I',d,o+40*i+8) for i in range(n)]
def rd(v,k):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs: return d[rp+v-va-0x400000:][:k]
FN=set()
for l in open('rebuild/manifest/functions.tsv'):
    for x in l.split('\t')[:4]:
        x=x.lower().replace('0x','').zfill(8)
        if len(x)==8: FN.add(x)
import re
for l in open(sys.argv[2]):
    p=l.rstrip('\n').split('\t'); m=re.match(r'(?:0x)?([0-9a-f]{8})$',p[0])
    if not m: print('HEAD',p); continue
    t=int(m.group(1),16); nums=[int(x) for x in p[1:] if x.isdigit()]
    for k in nums[:2]:
        w='%08x'%struct.unpack('<I',rd(t+4*k,4))[0]; w0='%08x'%struct.unpack('<I',rd(t+4*(k-1),4))[0]
        print(p[0],k,'last',w0,w0 in FN,'| next',w,w in FN,rd(t+4*k,14))
