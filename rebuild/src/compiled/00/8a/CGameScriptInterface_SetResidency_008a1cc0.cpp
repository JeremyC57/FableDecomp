// CGameScriptInterface::SetResidency(const CScriptThing& building, bool resident) -- mark a valid building as available (or not) for residency and set its automatic locking; when it is withdrawn, evict every villager living in it (re-scanning the village list after each kill) and return the script thing of the last evictee's other building, else the null script thing
// Leaf: ?SetResidency@CGameScriptInterface@@UAE?AVCScriptThing@@ABV2@_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A1CC0, length 390 bytes (`ret 0Ch`, hidden CScriptThing result).
// Callees: the script thing's slots 75 (+0x12C IsValid) and 11 (+0x2C GetThing), own virtual slot 431
//   OverrideAutomaticHouseLocking(const CScriptThing&, bool) (0x0088E030), CThingBuilding::SetIsAvailableForResidency(bool)
//   @ 0x0082E090, the component-map LowerBound @ 0x0040F020, the TC 0x23 village accessor @ 0x007EE540 (manifest
//   "IS_THING_ALIVE<...>" is propagated), CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::Kill(bool) @ 0x004C9B80,
//   CThing::GetScriptThing @ 0x004C7E50 (into the hidden result), CGameScriptThing::CreateNullThing() @ 0x008CFF40.
// Layout: CThing flags +0x6C (bit 6 = building), UsingComponents +0x20, component map +0x44, dead flags +0x91 bit 0,
//   home building pointer +0x168 and second residence pointer +0x170 (CIntelligentPointer, 8 bytes); the village's
//   resident list (STLport list of CIntelligentPointer<CThing>) at +0x2C.
// Shape: the member pointers are reached through inline accessors (`lea ecx,[eax+N]`); a null or dead resident `continue`s without advancing (as retail: the iterator is only advanced on the
//   non-matching path, and reset to begin() after each kill).
#define FABLE_RETAIL_CTHINGBUILDING_SETISAVAILABLEFORRESIDENCY_DECL
#include "fable_compiler.h"
class CThing;
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
struct SResidentNode {
    SResidentNode*          _M_next;
    SResidentNode*          _M_prev;
    CIntelligentPointer<CThing> _M_data;                    // +0x08
};
struct CResidentList {
    SResidentNode* _M_node;
};
struct CVillage_Retail {
    unsigned char _pad00[0x2c];
    CResidentList Residents;                            // +0x2C
};
class CTCVillage;
class CTCVillageMember { public:
    CTCVillage* GetPVillage() const;   // 0x007EE540 (Ego_r.pdb ?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ)
};
struct CTCVillageMember_Retail {  };   // 0x007EE540
struct CTCBase_Retail;
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap_Retail;
class CScriptThing;
class CThing { public:
    unsigned char           _pad00[0x20];
    unsigned long           m_presentBits[9];       // +0x20
    CInterfaceMap_Retail    m_interfaces;           // +0x44
    unsigned char           _pad54[0x18];
    unsigned char           m_flags;                // +0x6C (bit 6 = building)
    unsigned char           _pad6d[0x24];
    unsigned char           m_dead : 1;             // +0x91 bit 0
    unsigned char           m_91_1 : 7;
    unsigned char           _pad92[0xd6];
    CIntelligentPointer<CThing> HomeBuilding;           // +0x168
    CIntelligentPointer<CThing> OtherResidence;         // +0x170
    unsigned long HasInterface(long interfaceType) const { return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)); }
    FABLE_FORCEINLINE CTCBase_Retail* GetInterface(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap_Retail* map = &m_interfaces;
        CInterfaceMap_Retail::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return ((CTCBase_Retail*)it->second);
    }
    CIntelligentPointer<CThing>& GetHomeBuilding() { return HomeBuilding; }
    CIntelligentPointer<CThing>& GetOtherResidence() { return OtherResidence; }
    void Kill(bool flag);                               // 0x004C9B80
    CScriptThing GetScriptThing() const;                      // 0x004C7E50
};
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
class CGameScriptThing : public CScriptThing {      // Ego_r.pdb: CGameScriptThing derives from CScriptThing
public:
    static CScriptThing __fastcall CreateNullThing(); // 0x008CFF40 (?CreateNullThing@CGameScriptThing@@SI?AVCScriptThing@@XZ)
};

#define VPAD1(a) virtual void a();
#define VPAD2(a) VPAD1(a##0) VPAD1(a##1)
#define VPAD4(a) VPAD2(a##0) VPAD2(a##1)
#define VPAD8(a) VPAD4(a##0) VPAD4(a##1)
#define VPAD16(a) VPAD8(a##0) VPAD8(a##1)
#define VPAD32(a) VPAD16(a##0) VPAD16(a##1)
#define VPAD64(a) VPAD32(a##0) VPAD32(a##1)
#define VPAD128(a) VPAD64(a##0) VPAD64(a##1)
#define VPAD256(a) VPAD128(a##0) VPAD128(a##1)
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#include "engine/CThingBuilding.h"

CScriptThing CGameScriptInterface::SetResidency(const CScriptThing& building, bool resident)
{
    CThing* evictedTo = 0;
    if (building.IsAlive()) {
        CThing* house = ((CThing*)building.GetPThing());
        if (house->m_flags & 0x40) {
            OverrideAutomaticHouseLocking(building, !resident);
            ((CThingBuilding*)house)->SetIsAvailableForResidency(resident);
            if (!resident && house->HasInterface(0x23)) {
                CResidentList& residents = ((CVillage_Retail*)((CTCVillageMember*)(((CTCVillageMember_Retail*)house->GetInterface(0x23))))->GetPVillage())->Residents;
                SResidentNode* it = residents._M_node->_M_next;
                while (it != residents._M_node) {
                    CIntelligentPointer<CThing>& resident = it->_M_data;
                    if (!resident.GetPItem() || resident.GetPItem()->m_dead)
                        continue;
                    if (resident.GetPItem()->GetHomeBuilding().GetPItem() == house) {
                        if (resident.GetPItem()->GetOtherResidence().GetPItem()) {
                            ((CThingBuilding*)(resident.GetPItem()->GetOtherResidence().GetPItem()))->SetIsAvailableForResidency(false);
                            evictedTo = resident.GetPItem()->GetOtherResidence().GetPItem();
                        }
                        resident.GetPItem()->Kill(true);
                        it = residents._M_node->_M_next;
                    } else
                        it = it->_M_next;
                }
            }
        }
    }
    if (evictedTo)
        return evictedTo->GetScriptThing();
    return CGameScriptThing::CreateNullThing();
}