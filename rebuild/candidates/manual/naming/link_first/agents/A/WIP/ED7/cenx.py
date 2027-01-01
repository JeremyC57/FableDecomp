"""cenx.py build | ADDR.. : what every landed row's own function at HEAD calls an address (census cache entries of HEAD's texts), with the lines of self_symbols, reloc_bindings, descriptive_names and the tracker. build writes $L/cenx.pkl"""
import os,sys,hashlib,subprocess,pickle,collections
S=os.environ['S'];W=os.environ['W'].rstrip('/');P=S+'/lanes/ED7/cenx.pkl'; nz=lambda x:x.lower().replace('0x','').zfill(8)
if sys.argv[1]=='build':
    D=collections.defaultdict(lambda:collections.defaultdict(list)); miss=[]; C={e.name for e in os.scandir(S+'/census/cache')}
    for f in subprocess.check_output(['git','ls-files','rebuild/src/compiled'],cwd=W,text=True).split():
        a=f[-12:-4]; b=subprocess.run(['git','cat-file','blob','HEAD:'+f],cwd=W,capture_output=True).stdout if 0 else None
        t=open(W+'/'+f,'rb').read(); n='%s.%s.tsv'%(a,hashlib.sha1(t).hexdigest())
        if n not in C: miss.append(a); continue
        for l in open(S+'/census/cache/'+n,encoding='latin1').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>1: D[nz(q[1])][q[0]].append(a)
    pickle.dump(({k:dict(v) for k,v in D.items()},miss),open(P,'wb')); print(len(D),'addresses; rows without an entry',len(miss)); sys.exit()
D,miss=pickle.load(open(P,'rb')); ms=set(miss)
T={n:[l.rstrip('\n').split('\t') for l in open(W+'/rebuild/oracles/'+n,encoding='latin1')] for n in('self_symbols.tsv','reloc_bindings.tsv','descriptive_names.tsv')}; N={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/prog_now/NAMES.tsv',encoding='latin1')}
for a in sys.argv[2:] if sys.argv[1]=='-' else sys.argv[1:]:
    a=nz(a); print('=====',a,N.get(a,['?'])[1:5],'(no census entry)' if a in ms else '')
    for q in T['self_symbols.tsv']:
        if nz(q[0])==a: print('  self ',q[1:])
    for q in T['reloc_bindings.tsv']:
        if len(q)>1 and nz(q[1])==a: print('  table',q[0],q[2:])
    for q in T['descriptive_names.tsv']:
        if nz(q[0])==a: print('  descr',[x[:200] for x in q[1:]])
    for s,r in sorted(D.get(a,{}).items(),key=lambda x:-len(x[1])): print('  used ',s,len(r),r[:12])
