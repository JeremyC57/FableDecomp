"""undefnew.py KIT : undefined names of the kit's new objects that no landed row has and no table binds, and that the HEAD object did not use"""
import sys,os,subprocess
k=sys.argv[1]; H=os.environ['L']+'/ho_'+k; K=os.environ['KITS']+'/'+k; kn=set()
for p,i in (('rebuild/oracles/self_symbols.tsv',1),('rebuild/oracles/reloc_bindings.tsv',0),(K+'/SELF_SYMBOLS.tsv',1),(K+'/NOHOME_BOOK.tsv',0)):
    if os.path.exists(p):
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t'); kn|={x for x in q[:4] if x}
def und(o):
    r=set()
    for l in subprocess.run(['llvm-objdump','-t',o],capture_output=True,text=True).stdout.splitlines():
        if '(sec  0)' in l and '(scl   2)' in l and '0x00000000' in l: r.add(l.split()[-1])
    return r
n=t=0
for a in open(K+'/rows.txt').read().split():
    new=und('%s/lv/%s/%s/%s/%s.obj'%(H,a[:2],a[2:4],a,a)); old=und('%s/own_head/%s.obj'%(H,a)); x=[s for s in new if s not in kn]; t+=len(x)
    for s in x:
        if s not in old: n+=1; print(a,s)
print('undefined and unknown:',t,'of them not in the HEAD object:',n)
