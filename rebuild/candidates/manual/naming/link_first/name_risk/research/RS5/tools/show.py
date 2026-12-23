from db import *
F=[l.split('\t') for l in open(ME+'/work/FACTS.tsv').read().split('\n')[1:-1]]
sel=[q for q in F if eval(sys.argv[1],{},dict(i=int(q[0]),k=q[1],w=q[2],a=q[3],x=q[4],p=q[5],xP=q[6],pP=q[7],xs=q[8],own=q[12]))]
D=dem([q[4] for q in sel]+[q[5] for q in sel])
sh=lambda s:s.replace('class ','').replace('struct ','').replace('enum ','').replace('__thiscall ','').replace('__cdecl ','').replace('public: ','').replace('CThing','CThing').replace('union ','')
for q in sel:
    print(q[0],q[1],q[2],q[3],q[12],'n=%s'%q[13],q[9],q[10]);print('   X',q[6],'|',sh(D[q[4]])[:400],'| self:',q[8],'| tg',q[14][:90]);print('   P',q[7],'|',sh(D[q[5]])[:400],'| nself',q[11])
