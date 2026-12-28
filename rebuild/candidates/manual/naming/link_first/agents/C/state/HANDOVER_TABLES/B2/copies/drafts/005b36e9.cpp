// CTCInventoryClothing::OnCreate() -- registers the clothing screen, points the inventory at the clothing sub-def's inventory def, runs the base OnCreate, then creates every starting clothing item at the owner and adds it to this inventory
// Leaf: ?OnCreate@CTCInventoryClothing@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x23] removed re-padded by-value maps +8.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail 0x005B36E9, 270 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const 0x00437CD0 (global player GUI 0x013B8790),
// NHeroInformationScreens::CManager::RegisterScreen(const CBase*) 0x0066EB11, CDefClassBase::GetSubDef<T> 0x00485815,
// CTCInventoryBase::SetPDef(long) 0x005BDB4D, CTCInventoryBase::OnCreate 0x005C0121, this's slot 86 (+0x158, the
// starting item def list; name descriptive), CThing::GetPos() const 0x004C73D0, the thing factory 0x007FF7D0
// (__fastcall (def index, const C3DVector&); manifest "Create"), std::bitset::test 0x00410DE0 + CVectorMap::LowerBound
// 0x0040F020 (inline GetInterface for the inventory-item component 0x1A), CTCInventoryItem::AddToInventory(
// CTCInventoryBase*, bool, bool, long, bool, bool) 0x005D8D50, the defs' slot 1 on release.
// Shape: the def dance of the landed CTCInventoryWeapons::OnCreate 0x005C3057 (GetPBaseDef() by value, so the owner def is
// add-ref'd / released around GetSubDef); the starting list is walked by index with the size re-read every pass;
// each created item is flagged (+0x20) and added silently; the sub-def is released at the end by its CDefPointer destructor.
// Per pass the owner's position is fetched first (a named reference) and the def index is read from the list start
// cached by the size test (`_M_start[i]`): CThing::GetPos is LTCG-known to write nothing, so the start stays in
// edi across it. GetSubDef is a template instantiation in retail's TU, so the def slot does not escape and the final
// release is `dec [ecx+4] ; jne`: the shared GetSubDef body and the GetPos body (0x004C73D0) stand in sight.
// Layout (retail): NHeroInformationScreens::CBase secondary base +0x130; the clothing def's inventory-def index +0x7C;
// CTCInventoryItem flag +0x20.
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CCountedPointer.h"
#include "engine/CGameDefinitionManager.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: the headers of the speed-built functions end with optimize("", on)
#endif
// CThing::GetPos() const @ 0x004C73D0: the retail body in sight, still called, so the caller sees it writes nothing.
// Inline-budget: auto_inline(off) round CThing::GetPos -- retail calls 0x004C73D0; expanded or declared only, the row differs at 0x005B3742
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
inline const C3DVector& CThing::GetPos() const
{
    return PhysicsTC->GetPosition();
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
namespace NHeroInformationScreens {
class CBase { public:                                  // vtable 0x0123A3E0
    virtual void v00();
    virtual void v01();
    virtual void v02();
};
class CManager { public:
    void RegisterScreen(const CBase& screen);   // 0x0066EB11
};
}
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    NHeroInformationScreens::CManager* GetPHeroInfoScreensManager() const;   // 0x00437CD0
};

struct CLongVector {
    long* _M_start;
    long* _M_finish;
    long* _M_end_of_storage;
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
    long operator[](unsigned long n) const { return *(_M_start + n); }
};

namespace NInventory { class CTCInventoryBase; }
class CTCInventoryItem { public:                       // interface type 0x1A
    unsigned char _pad00[0x20];
    bool StartingItem;                          // +0x20 (descriptive)
    bool AddToInventory(NInventory::CTCInventoryBase& inventory, bool a, bool b, long c, bool d, bool e);   // 0x005D8D50
};

namespace NInventory {
class CTCInventoryBase { public:              // retail 0x130 bytes
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void OnCreate();                    // slot 4
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual const CLongVector& GetStartingItems();   // slot 86 (+0x158)
    CThing* ParentThing;                        // +0x04
    unsigned char _pad08[0x130 - 0x08];
protected:
    void SetPDef(long globalDefIndex);          // 0x005BDB4D (Ego_r/FableWin ?SetPDef@CTCInventoryBase@NInventory@@IAEXJ@Z)
};
}
class CTCInventoryClothing : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
public:
    virtual void OnCreate();
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x007FF7D0 ?Create@CTCDHeroSuit@@SIPAVCThing@@JABVC3DVector@@@Z (was ?CreateThing_007ff7d0@@YIPAVCThing@@JABVC3DVector@@@Z)
class CTCDHeroSuit { public: static CThing* __fastcall Create(long, C3DVector const&); };
void CTCInventoryClothing::OnCreate()
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> def;
    ParentThing->GetPBaseDef()->GetSubDef(&def);
    SetPDef(def->ClothingInventory);
    NInventory::CTCInventoryBase::OnCreate();
    const CLongVector& startingItems = GetStartingItems();
    for (unsigned long i = 0; i < startingItems.size(); ++i) {
        const C3DVector& pos = ParentThing->GetPos();
        CThing* thing = CTCDHeroSuit::Create(startingItems._M_start[i], pos);
        if (thing) {
            CTCInventoryItem* item;
            if (thing->GetTC(TCI_INVENTORY_ITEM, &item)) {
                item->StartingItem = true;
                item->AddToInventory(*this, false, true, 0, true, false);
            }
        }
    }
}
