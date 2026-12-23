from shdump import *
SP=collections.defaultdict(lambda:collections.defaultdict(lambda:collections.defaultdict(set)))
for l in open(ME+'/work/CENSUS.tsv'):
    q=l.rstrip('\n').split('\t')
    SP[q[4]][bl(q[0])][q[5]].add(q[1])
def spells(a):
    """{name: {how it is there: rows}} at retail address a"""
    return SP.get(a,{})
def st(n):
    p=pdb.get(bl(n)); return 'PDB:'+'+'.join(sorted(p)) if p else ''
if __name__=='__main__':
    SH=tsv(ME+'/SHARED.tsv')
    for r in SH:
        if not re.search(sys.argv[1],r[0]): continue
        print('##',r[0][:90],r[1])
        for a in r[3].split():
            if a in HOT and len(sys.argv)<3: continue
            C,T=xr(a)
            print('  ',a,who(a),'sz%d'%size(int(a,16)),' '.join('%08x[%d]=%s'%(t,k,tname(t)[4:50]) if t else '' for s,t,k in T[:3]),'| from',' '.join(c+':'+selfn.get(c,'?')[:60] for c,op in C[:3]),'(%d)'%len(C))
            for n,h in sorted(spells(a).items(),key=lambda z:-sum(map(len,z[1].values()))):
                if bl(n)!=bl(r[0]): print('        used as',dem([n])[n][:230],st(n),{k:len(v) for k,v in h.items()})
