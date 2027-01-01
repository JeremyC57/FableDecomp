"""owncmp.py STAGE : each row of the trial: does its object hold a function equal to Fable.exe at the row's address (relocated fields masked), under which name, and where do its references go; other functions that changed against today's object"""
import os,sys,glob
src=open(os.environ['S']+'/keep/ED6/survey.py').read(); a0=sys.argv[1]; sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')]); src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nmain()')])
for a in open(a0+'/rows').read().split():
    p=a0+'/on/obj/%s.obj'%a; h='w/lo/hd/obj/%s.obj'%a
    if not os.path.exists(h): h=S+'/lanes/LK2/lp5/obj/%s.obj'%a
    if not os.path.exists(p): print(a,'NO OBJECT'); continue
    n,o=funcs(p),funcs(h); own=[]
    for k,(s,b,R) in n.items():
        x=bytearray(rd(int(a,16),len(b))); d=bytearray(b)
        if len(x)!=len(d) or len(d)<5: continue
        for off,_ in R:
            for z in range(4): x[off+z]=d[off+z]=0
        if x==d: own.append((k,s,len(b),sorted({r for _,r in R})))
    was={k for k in o}; print(a,'EQUAL' if own else '** NOT EQUAL **',[(k[:110],s,l) for k,s,l,_ in own] or [(k[:80],v[0],len(v[1])) for k,v in n.items()][:6]); 
    for k in sorted(set(n)|was):
        if k in {x[0] for x in own}: continue
        if k not in n or k not in o or n[k][:2]!=o[k][:2]: print('      ',k[:90],'was',k in o and (o[k][0],len(o[k][1])),'now',k in n and (n[k][0],len(n[k][1])))
