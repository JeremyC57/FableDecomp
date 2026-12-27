import os,struct,sys
S=os.environ['S']; exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
t=int(sys.argv[1],16); n=int(sys.argv[2])
print(' '.join('%d:%08X'%(i,x) for i,x in enumerate(struct.unpack('<%dI'%n,rd(t,4*n)))))
