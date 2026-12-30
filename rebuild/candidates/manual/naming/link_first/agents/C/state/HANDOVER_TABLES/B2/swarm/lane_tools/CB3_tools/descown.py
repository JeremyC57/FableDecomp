# descown.py KIT... [--fix]: descriptive_names.tsv lines of the kit's own renamed rows that still hold another name than the new one; --fix adds the delete lines to in/KIT/DESCRIPTIVE.tsv
import os,sys
L=os.environ['L']; fix='--fix' in sys.argv; D={}
for l in open(L+'/ht/rebuild/oracles/descriptive_names.tsv'):
    q=l.rstrip('\n').split('\t'); D.setdefault(q[0],[]).append(q[1])
for K in [a for a in sys.argv[1:] if a[0]!='-']:
    p=f'{L}/in/{K}/DESCRIPTIVE.tsv'; t=open(p).read() if os.path.exists(p) else 'action\taddress\tsymbol\tbasis\tnote\n'; n=0
    for l in open(f'{L}/in/{K}/HAND.tsv').read().splitlines()[1:]:
        q=l.split('\t')
        if q[0]!=q[3]: continue
        for s in D.get(q[0],[]):
            if s!=q[2] and f'\t{q[0]}\t{s}\t' not in t:
                print(K,q[0],s[:90],'->',q[2][:70]); t+='\t'.join(['delete',q[0],s,'the row has its real name now','was:'+s])+'\n'; n+=1
    if n and fix: open(p,'w').write(t)
    print(K,n,'missing','fixed' if n and fix else '')
