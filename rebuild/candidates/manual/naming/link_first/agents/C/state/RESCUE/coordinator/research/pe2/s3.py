import os,struct
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
for t in (0x12B41D0,0x12B4258,0x12B42B0,0x12B42F8,0x12B51F0): print(hex(t),{i:hex(struct.unpack('<I',rd(t+4*i,4))[0]) for i in (4,5,6,7,8,9,10,11,12)})
