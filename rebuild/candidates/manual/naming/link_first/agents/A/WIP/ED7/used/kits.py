"""kits.py : rows per proposed kit -> KITS.tsv; last claim line of each row at newest origin/FullDecomp (L/w/used/claims.txt)"""
import csv,os,collections
K=os.environ['KEEP']+'/used/'; R=[r for r in csv.DictReader(open(K+'TABLE.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['class'] in('A','N','B')]
kit=lambda g:1 if g[:2] in('A0','A1') else 2 if g[:2] in('A2','A3','A4','A6') else 3
G=collections.defaultdict(list); [G[r['row']].append(r) for r in R]; cl=[l.split('\t') for l in open(os.environ['L']+'/w/used/claims.txt')]
O=[('kit','row','groups','pairs','last_claim')]
for a,rs in G.items():
    c=[x for x in cl if len(x)>5 and a in x[2]]; l=c[-1] if c else None
    O.append(('C_USED_%d'%min(kit(r['group']) for r in rs),a,','.join(sorted({r['group'][:2] for r in rs})),' '.join(sorted(r['home'] for r in rs)),' '.join((l[0],l[1],l[4],l[5].strip()[:50])) if l else '-'))
O[1:]=sorted(O[1:]); open(K+'KITS.tsv','w').write(''.join('\t'.join(x)+'\n' for x in O))
print(collections.Counter(x[0] for x in O[1:])); print('open claims:',[x[1]+' '+x[4] for x in O[1:] if ' claimed' in x[4]]); [print(k,' '.join(x[1] for x in O[1:] if x[0]==k)) for k in sorted({x[0] for x in O[1:]})]
