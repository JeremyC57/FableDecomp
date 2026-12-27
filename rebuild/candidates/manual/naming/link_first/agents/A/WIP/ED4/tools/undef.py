"""undef.py KIT OBJDIR : undefined names of the new objects that no table knows, NEW or at HEAD too"""
import sys,os,re,subprocess
K,O=os.environ['KITS']+'/'+sys.argv[1],sys.argv[2]; W=os.environ['W']; kn=set(); c=0
for p in (W+'/rebuild/oracles/self_symbols.tsv',K+'/SELF_SYMBOLS.tsv'):
    for l in open(p,encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t'); kn|=set(q[1:2]+q[3:4])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'): kn.add(l.split('\t')[0])
for l in open(K+'/TABLE_CHANGES.tsv'): q=l.split('\t'); kn.add(q[1]) if len(q)>1 else 0
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s); kn={A(x) for x in kn}
def u(f): return {l.split()[-1] for l in subprocess.run(['llvm-nm','-u',f],capture_output=True,text=True).stdout.splitlines() if l.strip()}
for r in open(K+'/rows.txt').read().split():
    n=u(O+'/'+r+'.new.obj'); h=u(O+'/'+r+'.head.obj')
    for x in n:
        if A(x) not in kn and x!='__fltused':
            if x in h: c+=1
            else: print('NEW',r,x[:150])
print('at HEAD too:',c)
