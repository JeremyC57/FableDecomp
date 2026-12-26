import re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_AISTATE_6/'
rows=[l.split('\t') for l in open(R+'rows0.tsv').read().split('\n') if l]
mech=set(open(R+'mech.txt').read().split())
beh=sorted({(c,a) for c,a,d,n,s in rows if a not in mech and a!='0121f86f' and not a.startswith('00c48') and not a.startswith('01215')})
drop=re.compile(r'^(CAIBrain|CAIStateGroupBase|CAIStateGroup_(FlyingThingBase|Clean|UsesSeat|MinionSitOnSeatBase)|CAIStateGroupBehaviourBase|EAIActionReturn)$')
tot=0; o=[]
for c,a in beh:
    t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(); rem=[]; pos=0;res=''
    for m in re.finditer(r'(?m)^(?:class|struct|enum)\s+(\w+)\s*(?::[^{;]*)?\{',t):
        if m.start()<pos: continue
        if drop.match(m[1]) or m[1]=='CAIStateGroup_'+c:
            d=0;j=m.end()-1
            while True:
                if t[j]=='{': d+=1
                elif t[j]=='}':
                    d-=1
                    if d==0: break
                j+=1
            e=t.index('\n',t.index(';',j))+1
            rem.append(m[1]+':\n'+t[m.start():e]); res+=t[pos:m.start()]; pos=e
    u=res+t[pos:]; open(R+'b/%s.cpp'%a,'w').write(u); open(R+'b/%s.rem'%a,'w').write('\n'.join(rem)); o.append((c,a))
    code='\n'.join(l for l in u.split('\n') if not l.startswith('//')); tot+=len(code)
    print(c,a,len(t),len(code),[r.split(':')[0] for r in rem])
open(R+'beh.tsv','w').write(''.join('%s %s\n'%x for x in o)); print(len(beh),tot)
