import struct,os,sys
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+so+40*i) for i in range(n)]
def rd(va):
    r=va-0x400000
    for nm,vs,rva,rs,ro in secs:
        if rva<=r<rva+rs: return struct.unpack_from('<I',d,ro+r-rva)[0]
for a in sys.argv[1:]:
    base,cnt=(a.split(':')+['1'])[:2]
    for i in range(int(cnt)): print('%08x[%d]=%08x'%(int(base,16)+4*i,i,rd(int(base,16)+4*i)))
