# addrows.py KIT OUTDIR ADDR...: take the lines and staged files of these rows from a build output into the finished kit
import sys,os,shutil
K=os.environ['KITS']+'/'+sys.argv[1]; O=sys.argv[2]
for a in sys.argv[3:]:
    for f in ('LEAFEQ.tsv','SELF_SYMBOLS.tsv','FILES.tsv','OWNERS.tsv','TABLE_CHANGES.tsv','rows.txt','HDR_AS_HEAD.txt'):
        have=open(K+'/'+f).read(); assert have.endswith('\n'),f
        n=[l for l in open(O+'/'+f).read().split('\n') if a in l]; assert n,(a,f)
        for l in n: assert l not in have.split('\n')
        open(K+'/'+f,'a').write('\n'.join(n)+'\n')
        if f=='FILES.tsv':
            for l in n:
                p=l.split('\t')[3]; os.makedirs(os.path.dirname(K+'/'+p),exist_ok=True); shutil.copy(O+'/'+p,K+'/'+p); print(p)
    h=[l for l in open(O+'/../../k/%s/HAND.tsv'%sys.argv[1]).read().split('\n') if l.startswith(a)]; open(K+'/logs/HAND.tsv','a').write('\n'.join(h)+'\n')
