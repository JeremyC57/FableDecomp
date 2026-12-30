from hx import *
import importlib.util
# the last rows: the list of 2D texts, CArray<pair<unsigned long, CAnimationEntry> >, two mesh queries, the four rows that C_ONE_01 lands first
TX='CCHARSTRING CWIDESTRING STLP_LIST '
def T2(*sw): return SZ+d(TX,*sw)+'#include <new>\n'+i('fable_string.h stlport/fable_containers.h CEnginePrimitive2DText')+SZ
T('0065600a',T2('STLP_LIST_CREATE_NODE_NOINLINE')+'''
template std::list<CEnginePrimitive2DText>::iterator std::list<CEnginePrimitive2DText>::insert(std::list<CEnginePrimitive2DText>::iterator, const CEnginePrimitive2DText&);
''','std::list<CEnginePrimitive2DText>::insert(iterator, const CEnginePrimitive2DText&)')
T('006561c8',T2()+NF+'''namespace std { template <> list<CEnginePrimitive2DText>::iterator list<CEnginePrimitive2DText>::insert(iterator, const CEnginePrimitive2DText&); }   // out of line, 0x0065600A
template void std::list<CEnginePrimitive2DText>::push_back(const CEnginePrimitive2DText&);
''','std::list<CEnginePrimitive2DText>::push_back(const CEnginePrimitive2DText&)')
AL='template <class _Tp, class _Alloc = allocator<_Tp> > class vector {'
E('006566c3',('template <class _Tp> class vector {',AL),('void vector<_Tp>::_M_insert_overflow(','void vector<_Tp, _Alloc>::_M_insert_overflow('),('template <class _Tp>\nvoid vector<','template <class _Tp, class _Alloc>\nvoid vector<'),
 (re.compile(r'    void _M_clear\(\);[^\n]*\n'),'protected:\n    void _M_clear();                                                    // 0x0065605F\n'))
E('0065605f',('template <class _Tp> class vector {',AL),('template <class _Tp>\nvoid vector<_Tp>::_M_clear','template <class _Tp, class _Alloc>\nvoid vector<_Tp, _Alloc>::_M_clear'),(re.compile(r'\n    void _M_clear\(\);'),'\nprotected:\n    void _M_clear();'))
E('006568f2',('template <class _Tp> class vector {','template <class _Tp, class _Alloc = allocator<_Tp> > class vector {'),
 ('template <class _Tp>\nvoid vector<_Tp>::_M_fill_insert(','template <class _Tp, class _Alloc>\nvoid vector<_Tp, _Alloc>::_M_fill_insert('),(re.compile(r'    void _M_insert_overflow\(([^\n]*)\n'),'protected:\n    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend = false);   // 0x006566C3\npublic:\n'))
