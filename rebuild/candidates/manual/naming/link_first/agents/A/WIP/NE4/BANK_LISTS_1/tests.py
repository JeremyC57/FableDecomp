"""tests.py : (tree root, after edit.py's sources) tests that run the rows' own code; the parts are those of ITEM_LISTS_1/tests.py"""
import os,re,subprocess
HH=os.path.dirname(os.path.abspath(__file__)); src=open(HH+'/../ITEM_LISTS_1/tests.py').read(); exec(src[:src.index("VIS='static void")])
exec(open(HH+'/edit.py').read().split('BI=')[1].split('\n',1)[1].split('\nG=')[0])      # the table L of the four lists
FW+=[(n.replace('PKCTRKeyedList','PKCTRMultiKeyedList'),d.replace('PKCTRKeyedList','PKCTRMultiKeyedList')) for n,d in FW if 'PKCTRKeyedList' in n]
OFF={'CBufferedSample':0x28,'CDriver':4,'CDeferredTrigger':0,'CDriverGroup':4}
NEWPAT.update(l.rstrip('\n').split('\t') for l in open(HH+'/newpat.tsv')) if os.path.exists(HH+'/newpat.tsv') else None
S='struct SItem { unsigned long w[12]; SItem(unsigned long key) { for (int i = 0; i < 12; ++i) w[i] = 0x01010101UL * (i + 1) ^ key << 8; w[%d] = key; } };      // an item: only its key, at +%s, counts\n'
O={}
def cmp4(a,I,T_,n,mk):
    k=OFF[T_]//4; call=lambda x,y:'list->TList::%s(%s, %s)'%(n,x,y)
    if n in('IsEqual','IsLess'):
        A=[('&m[0]','&m[1]'),('&m[1]','&m[0]'),('&m[0]','&m[0]'),('&m[0]','&m[2]'),('&m[2]','&m[0]'),('&m[2]','&m[3]'),('&m[3]','&m[2]'),('&m[4]','&m[2]'),('&m[2]','&m[4]')]
        key=[5,5,6,0x80000001,1]; ix=lambda s:int(s[3])
        f=(lambda i,j:int(i==j)) if n=='IsEqual' and mk else (lambda i,j:int(key[i]==key[j])) if n=='IsEqual' else (lambda i,j:int((key[i],i)<(key[j],j))) if mk else (lambda i,j:int(key[i]<key[j]))
        ch=''.join('    if (%s != %d) return %d;\n'%(call(x,y),f(ix(x),ix(y)),q+1) for q,(x,y) in enumerate(A))
    else:
        A=[('&five','&m[0]'),('&five','&m[2]'),('&six','&m[0]'),('&six','&m[3]'),('&high','&m[0]')]; V={'IsKeyEqual':[1,0,0,0,0],'IsKeyLess':[0,1,0,1,0]}[n]
        ch='    unsigned long five = 5, six = 6, high = 0x80000001UL;\n'+''.join('    if (%s != %d) return %d;\n'%(call(x,y),v,q+1) for q,((x,y),v) in enumerate(zip(A,V)))
    w='%s of two drivers: '%n+('only one and the same object is equal.' if n=='IsEqual' else 'by the sample, unsigned, and by their own addresses when the sample is the same.') if mk and n in('IsEqual','IsLess') else '%s goes by the key at +0x%x alone and compares unsigned.'%(n,OFF[T_])
    return T(a,w,BOX+fw(a)+S%(k,'0x%x'%OFF[T_])+'''typedef %s TList;
static int Check()
{
    static void* raw[4]; TList* list = reinterpret_cast<TList*>(raw); static SItem m[5] = { SItem(5), SItem(5), SItem(6), SItem(0x80000001UL), SItem(1) };
'''%I+ch+'    return 0;\n}\n')
def keep_items(t,T_): # the transfer / FindByKey tests of the item lists, over plain items
    i=t.index("static char g_log[256]"); j=t.index('typedef PKCTR'); t=t[:i]+S%(OFF[T_]//4,'0x%x'%OFF[T_])+t[j:]
    t=re.sub(r'static CTestItem (i1\(1), 1, 1, true\), (i2\(2), 2, 2, true\), (i3\(3), 3, 3, true\), (i4\(4), 4, 4, true\);','static SItem o1(1), o2(2), o3(3), o4(4); %s& i1 = reinterpret_cast<%s&>(o1); %s& i2 = reinterpret_cast<%s&>(o2); %s& i3 = reinterpret_cast<%s&>(o3); %s& i4 = reinterpret_cast<%s&>(o4);'%((T_,)*8),t)
    t=t.replace('static CTestItem item(1, 1, 1, true); unsigned long key = 77;','static SItem o(1); %s& item = reinterpret_cast<%s&>(o); %s'%(T_,T_,'CSample* key = reinterpret_cast<CSample*>(77);' if T_=='CDriver' else 'unsigned long key = 77;')).replace(' || key != 77)',' || (unsigned long)key != 77)').replace(' || g_log[0])',')')
    assert 'CTestItem' not in t; return t
def tree(t): # the group list's container is the tree itself: no container is allocated, and it takes an allocator
    i=t.index('PKCTRMorphable::PKCTRMorphable(long'); j=t.index('int PKCTRMorphable::IsArray'); k=t.index("static void* g_freed"); g=t[j:k]; m=g.rindex('void PKCTRMorphable::ForEach'); g=g[g.index('\n',m)+1:]
    return t[:i]+'''PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_mode[g_nBuilt & 3] = reinterpret_cast<long>(allocator); g_box[g_nBuilt++ & 3] = this; ++g_nBoxes; }
PKCTRRedblackTree::~PKCTRRedblackTree() { g_dead[g_nDead++ & 3] = this; --g_nBoxes; }
#undef BOX
'''+REST+g+t[k:]
REST='''int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 1; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }  void PKCTRRedblackTree::Reserve(long) { }
void PKCTRRedblackTree::Add(void*, void*) { }  void PKCTRRedblackTree::Remove(void*, void*) { }  void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long) { return 0; }  long PKCTRRedblackTree::GetCount() { return 0; }  void* PKCTRRedblackTree::GetFirst() { return 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
'''
def treeunit(a,C,I,k):
    t=tree(unit(a,C,I,k)); t=t.replace('void* raw[4]','void* raw[12]').replace('void* other[4]','void* other[12]').replace('void* raw[5]','void* raw[13]').replace('void* raw[6]','void* raw[14]').replace('raw[4] = raw[5] = raw','raw[12] = raw[13] = raw').replace('raw[4] != raw || raw[5] != raw','raw[12] != raw || raw[13] != raw').replace('raw[4] = raw;','raw[12] = raw;').replace('raw[4] != raw)','raw[12] != raw)').replace('void* box = raw[3];','').replace(' || raw[3] != box','')
    t=re.sub(re.escape(C)+r'\((-?\d+)\)',lambda m:C+'(reinterpret_cast<PKCTRAllocator*>(%s))'%m[1],t).replace('static PKCTRMorphable box(0);','static void* place[10]; PKCTRRedblackTree& box = *reinterpret_cast<PKCTRRedblackTree*>(place);').replace('builds that with the mode','builds that tree with the allocator'); return t
REC='''struct CRecorder : public PKCContainer_00c17b70 {       // a container that writes down which slot is called and with what
    long slot; const void* a; const void* b; long n; void* give; CRecorder() : slot(-1), a(0), b(0), n(0), give(0) { }
    int Hit(long s, const void* x, const void* y, long k) { slot = slot == -1 ? s : 99; a = x; b = y; n = k; return 0; }
    virtual int IsArray() { return Hit(0, 0, 0, 0); }  virtual int IsTree() { return Hit(1, 0, 0, 0); }  virtual void MorphToArray(void* c) { Hit(2, c, 0, 0); }  virtual void MorphToTree(void* c) { Hit(3, c, 0, 0); }
    virtual void Reserve(long k) { Hit(4, 0, 0, k); }  virtual void Add(void* c, void* i) { Hit(5, c, i, 0); }  virtual void Remove(void* c, void* i) { Hit(6, c, i, 0); }  virtual void* Find(void* c, const void* i) { Hit(7, c, i, 0); return give; }
    virtual void* FindByKey(void* c, const void* i) { Hit(8, c, i, 0); return give; }  virtual void* GetItemByIndex(long k) { Hit(9, 0, 0, k); return give; }  virtual long GetCount() { Hit(10, 0, 0, 0); return 31; }
    virtual void* GetFirst() { Hit(11, 0, 0, 0); return give; }  virtual void* GetLast() { Hit(12, 0, 0, 0); return give; }  virtual void ForEach(void* v) { Hit(13, v, 0, 0); }
};
'''
FWD={'00c0f2b0':('MorphToArray','list->TList::MorphToArray();','slot != 2 || box.a != list'),'00c0f2c0':('MorphToTree','list->TList::MorphToTree();','slot != 3 || box.a != list'),'00c0f2d0':('Find','CDeferredTrigger* answer = list->TList::Find(&item);','slot != 7 || box.a != list || box.b != &item || answer != &other'),
 '00c0f310':('Add','list->TList::Add(&item);','slot != 5 || box.a != list || box.b != &item'),'00c0f330':('GetFirst','CDeferredTrigger* answer = list->TList::GetFirst();','slot != 11 || answer != &other'),'00c0f340':('GetLast','CDeferredTrigger* answer = list->TList::GetLast();','slot != 12 || answer != &other'),
 '00c0f350':('GetItemByIndex','CDeferredTrigger* answer = list->TList::GetItemByIndex(-7);','slot != 9 || box.n != -7 || answer != &other'),'00c0f360':('Reserve','list->TList::Reserve(-7);','slot != 4 || box.n != -7'),'00c0f370':('GetCount','long answer = list->TList::GetCount();','slot != 10 || answer != 31')}
def lines(a): return ''.join(l+'\n' for l in fw(a).split('\n') if 'PKCTRList<T>::' in l)
PURE='virtual int IsEqual(const void*, const void*) const { return 0; }  virtual int IsLess(const void*, const void*) const { return 0; }  virtual int IsKeyEqual(const void*, const void*) const { return 0; }  virtual int IsKeyLess(const void*, const void*) const { return 0; }'
def base():
    for a,(n,call,bad) in FWD.items():
        O[a]=T(a,'PKCTRList<CDeferredTrigger>::%s makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back.'%n,
          IFACE+'struct CDeferredTrigger { long w[3]; };\n'+lines(a)+REC+'''typedef PKCTRList<CDeferredTrigger> TList;
struct SList : public TList { explicit SList(PKCContainer_00c17b70* impl) : TList(impl) { }  '''+PURE+''' };
static int Check()
{
    static CRecorder box; static CDeferredTrigger item, other; box.give = &other; static SList front(&box); TList* list = &front;
    '''+call+'\n    if (box.'+bad+''') return 1;
    return 0;
}
''')
    for a,d in(('00c0ef90',0),('00c0f380',1)):
        O[a]=T(a,'PKCTRList<CDeferredTrigger>: '+('through slot 4: the destructor runs, and the object is freed only when it is deleted.' if d else 'the destructor leaves another class table behind and touches nothing else.'),IFACE+lines(a)+('template <class T> PKCTRList<T>::~PKCTRList() { }\n' if d else '')+FREE+'''typedef PKCTRList<CDeferredTrigger> TList;
struct SList : public TList { explicit SList(PKCContainer_00c17b70* impl) : TList(impl) { }  '''+PURE+''' };
struct __declspec(novtable) SBare : public TList { SBare() : TList(0) { }  '''+PURE+''' };      // keeps the table its base stored
static int Check()
{
    static void* raw[3]; raw[2] = raw; new (raw) SList(reinterpret_cast<PKCContainer_00c17b70*>(raw)); void* own = raw[0];
'''+('''    CTypedListBase* list = new (raw) SBare; if (raw[0] == own || g_nFreed) return 1;        // the table of PKCTRList<CDeferredTrigger> itself now
    own = raw[0]; list->~CTypedListBase();
    if (raw[0] == own || raw[2] != raw || g_nFreed) return 2;
    static void* other[2]; list = new (other) SBare; delete list;
    if (g_nFreed != 1 || g_freed != other) return 3;
    return 0;
}
''' if d else '''    reinterpret_cast<TList*>(raw)->TList::~TList();
    if (raw[0] == own || raw[0] == 0 || raw[1] != raw || raw[2] != raw || g_nFreed) return 1;
    return 0;
}
'''))
for C,TM,T_,V,g,M,t,tm,key,noun,cmp_,con,mid,arg,off in L:
    I='%s<%s, %s, &%s::%s>'%(TM,T_,V,T_,g); q=cmp_.split(); mk='Multi' in TM
    for a,n in zip(q,('IsEqual','IsLess','IsKeyEqual','IsKeyLess')): O[a]=cmp4(a,I,T_,n,mk)
    O[q[4]]=keep_items(transfer(q[4],I),T_); O[q[5]]=keep_items(bykey(q[5],I),T_)
    for a,k in zip(con.split()+mid.split(),('ctor','dtor','del','mdtor','mdel')): O[a]=treeunit(a,C,I,k) if C=='CDriverGroupList' else unit(a,C,I,k)
base()
for a,t in O.items(): open(t_(a),'w',newline='').write(t)
FN=[l.split() for l in open(HH+'/funclets.tsv')]
for f,p in FN:      # a funclet row runs its parent's test
    if p in O: open(t_(f),'w',newline='').write(O[p].replace('// Behaviour test for 0x%s:'%p.upper(),'// Behaviour test for the unwind funclet 0x%s, through its parent 0x%s:'%(f.upper(),p.upper())).replace('printf("%s FAIL'%p,'printf("%s FAIL'%f).replace('printf("%s\\n")'%pat(p),'printf("%s\\n")'%pat(f)))
print(len(O),'tests')
