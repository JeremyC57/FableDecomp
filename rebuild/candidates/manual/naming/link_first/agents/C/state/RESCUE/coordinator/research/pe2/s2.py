import os,struct
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
for t,k in ((0x12A0624,(0,6)),(0x12A0934,(0,1,6,20)),(0x12A0B14,(0,20))): print(hex(t),{i:hex(struct.unpack('<I',rd(t+4*i,4))[0]) for i in k})