VT='''class CThingPhysicsMeshInfo;
typedef const CThingPhysicsMeshInfo* (__fastcall* GetPhysicsMeshInfoFn)(const CTCPhysicsBase* physics);
struct CTCPhysicsBaseVTable {
    unsigned char        _pad_0x000[0x174];
    GetPhysicsMeshInfoFn GetPhysicsMeshInfo;       // slot 93
};
'''
T('006afd30',d('CTCPHYSICSBASE_FLAT_ISPHYSICSMESHTYPE_ONE')+i('CTCPhysicsBase')+VT+'''
bool CTCPhysicsBase::IsPhysicsMeshTypeMesh() const
{
    return ((const CTCPhysicsBaseVTable*)__vftable)->GetPhysicsMeshInfo(this) != 0;
}
''','CTCPhysicsBase::IsPhysicsMeshTypeMesh() const')
T('006b0170',d('CTCPHYSICSBASE_FLAT_ISPHYSICSMESHTYPE_ONE')+i('CTCPhysicsBase')+VT+'''struct CPhysicsMeshTypeView {
    unsigned char _pad_0x00[0x6c];
    unsigned char Flags;
};

bool CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const
{
    if (((const CTCPhysicsBaseVTable*)__vftable)->GetPhysicsMeshInfo(this) == 0 &&
        (((const CPhysicsMeshTypeView*)sub)->Flags & 8))
        return true;
    return false;
}
''','CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const')
AE=d('CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22 CARRAY_ORIGINAL_INDEX_BASE_PASS22 STLP_VECTOR STLP_VECTOR_C STLP_VECTOR_SWAP STLP_VECTOR_RESERVE STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY STLP_VECTOR_RANGE_INSERT STLP_VECTOR_RANGE_INSERT_POINTER_RANGE STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_COPY_BACKWARD_NOINLINE STLP_COPY_NOINLINE FABLE_STLP_OUTOFLINE_UNINIT_COPY STLP_DESTROY_AUX_FASTCALL_DECL DEF_CLASS_BASE CCHARSTRING CDEFSTRINGTABLE CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_ASSIGN CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE CANIMATIONENTRY_SIZE_BODIES')+i('rebuild_abi.h stlport/fable_containers.h CAnimationEntry CArray')
EX='''
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template <class P> P Exchange(P& slot, P value) { P old = slot; slot = value; return old; }
'''
T('005e3920',AE+EX+'''namespace std { template <> void vector<CEntryPair>::reserve(size_type); }                 // out of line in retail, 0x005E2B30
#pragma optimize("s", on)
// STLport's _M_clear in size mode, as its own copy in retail (0x00471A4F); _M_range_insert expands it.
template <> inline void std::vector<CEntryPair>::_M_clear()
{
    std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type());
    if (this->_M_start != 0)
        free(this->_M_start);
}
#pragma optimize("", on)
struct CEntryRange {                                                                       // the temporary: the three words of an array, without a destructor
    CEntryPair* Start; CEntryPair* Finish; CEntryPair* EndOfStorage;
    CEntryRange() : Start(0), Finish(0), EndOfStorage(0) { }
    std::vector<CEntryPair>& Vector() { return *reinterpret_cast<std::vector<CEntryPair>*>(this); }
};

template <class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CEntryRange temp;
        temp.Vector().reserve(this->size());
        temp.Vector().insert(temp.Start, this->begin(), this->end());
        DeallocateMemory();                                                                // 0x005E3170
        T* p = Exchange(this->_M_start, temp.Start);
        T* l = Exchange(this->_M_finish, temp.Finish);
        this->_M_end_of_storage._M_data = temp.EndOfStorage;
        std::__destroy_aux(p, l, std::__false_type());
        if (p)
            free(p);
    }
}
template void CArray<CEntryPair>::DeallocateUnusedMemory();
''')
T('005e3170',AE+EX+'''
template <class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        T* p = Exchange(this->_M_start, (T*)0);
        T* l = Exchange(this->_M_finish, (T*)0);
        this->_M_end_of_storage._M_data = 0;
        std::__destroy_aux(p, l, std::__false_type());
        if (p)
            free(p);
    }
}
template void CArray<CEntryPair>::DeallocateMemory();
''')
P1_='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/PREPARED_2026-12-30/C_ONE_01/src/'
def F(a,*subs):
    if a in LEFT: return
    t=text(W+src(a)).replace('\r\n','\n')
    for o,n in subs:
        t,k=re.subn(o,lambda m:n,t,count=1); assert k,(a,o)
    put(a,t)
F('00675820'); F('0086e740')
CA=r'template <class T> class CArray : public std::vector<T> \{.*?\n(    CArray\(const CArray& other\);[^\n]*\n)'
def cut(a): t=text(ST+src(a)); m=re.search('(?s)'+CA,t); put(a,t[:m.start(1)]+t[m.end(1):])
F('00675980',(r'    size_type size\(\) const','    vector(const vector& __x);                                                       // 0x00675230\n    size_type size() const')); cut('00675980')
F('0086eca0',(r'    ~vector\(\) \{ \}','    vector(const vector& __x);                                                                 // 0x00675230\n    ~vector() { }')); cut('0086eca0')
put('0086e710',text(W+src('0086e710')).replace('\r\n','\n'))

T('0045e33f',d('CCHARSTRING CDATAOUTPUTSTREAM CPERSISTTRAITS PASS22_CPSCLIGHT_DATABASE_SERIALISE CMEMORYDATAINPUTSTREAM CDATAINPUTSTREAM STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 STLP_MAP')+i('fable_string.h CDataOutputStream stlport/fable_map.h CPersistTraits EOpinionDeedType')+'''template <> class CPersistTraits<EOpinionDeedType> { public:
    void TransferBinaryOut(CDataOutputStream& stream, const EOpinionDeedType& value) const { stream.WriteSLONG((long)value); }
};
#pragma optimize("s", on)

template <class V, class K, class C>
void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& stream, const std::map<K, V, C>& value)
{
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    stream.WriteSLONG(value.size());
    for (typename std::map<K, V, C>::const_iterator it = value.begin(); it != value.end(); it._M_node = std::_Rb_global_inst::_M_increment(it._M_node)) {   // ++it, without a size-mode copy of its operator (0x006856C0 is speed code)
        keyTraits.TransferBinaryOut(stream, it->first);
        valueTraits.TransferBinaryOut(stream, it->second);
    }
}

template void __fastcall GFSerialiseMapBinaryOut<bool, EOpinionDeedType, std::less<EOpinionDeedType> >(CDataOutputStream& stream, const std::map<EOpinionDeedType, bool, std::less<EOpinionDeedType> >& value);
''')
t=text(W+src('004d49dd')).replace('\r\n','\n'); t2,k=re.subn(r'#define FABLE_RETAIL_CTCBASE\n#include "engine/CTCBase\.h"[^\n]*\n.*?\n\};\n','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCMONEYRECEIVER\n#include "engine/CTCMoneyReceiver.h"\n',t,flags=re.S); assert k==1
put('004d49dd',t2)
