import sys,struct,re
X='SCRATCH/lanes/CB3/ne1/'
sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control');import fill_bytes as F
for r in sys.argv[1:]:
    lf=re.search(r'^// Leaf: *(\S+)',open(X+'src/%s.cpp'%r).read(),re.M)[1]
    d,sec,sy=F.read(X+'obj/n/%s.obj'%r);h=sec[[x[2] for x in sy.values() if x[0]==lf and x[2]>0][0]-1]
    use=[]
    for k in range(h[7]):
        s=sy[struct.unpack_from('<I',d,h[5]+10*k+4)[0]];n=s[0][:140]+(' [in object]' if s[2]>0 else '')
        if n not in use:use.append(n)
    print('##',r,h[3],lf[:90]);print('   own:',*use,sep='\n      ')
