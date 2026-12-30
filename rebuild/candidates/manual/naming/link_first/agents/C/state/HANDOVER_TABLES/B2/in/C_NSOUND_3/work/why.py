"""why.py: reasons.tsv (row, place, error, reason) for the errors that no test catches. A store of the exception state: which calls run before the state is written again (or the function ends); when all of them throw nothing, that is the reason, with their names.
Everything else has its reason by hand in HAND below, after a look at the instructions (ctx.py)."""
import sys,re,glob,os; L='SCRATCH/lanes/CD2/'; N=L+'n3/'; sys.path.insert(0,L+'x5'); sys.path.insert(0,N); import fn,capstone,ehs
NM=dict(l.rstrip('\n').split('\t') for l in open(N+'names.tsv')); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
NT={'??1PKCProtectionInstance@@QAE@XZ':('the destructor of the lock, 0x00C0FFE0','it writes a trace line after a long hold, leaves the lock and throws nothing'),'??1CString@@QAE@XZ':('the destructor of the text, 0x00C0BA40','it frees the characters and throws nothing'),'??3@YAXPAX@Z':('operator delete',"it throws nothing"),'??0CDebugBreak@@QAE@XZ':('0x00C16750','it calls DebugBreak and throws nothing'),'??1PKCSemaphore@@QAE@XZ':('the destructor of the semaphore, 0x00C29FB0','it closes a handle and throws nothing'),'??1PKCCriticalSection@@QAE@XZ':('the destructor of the critical section, 0x00C1C820','it calls DeleteCriticalSection and throws nothing')}
HAND={}
for l in open(N+'hand.tsv') if os.path.exists(N+'hand.tsv') else []:
    q=l.rstrip('\n').split('\t'); HAND[(q[0],q[1])+tuple(q[3:4])]=q[2]
def scan(r):
    b,R=fn.fn(N+f'obj/n/{r}.obj',NM[r]); R={o:n for o,n,_ in R}
    return [(z.address,z.mnemonic,z.op_str,([R[o] for o in range(z.address,z.address+z.size) if o in R] or [z.op_str])[0] if z.mnemonic=='call' else None) for z in c.disasm(bytes(b),0)]
if __name__=='__main__':
    out=[]; bad=0
    for r in sys.argv[1:] or sorted(f[-12:-4] for f in glob.glob(N+'kk/*.log')):
        m=re.findall(r'NOT CAUGHT at \+(\w+) ([^:]*): (.*)',open(N+f'kk/{r}.log').read()); D=None
        for o,k,t in m:
            h=HAND.get((r,o,k)) or HAND.get((r,o))
            if h: out.append((r,o,k,h)); continue
            if k=='constant' and t=='push -1':
                w,a,f=ehs.first(r)
                if w and w[0]<a: out.append((r,o,k,'the state is written again (+0x%X) before the first call'%w[0])); continue
                if '??0PKCProtectionInstance@@' in f: out.append((r,o,k,'counts only when the constructor of the lock, 0x00C0FFC0, throws; it enters the lock, calls GetTickCount and throws nothing')); continue
            if k=='store gone':
                D=D or scan(r); i=[j for j,x in enumerate(D) if x[0]==int(o,16)][0]; mm=re.match(r'(dword|byte) ptr \[esp \+ \w+\], (\S+)$',t.split('mov ')[1]) if t.startswith('mov ') else None
                calls=[];j=i+1
                while mm and j<len(D):
                    if D[j][1]=='ret': break
                    if D[j][3]: calls.append(D[j][3])
                    n=re.match(r'(dword|byte) ptr \[esp \+ (\w+)\], (0x[0-9a-f]+|\d+|e?bl|ebx|ebp|edi)$',D[j][2]) if D[j][1]=='mov' else None
                    if n and calls: break
                    if D[j][1]=='jmp': break
                    j+=1
                if mm and calls and all(x in NT for x in calls):
                    u=list(dict.fromkeys(calls)); out.append((r,o,k,'counts only when '+' or '.join(NT[x][0] for x in u)+', throws; '+'; '.join(NT[x][1] for x in u))); continue
            bad+=1; print('HAND',r,o,k,'|',t)
    open(N+'reasons.tsv','w').write(''.join('\t'.join(x)+'\n' for x in out)); print(len(out),'reasons,',bad,'open')
