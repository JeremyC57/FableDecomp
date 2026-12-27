"""unwself.py KIT...: A's rule (26 Dec): a kit that renames a function gives the unwind rows of that function their line in SELF_SYMBOLS.tsv.
For every unwind row at origin/FullDecomp-C whose head comment names a parent that the kit renames: the self that the row has after the kit (kit line, else HEAD's column 2) must be the parent's new name. Before a build the new name comes from k/KIT/HAND.tsv (self line), after it from the kit's SELF_SYMBOLS.tsv."""
import os,re,sys,subprocess
L=os.environ['L'];W=os.environ['W'];B=os.environ.get('BASEREF','origin/FullDecomp-C')
def git(*a): return subprocess.run(['git','-C',W]+list(a),capture_output=True).stdout.decode('utf-8','replace')
S={q[0]:q[1] for q in (l.split('\t') for l in git('show',B+':rebuild/oracles/self_symbols.tsv').split('\n')) if len(q)>1}
par={}
for l in git('grep','-h','-E','^// EH unwind funclet @ 0x|^// .*\\(parent @ 0x',B,'--','rebuild/src/compiled/01').split('\n'):
    m=re.search(r'@ 0x([0-9A-Fa-f]{8}).*parent @ 0x([0-9A-Fa-f]{8})',l)
    if m: par[m[1].lower()]=m[2].lower()
print('unwind rows with a parent',len(par))
for K in sys.argv[1:]:
    kd=os.environ['KITS']+'/'+K; new={}; built=os.path.exists(kd+'/SELF_SYMBOLS.tsv')
    k={}
    if built:
        k={q[0]:q[1] for q in (l.split('\t') for l in open(kd+'/SELF_SYMBOLS.tsv').read().split('\n')) if len(q)>1}
        new={a:n for a,n in k.items() if not a.startswith('01')}
    H=[l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)][1:]
    hs={}
    for q in H:
        if q[0] in S and q[1]==S[q[0]]: hs[q[0]]=q[2]
    if not built: new={a:n for a,n in hs.items() if not a.startswith('01')}
    new={a:n for a,n in new.items() if S.get(a)!=n}; bad=0; tot=0
    mod={l.split('\t')[0].strip() for l in open(L+'/k/%s/model.tsv'%K)} if os.path.exists(L+'/k/%s/model.tsv'%K) else set()
    for u,p in sorted(par.items()):
        if p not in new: continue
        tot+=1; now=(k if built else hs).get(u,S.get(u))
        if not built and u in mod: continue      # the build writes the line from the parent; checked again after it
        if u not in S and now is None: print('  no line at HEAD, the row has its own Leaf line:',K,u); continue
        if now!=new[p]: bad+=1; print('BAD',K,u,'parent',p,'in kit' if u in mod or u in k else 'NOT in the kit','| has',now,'| HEAD',S.get(u),'| want',new[p])
    print(K,'built' if built else 'inputs','renamed homes',len(new),'their unwind rows',tot,'wrong',bad)
