"""goneuse.py KIT: landed rows outside the kit that use, for a home whose own name the kit changes, exactly the name that goes (census symbol -> target; reloc_bindings.tsv). Control: uses inside the kit."""
import os,sys
L=os.environ['L']+'/'; K=sys.argv[1]; T=L+'tree/rebuild/oracles/'
ch={}
for l in open(L+f'in/{K}/HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]==q[3]: ch[q[3]]=(q[1],q[2])
kit=set(open(L+f'in/{K}/rows.txt').read().split()); old={v[0]:a for a,v in ch.items()}
out=[];ctl=0;other={}
for x in os.scandir(L+'../../census/cache/'):
    r=x.name.split('.')[0]
    for l in open(x.path,errors='replace'):
        if l[0]=='#': continue
        q=l.rstrip('\n').split('\t')
        for s in q:
            if s in old:
                if old[s] in q:
                    if r in kit: ctl+=1
                    else: out.append((r,old[s],s))
                else: other.setdefault((s,old[s]),[]).append((r,[z for z in q if z!=s][:3]))
print(K,'own names changed',len(ch),'uses of the going name at its home: inside the kit (control)',ctl,'outside',len(set(out)))
for z in sorted(set(out)): print('OUTSIDE',*z)
for (s,a),v in other.items(): print('same spelling, other target:',s[:80],'home',a,len(v),v[:2])
for l in open(T+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if q[0] in old: print('BINDING',q[:3],'home',old[q[0]],'in kit' if set(q)&kit else '')
