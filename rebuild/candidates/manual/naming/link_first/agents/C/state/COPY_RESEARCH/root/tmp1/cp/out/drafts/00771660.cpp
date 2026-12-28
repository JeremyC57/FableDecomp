// CTCOpinionSource::OnCreate() -- give the source a fresh opinion set (five zero opinion values), turn on every reaction flag from 18 up, keep the thing frame-updating unless its def always updates, and add the thing to the world opinion manager's source list
// Leaf: ?OnCreate@CTCOpinionSource@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00771660, 265 bytes, plain `ret`.
// Callees: operator new 0x00BFEA1A (the 12-byte COpinionSet), malloc 0x00BFEA0E (the five-float opinion buffer and the
//   16-byte list node), CCountedPointer<COpinionSet>::Reset(T*) 0x00771B60 (landed), CThing::SetForceFrameUpdate
//   0x004C7C60, CBaseIntelligentPointer() 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 /
//   ~CBaseIntelligentPointer 0x00A01C10 (CIntelligentPointer<const CThing> vtable 0x01237F1C), CTCBase::GetWorld 0x00686A70.
// Layout: retail CTCOpinionSource (as the landed ctor 0x00771360): ParentThing +0x04, ReactionFlags[79] +0x25,
//   POpinionProduced +0x78; COpinionSet = one 12-byte CArray<float>; CThing PBaseDef +0x70; CThingBaseDef
//   AlwaysFrameUpdate +0x41 bit 1 (PDB +0x45); CWorld POpinionManager +0x74, its source list (STLport list of
//   CIntelligentPointer<const CThing>, sentinel pointer) +0x71c (as the landed CleanupSource 0x00771770).
// Shape: the opinion array is the STLport vector(n) shape: a _Vector_base with the end pointer in an alloc-proxy
//   member (its init store lands after the malloc push), start/finish/end in STLport order, then the fill through a
//   cursor copy; the reaction flags are `i >= 18` over an unsigned index; the source-list push_back is an inline insert
//   at the sentinel taking the node pointer (a member push_back leaves a dead `add eax,71Ch` of the list address), with
//   the intelligent-pointer temporary built before GetWorld() as the argument.
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);  // 0x00BFEA0E

class CThing;
class CWorld;

template <class T> FABLE_FORCEINLINE T* FillN(T* first, unsigned long count, const T& value)
{
    T* cur = first;
    for (; count > 0; --count, ++cur)
        *cur = value;
    return cur;
}
template <class T> struct SAllocProxy {             // STLport _STLP_alloc_proxy: the end-of-storage pointer
    T* _M_data;
    FABLE_FORCEINLINE SAllocProxy(T* data) : _M_data(data) { }
};
template <class T> struct CArrayBase {              // STLport _Vector_base
    T*              m_pData;
    T*              m_pLast;
    SAllocProxy<T>  m_End;
    FABLE_FORCEINLINE CArrayBase(unsigned long count) : m_pData(0), m_pLast(0), m_End(0)
    {
        m_pData = (T*)malloc(count * sizeof(T));
        m_pLast = m_pData;
        m_End._M_data = m_pData + count;
    }
};
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "engine/CArray.h"
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> FABLE_FORCEINLINE vector<float>::vector(size_type n, const float& value, const allocator<float>& a)
    : _Vector_base<float, allocator<float> >(n, a)
{
    this->_M_finish = uninitialized_fill_n(this->_M_start, n, value);
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
class COpinionSet { public:                                // retail 12 bytes
    CArray<float> OpinionValues;
    FABLE_FORCEINLINE COpinionSet() : OpinionValues(5) { }
};
#include "engine/CCountedPointer.h"

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
template <> class CIntelligentPointer<const CThing> : public CBaseIntelligentPointer { public:
    CIntelligentPointer(const CThing* item) { SetPItem((CBaseObject*)item); }
    CIntelligentPointer(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); }
};

template <class T> struct SListNode {
    SListNode* Next;
    SListNode* Prev;
    T          Data;
};
template <class T> struct CList {                   // STLport list: sentinel pointer only
    SListNode<T>* Node;
};
template <class T> FABLE_FORCEINLINE void ListInsert(SListNode<T>* position, const T& value)
{
    SListNode<T>* node = (SListNode<T>*)malloc(sizeof(SListNode<T>));
    new (&node->Data) T(value);
    SListNode<T>* prev = position->Prev;
    node->Next = position;
    node->Prev = prev;
    prev->Next = node;
    position->Prev = node;
}

struct COpinionManager {
    unsigned char _pad00[0x71c];
    CList<CIntelligentPointer<const CThing> > OpinionSources;   // +0x71c
};
class CWorld {
public:
    unsigned char    _pad00[0x74];
    COpinionManager* POpinionManager;               // +0x74
};
class CThingBaseDef { public:
    unsigned char _pad00[0x41];
    bool AvailableInEditor : 1;                     // +0x41 (PDB +0x45)
    bool AlwaysFrameUpdate : 1;
};
class CThing {
public:
    unsigned char  _pad00[0x70];
    CThingBaseDef* PBaseDef;                        // +0x70
    void SetForceFrameUpdate(bool force);           // 0x004C7C60
};

class CTCBase
{
public:
    virtual void v00();
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCOpinionSource : public CTCBase {
public:
    CThing*       ParentThing;                      // +0x04 (CTCBase)
    unsigned char _pad08[0x25 - 0x08];
    bool          ReactionFlags[79];                // +0x25
    bool          ReactToSelfPermitted;             // +0x74
    bool          AlwaysAwareOf;                    // +0x75
    bool          UnknownThreatSource;              // +0x76
    bool          ReactNonstopFlag;                 // +0x77
    CCountedPointer<COpinionSet> POpinionProduced;  // +0x78

public:
    virtual void OnCreate();
};

void CTCOpinionSource::OnCreate()
{
    POpinionProduced.Reset(new COpinionSet);
    for (unsigned long i = 0; i < 79; ++i)
        ReactionFlags[i] = i >= 18;
    CThingBaseDef* def = ParentThing->PBaseDef;
    if (def && !def->AlwaysFrameUpdate)
        ParentThing->SetForceFrameUpdate(true);
    ListInsert(GetWorld().POpinionManager->OpinionSources.Node, CIntelligentPointer<const CThing>(ParentThing));
}