// CDefinitionManager::~CDefinitionManager() -- the definition manager destructor: set the vtable, ClearInstantiatedDefs, then destroy the members in reverse order (the recompiled-defs tree, the two strings, the three arrays / POD vector maps, the CDefClassInfo vector map, the two counted symbol maps, the two CWideString path vectors) and run the CResourceList base destructor
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Leaf: ??1CDefinitionManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B02E0, length 387 bytes (+ int3 padding), `ret`. Vtable 0x0129B28C (CDefinitionManager).
// Label: the manifest calls this `CDefinitionManager::Cleanup`; the body stores the vtable first, destroys every member in reverse
// declaration order and chains to the CResourceList destructor @ 0x009FC5C0, i.e. it is the (non-deleting) destructor.
// Callees: CDefinitionManager::ClearInstantiatedDefs @ 0x009AD950, CRetailTree::Erase @ 0x009B40F0 (the recompiled-defs map),
// free @ 0x00BFEA14, ~CWideString @ 0x0099B510, ~CCharString @ 0x0099EAE0, STLport __destroy_range<CDefClassInfo> @ 0x009B8070
// (`__fastcall` first/last + the __false_type tag by reference), operator delete @ 0x00BFE9BC (count blocks), ~CResourceList @ 0x009FC5C0.
// Layout (retail = engine/CDefinitionManager.h minus 4 per 16-byte PDB vector): SymbolPathList +0x40, CompilePathList +0x4c, PSymbolMap
// +0x58, PDefinitionSymbolMap +0x60, NameCRCToIndexMap +0x68, DefClassInfo +0x78, CompressedDefData +0x88, CompressedOffsets +0x94,
// InstantiatedDefs +0xa4, CurrentFilename +0xb4, CompiledFileName +0xb8, RecompiledDefs +0xc4.
// Shape: all member destructors inline with one ebp zero register: the tree dtor (erase root, reset head, zero count, free head), the
// CArray dtor (free Data when set), the POD vector dtor (free start when set), the non-POD vector dtor (destroy range, free), the
// CCountedPointer dtor (decrement the block, destroy + delete on zero, zero both words).
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL   // std::__destroy_aux 0x009B8070 is called
#include "stlport/fable_containers.h"
class CCharString { public:
    void* PStringData;
    ~CCharString();                                           // 0x0099EAE0
};
class CWideString { public:
    void* PStringData;
    ~CWideString();                                           // 0x0099B510
};
template <class T> struct CRetailVector {                     // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    ~CRetailVector()
    {
        T* last = _M_finish;
        for (T* p = _M_start; p != last; ++p)
            p->~T();
        if (_M_start)
            free(_M_start);
    }
};
template <> struct CRetailVector<unsigned long> {             // the POD instantiation: nothing to destroy
    unsigned long* _M_start;
    unsigned long* _M_finish;
    unsigned long* _M_end_of_storage;
    ~CRetailVector()
    {
        if (_M_start)
            free(_M_start);
    }
};
template <class K, class V> struct CRetailVector<std::pair<K, V> > {   // the non-POD instantiation goes through the out-of-line destroy range
    std::pair<K, V>* _M_start;
    std::pair<K, V>* _M_finish;
    std::pair<K, V>* _M_end_of_storage;
    ~CRetailVector()
    {
        std::__destroy_aux(_M_start, _M_finish, std::__false_type());
        if (_M_start)
            free(_M_start);
    }
};
template <class T> class CVectorMap { public:                        // 16 bytes
    CRetailVector<T> Entries;
    bool Locked;
    bool Sorted;
};
template <class T> class CArray { public:                            // 12 bytes
    T* Data;
    long Count;
    long Capacity;
    ~CArray()
    {
        if (Data)
            free(Data);
    }
};
struct CRecompiledDefNode {
    unsigned char _M_color;
    CRecompiledDefNode* _M_parent;
    CRecompiledDefNode* _M_left;
    CRecompiledDefNode* _M_right;
    unsigned long _M_key;
    void* _M_value;
};
template <class Node> struct CRetailMap {                     // STLport _Rb_tree (12 bytes: header, node count, compare)
    Node* _M_header;
    unsigned long _M_node_count;
    unsigned char _M_compare[4];
    void Erase(Node* root);                                   // 0x009B40F0
    ~CRetailMap()
    {
        if (_M_node_count) {
            Erase(_M_header->_M_parent);
            _M_header->_M_left = _M_header;
            _M_header->_M_parent = 0;
            _M_header->_M_right = _M_header;
            _M_node_count = 0;
        }
        if (_M_header)
            free(_M_header);
    }
};
class CSymbolMap;
#include "engine/CCountedPointer.h"
#include "engine/CFailedAllocationHandler.h"
class CResourceList : public CFailedAllocationHandler { public:       // the manager's base (0x40 bytes with the vptr)
    virtual bool HandleFailedAllocation(unsigned long);       // slot 1, 0x009FC540
    unsigned char _body[0x40 - 4];
    virtual ~CResourceList();                                 // 0x009FC5C0
};
struct CInstantiatedDefInfo;
class CDefinitionManager : public CResourceList {             // vtable 0x0129B28C
public:
    class CDefClassInfo { public:                             // 20 bytes: the name, the allocation function, the indices
        void* Name;                                           // +0x00 CCharString
        void* AllocFunc;                                      // +0x04
        unsigned char GlobalIndices[0xc];                     // +0x08 CArray<unsigned long>
    };
    CRetailVector<CWideString>                 SymbolPathList;        // +0x40
    CRetailVector<CWideString>                 CompilePathList;       // +0x4c
    CCountedPointer<CSymbolMap>                PSymbolMap;            // +0x58
    CCountedPointer<CSymbolMap>                PDefinitionSymbolMap;  // +0x60
    CVectorMap<unsigned long>                  NameCRCToIndexMap;     // +0x68
    CVectorMap<std::pair<unsigned long, CDefClassInfo> > DefClassInfo;          // +0x78
    CArray<unsigned char>                      CompressedDefData;     // +0x88
    CVectorMap<unsigned long>                  CompressedOffsets;     // +0x94
    CArray<CInstantiatedDefInfo>               InstantiatedDefs;      // +0xa4
    void (__cdecl* ErrorCallback)(CCharString*);                      // +0xb0
    CCharString                                CurrentFilename;       // +0xb4
    CWideString                                CompiledFileName;      // +0xb8
    unsigned long                              DependencyCheckCRC;    // +0xbc
    bool                                       UseSafeBinaryFormat;   // +0xc0
    CRetailMap<CRecompiledDefNode>             RecompiledDefs;        // +0xc4
protected:
    // NF386 (2026-11-24): ?ClearInstantiatedDefs@CDefinitionManager@@IAEXXZ (Ego_r.pdb + FableWin.pdb; landed self 0x009AD950): protected.
    void ClearInstantiatedDefs();                                     // 0x009AD950
public:
    virtual ~CDefinitionManager();
    virtual void InitAndCompile() = 0;                                // slot 2
};

CDefinitionManager::~CDefinitionManager()
{
    ClearInstantiatedDefs();
}