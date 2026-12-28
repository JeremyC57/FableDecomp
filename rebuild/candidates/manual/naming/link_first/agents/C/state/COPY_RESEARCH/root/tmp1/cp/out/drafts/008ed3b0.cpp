// CCreateItemNamesFromIndices::operator()(const pair<long, CCharString>&) -- append the def name of the item's definition index to ItemNames
// Leaf: ??RCCreateItemNamesFromIndices@@QAEXABU?$pair@JVCCharString@@@std@@@Z
// Retail 0x008ED3B0, 0x81 bytes, thiscall `ret 4`. Manifest label "std_vector_push_back<CCharString>" is descriptive;
//   PDB: `??RCCreateItemNamesFromIndices@@QAEXABU?$pair@JVCCharString@@@std@@@Z`. Only caller: for_each 0x008ED4D0
//   (saving branch of CTCContainer::OnSerialise).
// Callees: CGameDefinitionManager::Get __fastcall @ 0x0044C6B0, CDefinitionManager::GetDefNameFromGlobalIndex @
//   0x009ACCC0 (CDefString by hidden pointer into the one `push ecx` frame word), CDefStringTable::GetString(long) @
//   0x009D49B0 on GDefStringTable @ 0x013CA828, CCharString copy ctor 0x0099EC30 / dtor 0x0099EAE0,
//   vector<CCharString>::_M_insert_overflow @ 0x00433530.
// Shape: the def name is a NAMED CCharString local (VC homes it in the dead `item` argument slot and re-forms its address
//   with `lea` for the placement copy; an unnamed temporary passes GetString's eax instead).
// TU: CTCContainer (0x008ED040 RemoveItem, 0x008ED1F0 InsertItem landed, 0x008ED2B0 OnSerialise, the two functors at
//   0x008ED3B0 / 0x008ED440 and their std::for_each instantiations 0x008ED4D0 / 0x008ED510). Names from the FableWin PDB
//   name set: CCreateItemNamesFromIndices (ItemNames vector<CCharString>*), CCreateIndicesFromItemNames (ItemIndices
//   vector<pair<long, CCharString>>*), both with `operator()` non-const; Ego_r.pdb: CTCContainer::ContainerItems +0x0C,
//   CDefString::TablePos, CPersistContext::Mode +0x18.
// Shape notes shared by the TU: STLport 4.x vector (`_Vector_base` + `_STLP_alloc_proxy`), push_back with
//   `_M_insert_overflow(finish, x, __false_type(), 1, true)` called, its body visible in the shared header (it
//   reads `x` and never touches the tag, so the empty tag shares the dead-argument slot of the live
//   temporary, GOTCHAS b48) and STLport's MSVC `pair` copy constructor.
#define FABLE_RETAIL_CCHARSTRING
// Inline-budget: FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE (shared header) -- 0x00433530 has __uninitialized_copy expanded (0x00433581..0x004335A4); without it the copy of 0x00433530 differs
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE   // vector<CCharString>::_M_insert_overflow 0x00433530 has it expanded
#include "fable_string.h"
#include "stlport/fable_containers.h"

class CDefString {                              // 4 bytes, an index into the def string table
public:
    long TablePos;                              // +0x00
    CDefString() {}
};

class CDefStringTable {
public:
    CCharString GetString(long tablePos) const; // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)        // 0x013CA828

class CDefinitionManager {
public:
    CDefString GetDefNameFromGlobalIndex(long index) const;          // 0x009ACCC0
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410
};

class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();                 // 0x0044C6B0
};

namespace std {
template <class _InputIter, class _Function>
_Function __fastcall for_each(_InputIter __first, _InputIter __last, _Function __f);   // 0x008ED4D0 / 0x008ED510
}

typedef std::pair<long, CCharString> CContainerItem;

class CCreateItemNamesFromIndices {
public:
    std::vector<CCharString>* ItemNames;       // +0x00
    CCreateItemNamesFromIndices(std::vector<CCharString>& itemNames) : ItemNames(&itemNames) {}
    void operator()(const CContainerItem& item);
};

class CCreateIndicesFromItemNames {
public:
    std::vector<CContainerItem>* ItemIndices;  // +0x00
    CCreateIndicesFromItemNames(std::vector<CContainerItem>& itemIndices) : ItemIndices(&itemIndices) {}
    void operator()(const CCharString& name);
};

class CPersistContext {
public:
    unsigned char _pad00[0x18];
    long Mode;                                  // +0x18 (EMode)
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void TransferVector(const char* name, std::vector<T>& value);   // <CCharString> 0x0049B8D0
};

class CTCContainer {
public:
    unsigned char _base[0xc];                   // +0x00 CTCBase (vptr, parent thing, flags)
    std::vector<CContainerItem> ContainerItems;   // +0x0c
    void OnSerialise(CPersistContext& context, bool savedInGame);
};

void CCreateItemNamesFromIndices::operator()(const CContainerItem& item)
{
    CCharString name = GDefStringTable.GetString(CGameDefinitionManager::Get().GetDefNameFromGlobalIndex(item.first).TablePos);
    ItemNames->push_back(name);
}