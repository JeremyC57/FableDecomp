"""formsof.py SYMBOL HOME : every lp5 object that defines SYMBOL, grouped by bytes and calls; used = reached from a strong function; one example dump per form"""
import os,sys,subprocess,collections,capstone
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
H=S+'/lanes/LK2/lp5/obj/'; fs=subprocess.run(['bash','-c','cd %s && grep -l -F -- "$0" *.obj'%H,A[1]],capture_output=True,text=True).stdout.split(); G=collections.defaultdict(list)
for f in fs:
    F=funcs(H+f)
    if A[1] not in F: continue
    s,b,R=F[A[1]]; seen={A[1]}; q=[A[1]]; top=0
    while q:
        x=q.pop()
        for n,(c,d,T) in F.items():
            if n not in seen and any(r==x for _,r in T): seen.add(n); q.append(n); top|=c==1
    G[(bytes(b),tuple(R))].append((f[:8],s,top))
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for (b,R),v in sorted(G.items(),key=lambda x:-len(x[1])):
    print('##',len(b),'bytes',len(v),'objects; used:',' '.join(a for a,s,t in v if t) or '-','| sel',sorted({s for _,s,_ in v}),'| unused:',' '.join(a for a,s,t in v if not t)[:400])
    if len(A)>3:
        D=dict(R)
        for i in m.disasm(b,0): print('   %x %s %s %s'%(i.address,i.mnemonic,i.op_str,next((D[o][:60] for o in range(i.address,i.address+i.size) if o in D),'')))
