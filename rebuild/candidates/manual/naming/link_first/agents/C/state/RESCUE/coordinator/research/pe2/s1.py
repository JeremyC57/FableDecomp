import os,struct
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
print(rd(0x12B1D14,90).split(b'\0')[0])
for t in (0x12b2920,0x12b29b0,0x12b4670,0x12b46b8): print(hex(t),[hex(x) for x in struct.unpack('<6I',rd(t,24))])
