import sys; from dirt import *
r=random.Random(11)
def listclear():
    """list<T*>: this -> header node {next, prev}; 0..7 nodes in any order in memory"""
    T=[]
    for k in range(300):
        n=k%8; hd=A+0x100+16*r.randrange(8); sl=r.sample(range(64),n); nd=[A+0x800+16*x for x in sl]; c=[hd]+nd+[hd]; m=[(A+0x40,w32(hd))]
        for i,x in enumerate(c[:-1]): m.append((x,w32(c[i+1],c[i-1] if i else c[-2],0x1000+i)))
        T.append(dict(what='%d nodes'%n,mem=m,ecx=A+0x40,args=[]))
    return T
def overflow():
    """vector<CCountedPointer>: n elements {Data, Info}; Info 0 or shared {count, deleter, object}; insert `cnt` copies of x before pos; atend flag"""
    T=[]
    for k in range(700):
        n=r.choice((0,0,1,1,2,3,4,6)); cnt=r.choice((0,1,1,1,2,3,5,9)); null=False; I=[A+0x100+16*i for i in range(4)]; m=[]
        for i in I: m.append((i,w32(r.choice((0,0,1,2,5)),DELR,A+0x3000+4*i%64)))
        el=lambda: w32(r.randrange(1,1<<30),r.choice((0,)+tuple(I)))
        b=A+0x800; pos=r.randrange(n+1); at=pos==n and r.random()<.5
        if k%10==0: n=pos=0; cnt=1; null=True; at=True; b=r.choice((0,A+0x800))     # malloc gives no memory
        if k%10==1: n=pos=1; cnt=0; null=True; at=True                              # no memory and one element in front
        if n==0 and r.random()<.5: b=0
        m.append((A+0x40,w32(b,b+8*n,b+8*n)))
        for i in range(n): m.append((b+8*i,el()))
        m.append((A+0x600,el())); x=A+0x600
        T.append(dict(what='n %d pos %d count %d atend %d null %d'%(n,pos,cnt,at,null),mem=m,ecx=A+0x40,args=[b+8*pos,x,A+0x700,cnt,int(at)],null=null))
    return T
def animassign():
    """CAnimationEntry {BankIndex, AnimName, GroupName, Components}: Components 0, shared by both, or two objects {vtable, count}; count 1 releases; also x = x"""
    T=[]
    for k in range(400):
        m=[(A+0x3000,w32(X+0x140,DELR,X+0x180))]; O=[A+0x100+32*i for i in range(4)]
        for o in O: m.append((o,w32(A+0x3000,r.choice((1,1,2,5)),r.randrange(1<<31))))
        a=r.choice((0,)+tuple(O)); b=r.choice((0,a)+tuple(O)); t,x=A+0x40,A+0x600
        m.append((t,w32(*[r.randrange(1<<32) for _ in range(3)],a))); m.append((x,w32(*[r.randrange(1<<32) for _ in range(3)],b)))
        if k%20==0: x=t
        T.append(dict(what='this %x other %x self %d'%(a,b,x==t),mem=m,ecx=t,args=[x]))
    return T
B='LANEROOT/p9_b4/k_lo/ho/'
CASE={'wives':(0x57f5e1,0x27,'?clear@?$_List_base@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAEXXZ',listclear),
 'animassign':(0x471a09,0x46,'??4CAnimationEntry@@QAEAAV0@ABV0@@Z',animassign),
 'listclear':(0x4855a3,0x27,'?clear@?$_List_base@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QAEXXZ',listclear),
 'overflow':(0x5359d0,0xda,'?_M_insert_overflow@?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCComponent@NUISystem@@@@ABV3@ABU__false_type@2@I_N@Z',overflow)}
h,l,n,f=CASE[sys.argv[1]]; main(h,l,n,f(),[a if '/' in a else B+a+'.obj' for a in sys.argv[2:]],ret=sys.argv[1]=='animassign')
