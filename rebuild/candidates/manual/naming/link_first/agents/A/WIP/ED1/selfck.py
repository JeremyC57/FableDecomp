"""selfck.py KEEPFOLDER... : new callee names of HAND.tsv that are not the landed self of the target (and not an own-name change of the kit)"""
import os,sys
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
for k in sys.argv[1:]:
    K=os.environ['KEEP']+'/%s/'%k; own={l.split('\t')[0]:l.split('\t')[5] for f in os.listdir(K) if f.startswith('E1_') and f.endswith('.tsv') for l in open(K+f) if l.count('\t')>5 and l.split('\t')[2]=='self'}
    for l in open(K+'HAND.tsv').read().splitlines()[1:]:
        r,o,n,t=l.split('\t')[:4]; s=own.get(t,SS.get(t))
        if s and s!=n and r!=t: print(k,r,t,n[:110],'| self',s[:110])
