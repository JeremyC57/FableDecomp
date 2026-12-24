import glob,os,re
L=os.environ['L'];Q=L+'/v12/BANK_CLASS_1/'
for a in ('00c08b80','00c08c50','00c09110','00c09270'):
    f=glob.glob('rebuild/tests/00/c0/*_%s_test.cpp'%a)[0]; o=Q+'orig/'+f
    if not os.path.exists(o): os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'wb').write(open(f,'rb').read())
    t=open(o,encoding='latin1',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    def r(u,v):
        global t; assert t.count(u)==1,(a,u,t.count(u)); t=t.replace(u,v)
    r('inline CLockPair_00c10100::CLockPair_00c10100() {}\ninline CLockPair_00c10100::~CLockPair_00c10100() {}\n','inline CItemDispatcher::CItemDispatcher() : m_items(0), m_names(0) {}\ninline CItemDispatcher::~CItemDispatcher() {}\ninline PKCTRMorphable::PKCTRMorphable(long) {}\ninline PKCTRMorphable::~PKCTRMorphable() {}\n')
    r('inline CSoundSystem::CSoundSystem(CSoundSystemSetup*, CSteeringWorldEntry*) {}','inline CSoundSystem::CSoundSystem(CSoundSystemSetup*, CSteeringWorldEntry*) : m_banks(0) {}')
    r('inline void CVtable_012b1c98::TransferAllFrom(CSoundList*) { abort(); }\n','')
    for n in ('IsEqual','IsLess','IsKeyEqual','IsKeyLess'): r('inline int CVtable_012b1c98::%s(const void*,const void*) const { abort(); return 0; }\n'%n,'template<class T> inline int PKCTRUnkeyedList<T>::%s(const void*,const void*) const { abort(); return 0; }\ntemplate<class T,class K,const K& (T::*G)() const> inline int PKCTRKeyedList<T,K,G>::%s(const void*,const void*) const { abort(); return 0; }\n'%(n,n))
    k='template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }\n'
    m=[l for l in t.split('\n') if 'PKCTRRedblackTree::' in l and 'abort()' in l]
    r(k,'template<class T> inline void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>*) { abort(); }\ntemplate<class T,class K,const K& (T::*G)() const> inline void PKCTRKeyedList<T,K,G>::TransferAllFrom(PKCTRList<T>*) { abort(); }\ntemplate<class T,class K,const K& (T::*G)() const> inline T* PKCTRKeyedList<T,K,G>::FindByKey(const K&) { abort(); return 0; }\n'+'\n'.join(m).replace('PKCTRRedblackTree','PKCTRMorphable')+'\n'+k)
    if crlf: t=t.replace('\n','\r\n')
    open(f,'w',encoding='latin1',newline='').write(t)
