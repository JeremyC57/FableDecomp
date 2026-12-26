"""undef.py HODIR KITDIR (worktree root): undefined names of the kit's objects that no self symbol, binding or kit line knows; AT HEAD TOO or NEW against the HEAD object"""
import sys,re,subprocess
H,K=sys.argv[1:]; g=lambda p:[l.rstrip('\n').split('\t') for l in open(p,errors='surrogateescape')]
kn={q[1] for q in g('rebuild/oracles/self_symbols.tsv') if len(q)>1}|{q[0] for q in g('rebuild/oracles/reloc_bindings.tsv')}|{q[1] for q in g(K+'/TABLE_CHANGES.tsv') if len(q)>1}|{q[1] for q in g(K+'/SELF_SYMBOLS.tsv') if len(q)>1}
U=lambda p:{l.split()[-1] for l in subprocess.run(['llvm-nm','-u',p],capture_output=True,text=True).stdout.splitlines() if l.strip()}
n=0; h=0
for a in open(K+'/rows.txt').read().split():
    N=U('%s/lv/%s/%s/%s/%s.obj'%(H,a[:2],a[2:4],a,a)); O=U('%s/own_head/%s.obj'%(H,a))
    for x in sorted(N):
        if x in kn: continue
        if x in O: h+=1
        else: n+=1; print(a,'NEW',x[:140])
print('new undefined names:',n,'; unknown at HEAD too:',h)
