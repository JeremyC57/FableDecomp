import pickle
from lib3 import T
R,B,cl,hd=pickle.load(open('bo.pkl','rb'))
K={'K1 trees and helpers':'004506c0 00450e92 00451763 00451b82 004857e0 00485aef 004e35d4 004e4108 004e6df5 00451add 00453572 0057988c 00579cfb 00579ecc 00579fc1 004cb640 004cbed0 009b5160 0041c7b0',
'K2 vectors':'005b26e9 0071f2e0 00720810 00721150 00721600 00709510 00709660 005664b0 00569550 0056a230 00493503 004942c3 005bb4e6 00412970 00789515 0085e9c0 0085ebb0 008aca50 00a85810 00d34e80 00e54c10 00bf5fe0 00bf5ea0 00777080',
'K3 lists and std::find':'004b8c00 004b99e0 004b14f0 004b1670 0053cb02 00579786 0070b8a0 009ee7b0 0043f750 0065f4e2 0065f50a 0065f532 0065f55a 0065f582 0065f5aa',
'K4 game classes and unreferenced destructors':'0081e960 00b20b60 007bed30 007bed10 007bed70 007bed80 00a5d4d0 007a6dd0 007f3de0 007f3f20 0090ba20 0090ba50 0090bb50 0090ac50 0090b080 0090b450 0090aec0 009b20b0 009b3550 009b28d0 009b31a0 009b3ea0',
'not in a kit (LEAD)':'005e0160 005e0c00'}
al=[a for v in K.values() for a in v.split()]
assert sorted(al)==sorted(R),(set(R)^set(al))
wb={a:sorted({x for s,v in B.get(a,{}).items() if s!=R[a]['right'] for x in v if x!=a}) for a in R}
# same-group pairs: caller also renamed, or deleting form of the same class
par={a:a for a in R}
def fd(a):
    while par[a]!=a: a=par[a]
    return a
def un(a,b): par[fd(a)]=fd(b)
for a in R:
    for x in wb[a]:
        if x in R: un(a,x)
owner={}
for a in R:
    for x in wb[a]:
        if x in owner: un(a,owner[x])
        owner[x]=a
for g in ('0071f2e0 00720810 00721150 00721600','007bed30 007bed10 007bed70 007bed80','007f3de0 007f3f20','0090ba20 0090ba50 0090bb50 0090ac50 0090b080 0090b450 0090aec0','009b20b0 009b3550 009b28d0','009b31a0 009b3ea0','00451add 00453572','005e0160 005e0c00'):
    g=g.split()
    for x in g[1:]: un(g[0],x)
note={'00a5d4d0':'move Initialise to private in the shared header; callers are then friends or members',
'00451add':'the header only mentions the address in a comment: check it','00777080':'the header only mentions the address in a comment: check it',
'0070b8a0':'about ten callers, most claimed elsewhere: land last or hand to GEN1 / PB1','00453572':'local class CRetailSet_WeaponClass in 00453de0',
'005e0160':'generated self, placed by order: rename only on a ruling','005e0c00':'generated self, placed by order: rename only on a ruling','009b20b0':'PLACED: goes into placement_guesses.tsv','009b3550':'PLACED: goes into placement_guesses.tsv; member becomes free function','007a6dd0':'PLACED: goes into placement_guesses.tsv','007f3de0':'PLACED: goes into placement_guesses.tsv','0090ba20':'PLACED: goes into placement_guesses.tsv','00451b82':'caller 00453630 has its own NR4 proposal (clear of the same map)'}
n=0
with open('BUILD_ORDER.tsv','w') as f:
    f.write('kit\taddress\trole\tverdict\tlanded\tright\tchange_together\tcallers_to_respell\tcaller_claims\tshared_headers\tclaimed_by\tnote\n')
    for k,v in K.items():
        ad=v.split()
        gr={}
        for a in ad: gr.setdefault(fd(a),[]).append(a)
        for g in gr.values():
            for a in g:
                oth=[x for x in R if fd(x)==fd(a) and x!=a]
                assert all(x in ad for x in oth),(a,oth)
                cs=[x for x in wb[a] if x not in R]
                cc=' '.join('%s:%s'%(x,','.join(cl[x])) for x in wb[a] if x in cl)
                f.write('\t'.join((k,a,R[a]['role'],R[a]['v'],T.get(a,('',))[0],R[a]['right'],' '.join(oth) or '-',' '.join(wb[a]) or '-',cc or '-',' '.join(sorted(hd.get(a,[]))) or '-',','.join(cl.get(a,[])) or '-',note.get(a,'')))+'\n'); n+=1
        print(k,len(ad),'callers',len({x for a in ad for x in wb[a]}-set(R)),'claimed rows',[a for a in ad if a in cl],'claimed callers',sorted({x for a in ad for x in wb[a] if x in cl and x not in R}))
print(n)
