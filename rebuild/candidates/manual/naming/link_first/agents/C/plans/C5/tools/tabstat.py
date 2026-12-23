"""tabstat.py: per auto table the rows of tmp/batch.tsv: right / wrong / failing, and the tables that no row closes."""
import csv,re,collections,sys
B={}
for l in open('tmp/batch.tsv'): q=l.rstrip('\n').split('\t'); B[q[0]]=q
P=collections.defaultdict(list)
for x in csv.DictReader(open('tmp/ROWPLAN.tsv'),delimiter='\t'): P[x['table']].append(x)
def ok(a,t):
    q=B.get(a); return q and q[2] in('RELOCATION_MATCH','MATCH') and any(z.startswith(t+' right') for z in q[3].split('; '))
if __name__=='__main__':
    n=0
    for t,v in P.items():
        r=[x['row'] for x in v if x['row'] in B]
        if not r: continue
        n+=1
        g=[a for a in r if ok(a,t)]
        if not g or all(B[a][1]=='L' for a in g):
            print(t[4:],'| only L:' if g else '| NONE:',' '.join('%s:%s:%s'%(a,B[a][1],B[a][2]) for a in r)); 
            if not g:
                for a in r: print('      ',a,B[a][3][:330],'##',B[a][4][-230:])
    print(n)
