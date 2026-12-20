import sys,struct,os,pickle
d=open(os.environ['FABLE_EXE'],'rb').read()
# map file offset -> va via sections
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(n):
    o=pe+24+so+40*i; vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8); secs.append((ro,rs,va))
def va(off):
    for ro,rs,v in secs:
        if ro<=off<ro+rs: return 0x400000+v+off-ro
for a in sys.argv[1:]:
    pat=struct.pack('<I',int(a,16)); i=d.find(pat); hits=[]
    while i>=0: hits.append('%08x'%va(i)); i=d.find(pat,i+1)
    print(a,hits[:8])
