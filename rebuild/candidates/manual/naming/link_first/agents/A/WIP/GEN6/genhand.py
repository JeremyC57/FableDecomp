# genhand.py OUTDIR ADDR...: from the compiled pairs c/h<addr>.obj, c/n<addr>.obj (cmp.sh) write HAND lines (owner old new target) for every respelt self and callee,
# and split off the rows where a data relocation changes its name and its addend together (HANDOWN.in, DATA_ADDEND.tsv)
import sys,os,re,io,contextlib
out=sys.argv[1]; rows=sys.argv[2:]; L=os.environ['L']; W=os.environ['W']; os.makedirs(out,exist_ok=True)
src=open(L+'/leaf.py').read().split("H,N=code(h),code(n)")[0].replace("a,h,n=sys.argv[1:4]; ","")
sys.argv=['x']; exec(src)
hand=[]; own=[]; da=set(); prob=[]
for a in rows:
    H,N=code(L+'/c/h%s.obj'%a),code(L+'/c/n%s.obj'%a); v=int(a,16)
    def ret(b,R):
        m=set(i for f,_,_,_ in R for i in range(f,f+4)); e=pe.rd(v,len(b)); return all(x==y or i in m for i,(x,y) in enumerate(zip(b,e)))
    def pick(O): c=[s for s,(b,R) in O.items() if ret(b,R)]; return max(c,key=lambda s:len(O[s][0])) if c else None
    x,y=pick(H),pick(N)
    if not x or not y or len(H[x][1])!=len(N[y][1]): prob.append((a,x,y)); continue
    pairs={}; add=set(); eh=[]
    for (o,t,s,ad),(o2,t2,s2,ad2) in zip(H[x][1],N[y][1]):
        if s==s2 and ad==ad2: continue
        if s.startswith('$L') or s.startswith('$T'): continue
        w=pe.u32(v+o); tgt=(w-ad)&0xffffffff if t in(6,7) else (v+o+4+w)&0xffffffff
        if s.startswith('__ehhandler$'): eh.append((s,s2)); continue
        if ad!=ad2: add.add((s,s2)); continue
        pairs[(s,s2)]='%08x'%tgt
    if add:
        da|=add; P=[(s,s2,t) for (s,s2),t in sorted(pairs.items())]+[(s,s2,'') for s,s2 in eh]
        for q in P or [None]: own.append((a,x,y)+(q or ()))
    else:
        if x!=y: hand.append((a,x,y,a))
        for (s,s2),t in sorted(pairs.items()): hand.append((a,s,s2,t))
        for s,s2 in eh: hand.append((a,s,s2,'-'))
open(out+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(q)+'\n' for q in hand))
open(out+'/HANDOWN.in','w').write(''.join('\t'.join(q)+'\n' for q in own))
open(out+'/DATA_ADDEND.tsv','w').write('old\tnew\n'+''.join('%s\t%s\n'%q for q in sorted(da)))
print(len(hand),'hand lines;',len(set(q[0] for q in own)),'addend rows:',' '.join(sorted(set(q[0] for q in own)))); print('problems',prob)
