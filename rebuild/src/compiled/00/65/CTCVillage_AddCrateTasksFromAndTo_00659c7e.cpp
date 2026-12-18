// Grade: RELOCATION_MATCH (retry wave 2 sec2c, 6 grades) on the verify text: shared def model (engine/CDefClassBase.h + CDefPointer verify text with the proposed CDefPointer(ENullDef) ctor) + the retail GetSubDef<CCrateStackDef> body same-TU noinline (0x0065F7B4, string "CCrateStackDef" 0x01243E30) + __forceinline Contains (retail inlines the find loop under /Os) + the counted pointer built as a temporary inside push_back (the ctor's returned this feeds the call) on engine/CCountedPointer.h. CDefPointer(ENullDef) landed in engine/CDefPointer.h 2026-10-31
#include "fable_compiler.h"
#pragma optimize("s", on)
// CTCVillage::AddCrateTasksFromAndTo(const vector<long>&, const vector<long>&) -- rebuild the crate tasks: for every crate stack whose def type is a destination, queue a put-down task per missing crate (up to 2); then for every stack whose type is a source, queue a pick-up task per crate it holds
// Leaf: ?AddCrateTasksFromAndTo@CTCVillage@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@0@Z
// Plan phase 3 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x44 - 0x24] removed. Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00659C7E, 555 bytes, `ret 8`, ebp frame (size TU, `optimize("s",on)`).
// Callees: the crate-task list clear 0x0065FF2D; CBaseIntelligentPointer::GetPItem 0x00A01B50; std::bitset::test
//   0x00410DE0; CVectorMap LowerBound 0x004365B0 (interface 0xB5, CTCCrateStack); CDefClassBase::GetSubDef 0x0065F7B4;
//   CTCCrateStack::GetNumCrates 0x007B6660; operator new 0x00BFEA1A; CVillageTaskCarryCrate(CThing*, bool, long)
//   0x0065EF94; CCountedPointer<CVillageTaskCarryCrate>(T*) 0x0065E33B / ~ 0x0065D5F8; the list push_back 0x006605A1.
// Layout: retail CTCVillage (4-byte lists): CrateTasks +0x60 (as the landed IsThereACratePutDownTask 0x00658E09),
//   the crate-stack list +0x70; CThing interface bitset +0x20, map +0x44, PDef +0x70; crate-stack def type +0x28,
//   crate type +0x2c (descriptive).
class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);         // 0x0099EBF0
    ~CCharString();                                          // 0x0099EAE0
};
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"                             // CDefPointer(ENullDef) landed in the header 2026-10-31

class CCrateStackDef : public CDefClassBase {
public:
    unsigned char _pad25[0x28 - 0x25];
    long StackType;                             // +0x28
    long CrateType;                             // +0x2c
};
class CDefinitionManager {
    friend class CDefClassBase;
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index);   // 0x009ADA10
};
// The retail GetSubDef<CCrateStackDef> body, same-TU noinline (only the caller is graded).
template <>
__declspec(noinline) bool CDefClassBase::GetSubDef<CCrateStackDef>(CDefPointer<const CCrateStackDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CCharString("CCrateStackDef", -1));
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
class CThing { public:
    unsigned char _pad00[0x20];
    std::bitset<274> m_present;                    // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x1c];
    const CDefClassBase* PDef;                        // +0x70
    template<class T> FABLE_FORCEINLINE T* GetTC(long wanted)
    {
        long type = wanted;
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        if (it == map->end() || wanted < it->first)
            it = map->end();
        return (T*)it->second;
    }
};
class CTCCrateStack { public:
    long GetNumCrates() const;                        // 0x007B6660
};
struct CBaseIntelligentPointer {
    void* _vfptr;
    void* m_pItem;
    CThing* GetPItem() const;                   // 0x00A01B50
};
template<class T> struct CRetailList {
    struct node { node* next; node* prev; T value; };
    node* head;
    struct iterator {
        node* p;
        explicit iterator(node* q) : p(q) {}
        T& operator*() const { return p->value; }
        iterator& operator++() { p = p->next; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() { return iterator(head->next); }
    iterator end() { return iterator(head); }
};
// Kit P2_VIL_1: the def-type lists are Ego_r.pdb / FableWin.pdb std::vector<long> (STLport 4.6; was a local CLongVector model).
#include "stlport/fable_containers.h"
FABLE_FORCEINLINE bool Contains(const std::vector<long>& v, long value)
{
    for (std::vector<long>::const_iterator p = v.begin(); p != v.end(); ++p)
        if (value == *p)
            return true;
    return false;
}
class CVillageTaskCarryCrate { public:
    unsigned char _body[0x20];
    CVillageTaskCarryCrate(CThing* stack, bool pickUp, long crateType);   // 0x0065EF94
};
// Name fix (NF202, 2026-11-20, q12232): the element release this row calls is CCountedPointer<CVillageTaskCarryCrate>::ReleaseData (FableWin.pdb
//   ?ReleaseData@?$CCountedPointer@VCVillageTaskCarryCrate@@@@QAEXXZ + the body: the destructor is the 5-byte `jmp` COMDAT(s) 0x0065E379 / 0x0065F93E);
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY: the destructor stays inline and expands to that out-of-line call.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
typedef CCountedPointer<CVillageTaskCarryCrate> CCountedPointerTask;   // ctor 0x0065E33B / dtor 0x0065D5F8 out of line (size TU)
struct CCrateTaskList {
    void* head;
    void Clear();                               // 0x0065FF2D
    void push_back(const CCountedPointerTask& task);   // 0x006605A1
};

class CTCVillage { public:
    unsigned char _pad00[0x60];
    CCrateTaskList CrateTasks;                  // +0x60
    unsigned char _pad64[0x70 - 0x64];
    CRetailList<CBaseIntelligentPointer> CrateStacks;   // +0x70
    void AddCrateTasksFromAndTo(const std::vector<long>& from, const std::vector<long>& to);
};

void CTCVillage::AddCrateTasksFromAndTo(const std::vector<long>& from, const std::vector<long>& to)
{
    CrateTasks.Clear();
    CRetailList<CBaseIntelligentPointer>::iterator end = CrateStacks.end();
    for (CRetailList<CBaseIntelligentPointer>::iterator it = CrateStacks.begin(); it != end; ++it) {
        CThing* stack = (*it).GetPItem();
        if (stack->m_present.test(0xb5)) {
            CTCCrateStack* crates = stack->GetTC<CTCCrateStack>(0xb5);
            CDefPointer<const CCrateStackDef> def(NULL_DEF);
            stack->PDef->GetSubDef(&def);
            if (Contains(to, def->StackType)) {
                for (long i = 0; i < 2 - crates->GetNumCrates(); ++i) {
                    CrateTasks.push_back(CCountedPointerTask(new CVillageTaskCarryCrate(stack, false, def->CrateType)));
                }
            }
        }
    }
    end = CrateStacks.end();
    for (CRetailList<CBaseIntelligentPointer>::iterator it2 = CrateStacks.begin(); it2 != end; ++it2) {
        CThing* stack = (*it2).GetPItem();
        if (stack->m_present.test(0xb5)) {
            CTCCrateStack* crates = stack->GetTC<CTCCrateStack>(0xb5);
            CDefPointer<const CCrateStackDef> def(NULL_DEF);
            stack->PDef->GetSubDef(&def);
            if (Contains(from, def->StackType)) {
                for (long i = 0; i < crates->GetNumCrates(); ++i) {
                    CrateTasks.push_back(CCountedPointerTask(new CVillageTaskCarryCrate(stack, true, def->CrateType)));
                }
            }
        }
    }
}