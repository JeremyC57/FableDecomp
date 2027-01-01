import sys,os,struct; sys.path.insert(0,os.environ['KEEP']+'/kit_C_STRONG_2B'); D=os.environ['L']+'/kit_C_STRONG_2B/headobj/00978a00.obj'; sys.argv=['x']
import emusort as M, points2b as Q
e=M.load(D,'??RCThingCompare_InDirection')[0]; op=0x978790; old=bytes(M.u.mem_read(op,5))
for n in(8,16,32,64):
    r=o=0; W=[]
    for s in range(150):
        P=Q.make(0,n,5000+s); W.append((P,M.run(0x979260,*P)))
    M.u.mem_write(op,b'\xe9'+struct.pack('<i',e-op-5)); M.u.ctl_remove_cache(op,op+5)
    for P,w in W: g=M.run(0x979260,*P); r+=g!=w; o+=(g or [0])[0]!=w[0]
    M.u.mem_write(op,old); M.u.ctl_remove_cache(op,op+5); print('random lists of %d: 150, run differently %d, other final order %d'%(n,r,o))
