// NGraphicAppearance::CTCGraphicAppearance::CatchMessage(const NTCMessages::CMessageOnSetThingOwner& message) -- unless the appearance def overrides its lighting channel, take the new owner's lighting channel (carried things included) and pass it to every live owned thing's appearance
// Retry 10b (getsw sweep, FIXES B-15): the base def is read through an inline getter `GetBaseDef()`; the plain member read gives the parked register/scheduling difference.
// Leaf: ?CatchMessage@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCMessageOnSetThingOwner@NTCMessages@@@Z
// Link-first (strong-copy rows, 2026-12-22): GetSubDef<CAppearanceDef> 0x0042B0A2 is the shared template of engine/CDefinitionManager.h under its PDB
//   name, body visible, where the row defined its own strong CThingBaseDef / CDefClassBase member; the def classes come from the shared headers.
// Identity (agentFAM06): Ego_r.pdb / FableWin.pdb ?CatchMessage@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCMessageOnSetThingOwner@NTCMessages@@@Z;
//   the only caller is NGraphicAppearance::CTCGraphicAppearance::HandleMessage 0x004C01E0 (bound to this spelling). Source unchanged
//   but for the full leaf. Catalog CIVCountedPointer_Attach was a placeholder.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
//
// Retail 0x004BFD10, 272 bytes incl. padding (`ret 4`). Ego_r.pdb `?CatchMessage@CTCGraphicAppearance@NGraphicAppearance@@
// QAEXABVCMessageOnSetThingOwner@NTCMessages@@@Z` (the only CatchMessage of the class taking a thing message with an owner).
// Callees: CDefClassBase::GetSubDef<CAppearanceDef>(CDefPointer<const CAppearanceDef>*) const @ 0x0042B0A2 on the parent's
// base def, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (the owner's CTCGraphicAppearance, type 0x5B = bit
// 27 of +0x28) and the const copy @ 0x004365B0 (the parent's owned-things component, type 0x21 = bit 1 of +0x24),
// CTCGraphicAppearance::SetLightingChannel(const CEnginePrimitiveThemeChannelDesc&, bool, bool) @ 0x004BFB40 (twice),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, the def's virtual slot 1 (release to zero). The GetSubDef body above the
// function is a same-TU stand-in (see its comment; CCharString 0x0099EBF0/0x0099EAE0 and GetPDefFromGlobalIndex 0x009ADA10
// are its callees, not this function's).
// Layout: retail CAppearanceDef OverrideLightingChannel +0x56 (PDB +0x5a, the def base 4 bytes smaller); the message's new
// owner +4 (landed ctor 0x007E8310); retail CThing bitset +0x20, interface map +0x44, base def +0x70, dead bit +0x91,
// graphic appearance +0x64; the type-0x21 component's owned-thing list header +0xc (STLport list of CIntelligentPointer<CThing>).
// Shape: the sub-def out pointer is a zeroed CDefPointer local released at the end through the pointee's inline Release
// (`dec [ecx+4] ; jne`); the owner's channel is a reference local (ebp) shared by both calls; each owned thing is read with
// ONE GetPItem; the parent's lookup goes through a const thing (const LowerBound).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#include "engine/CAnimFilterNoGroup.h"
#include "engine/CDefinitionManager.h"
class CTCBase;
namespace NGraphicAppearance { class CTCGraphicAppearance; }


enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                         // +0x20
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned char _pad54[0x10];
    NGraphicAppearance::CTCGraphicAppearance* PGraphicAppearance;   // +0x64
    unsigned char _pad68[0x70 - 0x68];
    CDefPointer<const CThingBaseDef> PBaseDef;                                // +0x70 CDefPointer<CThingBaseDef const>::Object
    const CDefPointer<const CThingBaseDef>& GetBaseDef() const { return PBaseDef; }
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Flags91;                                  // +0x91 bit 0 Dead
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};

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
struct SOwnedThingNode {                                    // STLport list node of CIntelligentPointer<CThing>
    SOwnedThingNode*        _M_next;
    SOwnedThingNode*        _M_prev;
    CIntelligentPointer<CThing> _M_data;                        // +0x08
};
struct CTCOwnedThings {                                     // the type-0x21 component (owner side of owned entities)
    unsigned char    _pad00[0x0c];
    SOwnedThingNode* OwnedThings;                           // +0x0c list header
};

class CEnginePrimitiveThemeChannelDesc { public:                   // one dword
    unsigned long Channel;
};

namespace NTCMessages {
class CMessageOnSetThingOwner { public:
    virtual void v00();
    CThing* NewOwner;                                       // +0x04
};
}

namespace NGraphicAppearance {

class CTCGraphicAppearance { public:
    void*          __vftable;                               // +0x00 (CTCBase)
    CThing*        ParentThing;                             // +0x04
    unsigned char  _pad08[0x40 - 0x08];
    CEnginePrimitiveThemeChannelDesc LightingChannel;       // +0x40
    void SetLightingChannel(const CEnginePrimitiveThemeChannelDesc& channel, bool includeCarried, bool includeWeapons);   // 0x004BFB40
    void CatchMessage(const NTCMessages::CMessageOnSetThingOwner& message);
};

void CTCGraphicAppearance::CatchMessage(const NTCMessages::CMessageOnSetThingOwner& message)
{
    CDefPointer<const CAppearanceDef> def;
    if (!ParentThing->GetBaseDef()->GetSubDef(&def) || !def->OverrideLightingChannel) {
        CThing* owner = message.NewOwner;
        CTCGraphicAppearance* ownerAppearance;
        if (owner && owner->GetInterface(&ownerAppearance, 0x5b)) {
            const CEnginePrimitiveThemeChannelDesc& channel = ownerAppearance->LightingChannel;
            SetLightingChannel(channel, true, true);
            const CThing* parent = ParentThing;
            CTCOwnedThings* owned;
            if (parent->GetInterface(&owned, 0x21)) {
                for (SOwnedThingNode* node = owned->OwnedThings->_M_next; node != owned->OwnedThings; node = node->_M_next) {
                    CThing* thing = node->_M_data.GetPItem();
                    if (thing && !(thing->Flags91 & 1) && thing->PGraphicAppearance)
                        thing->PGraphicAppearance->SetLightingChannel(channel, true, true);
                }
            }
        }
    }
}

}