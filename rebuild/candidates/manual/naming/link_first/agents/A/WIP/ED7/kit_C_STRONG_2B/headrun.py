"""headrun.py DIR : the comparison that each of the 21 head objects brings along, called by the real sort of Fable.exe (0x00978790 / 0x0097ABF0 jump to it), on the test's lists; against Fable.exe alone"""
import sys,os,glob,struct; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); D=sys.argv[1]; sys.argv=['x']
import emusort as M, points2b as Q
kr,_=Q.killer(48); cases=[(0,n,100+n,None) for n in(0,1,2,3,5,16,17,33,40,64)]+[(k,n,200+10*k+n,None) for k in(1,2) for n in(2,8,16,24,40)]+[(0,18,1043,None),(3,48,7,kr)]
for p in sorted(glob.glob(D+'/*.obj')):
    a=os.path.basename(p)[:8]; ent,op=(0x979260,0x978790) if a<'0097a000' else (0x97aae0,0x97abf0); e=M.load(p,'??RCThingCompare_InDirection')[0]; old=bytes(M.u.mem_read(op,5)); n=[0]*4; t=[0]*4; od=[0]*4; f=''
    for c in cases:
        P=Q.make(*c); w=M.run(ent,*P); M.u.mem_write(op,b'\xe9'+struct.pack('<i',e-op-5)); M.u.ctl_remove_cache(op,op+5); g=M.run(ent,*P); M.u.mem_write(op,old); M.u.ctl_remove_cache(op,op+5); t[c[0]]+=1
        if g!=w: n[c[0]]+=1; od[c[0]]+=g is None or g[0]!=w[0]; f=f or ' first: kind %d, %d things, %s comparisons for %d%s'%(c[0],c[1],'left the list after' if g is None else len(g[1])//2,len(w[1])//2,'' if g is None or g[0]==w[0] else ', other order')
    print(a,'lists that run differently: random %d/%d, mirrored %d/%d, same place %d/%d, depth limit %d/%d;'%sum(zip(n,t),())+' other final order: random %d, mirrored %d, same place %d, depth limit %d;'%tuple(od)+f,flush=True)
