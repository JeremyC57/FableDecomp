"""gained.py KIT OBJDIR : per row, the symbols that the new object defines and the HEAD object does not (and the other way), with the comdat selection and the landed row that owns the name"""
import sys,os,re,subprocess
K,O=os.environ['KITS']+'/'+sys.argv[1],sys.argv[2]; W=os.environ['W']; own={}
for p in (W+'/rebuild/oracles/self_symbols.tsv',K+'/SELF_SYMBOLS.tsv'):
    if os.path.exists(p):
        for l in open(p,encoding='utf-8',errors='replace'):
            q=l.rstrip('\n').split('\t')
            if len(q)>1: own.setdefault(q[1],q[0])
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
def d(f):
    r={}
    for l in subprocess.run(['llvm-nm','--defined-only',f],capture_output=True,text=True).stdout.splitlines():
        q=l.split()
        if len(q)>=3 and q[1] not in 'Nn' and not q[2].startswith(('.','$','@comp','__real','??_C')): r[A(q[2])]=q[1]
    return r
n=0
for r in open(K+'/rows.txt').read().split():
    a,b=d(O+'/'+r+'.head.obj'),d(O+'/'+r+'.new.obj')
    for x in sorted(set(b)-set(a)): n+=1; print('GAINED',r,b[x],x[:140],'home',own.get(x,'-'))
    for x in sorted(set(a)-set(b)): print('LOST  ',r,a[x],x[:140])
print('gained:',n)
