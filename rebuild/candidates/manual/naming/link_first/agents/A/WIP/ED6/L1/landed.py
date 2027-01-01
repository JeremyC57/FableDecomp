"""landed.py STAGE : every pick-any copy of the stage's objects whose symbol has a landed home with other bytes: reach from a strong function, and which lp5 objects hold the same bytes (landed form)"""
import os,sys,subprocess,hashlib,re
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
H=S+'/lanes/LK2/lp5/obj/'; st=A[1]; W=S+'/wt_ed2/'; SE={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SE.setdefault(q[1],q[0])
BI={}
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):   # a symbol without a self line: its one bound address
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[0][:1]=='?' and q[0] not in SE: BI.setdefault(q[0],set()).add(q[1])
SE.update({k:min(v) for k,v in BI.items() if len(v)==1 and re.fullmatch('00[0-9a-f]{6}|01[012][0-9a-f]{5}',min(v))})
for l in open('ADDR.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[-1] in('C_ONE_LEFT1','C_ONE_LEFT3'): SE[q[2]]=q[0]
src=open(S+'/keep/ED6/survey.py').read(); sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')])
H=S+'/lanes/LK2/lp5/obj/'; M=lambda b,R:(bytes(b),tuple(o for o,_ in R))
def eq(ad,b,R):
    x=bytearray(rd(ad,len(b))); q=bytearray(b)
    for o,_ in R:
        for z in range(4): x[o+z]=q[o+z]=0
    return x==q
rows=open(st+'/rows').read().split(); todo={}
for a in rows:
    F=funcs(st+'/on/obj/%s.obj'%a)
    for k,(s,b,R) in F.items():
        if s!=2 or k not in SE or SE[k]==a: continue
        if eq(int(SE[k],16),b,R): continue
        seen={k}; q=[k]; top=0
        while q:
            x=q.pop()
            for n,(c,d,T) in F.items():
                if n not in seen and any(r==x for _,r in T): seen.add(n); q.append(n); top|=c==1
        todo.setdefault(k,[]).append((a,len(b),M(b,R),top))
pat='/tmp/claude-0/pat.%d'%os.getpid(); open(pat,'w').write('\n'.join(todo)+'\n'); files=subprocess.run(['bash','-c','cd %s && grep -l -F -f %s *.obj'%(H,pat)],capture_output=True,text=True).stdout.split(); os.remove(pat)
have={}
for f in files:
    for k,(s,b,R) in funcs(H+f).items():
        if k in todo: have.setdefault((k,M(b,R)),[]).append(f[:8])
for k,v in sorted(todo.items()):
    for a,n,m,top in v:
        h=have.get((k,m),[]); print(a,'USED' if top else 'unused',n,'home',SE[k],'| landed form in',len(h),' '.join(h[:5]),'|',k[:130])
