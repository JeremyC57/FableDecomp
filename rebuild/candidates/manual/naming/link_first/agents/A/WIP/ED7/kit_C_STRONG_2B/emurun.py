import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emusort as M, points2b as Q
def h(tr):
    x=2166136261
    for v in tr: x=((x^(v&0xff))*16777619)&0xffffffff
    return x
FN={'00979260':'00978790 00978920 009789b0 00978a00 00978a80 00978b00 00978b90 00978c50 00978d00 00978da0 00979260 009792f0 00979370 00979650 00979760 00979870','0097aae0':'0097aae0 0097abf0 0097ad10 0097ada0 0097adf0 0097ae60 0097aee0 0097af70 0097b030 0097b0e0 0097b180 0097b240 0097b2c0 0097b320 0097b4e0 0097b660'}
SZ=dict(zip('00978790 00978920 009789b0 00978a00 00978a80 00978b00 00978b90 00978c50 00978d00 00978da0 00979260 009792f0 00979370 00979650 00979760 00979870 0097aae0 0097abf0 0097ad10 0097ada0 0097adf0 0097ae60 0097aee0 0097af70 0097b030 0097b0e0 0097b180 0097b240 0097b2c0 0097b320 0097b4e0 0097b660'.split(),[286,132,67,97,126,130,142,107,91,75,130,118,96,194,258,125, 130,286,132,67,97,126,130,142,107,91,75,118,96,194,258,125]))
E1=0x979260; E2=0x97aae0; K=[]
if M.AR: K=[M.load(M.AR[0],'ProcessCoverThingList'),M.load(M.AR[1],'ProcessCoverThingList')]
ent=[E1,E2]+[k[0] for k in K]
kr,deep=Q.killer(48); print('killer 48: heap branch on a part of',deep); print('ranks',kr)
cases=[(0,n,100+n,None) for n in(0,1,2,3,5,16,17,33,40,64)]+[(k,n,200+10*k+n,None) for k in(1,2) for n in(2,8,16,24,40)]+[(0,18,1043,None)]+[(3,48,7,kr)]
T=[]; bad=0
for c in cases:
    o,t,P=Q.make(*c); R=[M.run(e,o,t,P) for e in ent]
    if any(r!=R[0] for r in R): bad+=1; print('DIFFERENT',c[:3],[None if r is None else (r[0][:6],len(r[1])) for r in R])
    print(c[:3],'left the list' if R[0] is None else 'compares %d trace %08x order %08x'%(len(R[0][1])//2,h(R[0][1]),h(R[0][0])))
pe=[0x979650,0x97b320]+[next(v[0] for f,v in k[1].items() if f.startswith('??$__partial_sort')) for k in K]
for n,mid,sd in((20,5,301),(30,12,302),(9,1,303)):
    o,t,P=Q.make(0,n,sd); d=((t[0]-o[0])/2,(t[1]-o[1])/2); R=[M.partial(e,o,d,P,mid) for e in pe]
    if any(r!=R[0] for r in R): bad+=1; print('DIFFERENT partial',n,mid)
    print('partial',n,mid,'compares %d trace %08x order %08x'%(len(R[0][1])//2,h(R[0][1]),h(R[0][0])))
miss=0
def cov(a,n,nm):
    global miss
    I=[i.address for i in M.md.disasm(bytes(M.u.mem_read(a,n)),a)]; m=[x for x in I if x not in M.SEEN]; miss+=len(m); print('reached',nm,'%d of %d instructions'%(len(I)-len(m),len(I)),' '.join('%x:%s'%(x,next(M.md.disasm(bytes(M.u.mem_read(x,8)),x)).mnemonic) for x in m[:20]))
for f in FN.values():
    for a in f.split(): cov(int(a,16),SZ[a],a)
for k in K:
    for f,(a,n) in k[1].items(): cov(a,n,f[:60])
print(len(cases)+3,'lists,',bad,'different,',miss,'instructions not reached')
