// CTCPreCalculatedNavigationRoute::CTCPreCalculatedNavigationRoute(CThing* thing) -- CTCBase(thing), own vtable, an empty target intelligent pointer, target UID 0, an empty route
// Leaf: ??0CTCPreCalculatedNavigationRoute@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase_Calls (which bound ??0CTCBase_Calls@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCPreCalculatedNavigationRoute@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0CDF, length 59 bytes; size TU (unaligned entry, pass-through
// `push dword ptr [esp+0Ch]` before `mov esi,ecx`): `#pragma optimize("s", on)`.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite", propagated),
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10. Vtables 0x01242444 = CTCPreCalculatedNavigationRoute,
// 0x01237F1C = CIntelligentPointer (rtti-vtables.tsv).
// Layout = Ego_r.pdb CTCPreCalculatedNavigationRoute (0x30) with the 12-byte retail vector (0x2c): PThingToCalculateRouteTo
// (CIntelligentPointer<const CThing>, 8 bytes) +0x0c, ThingToCalculateRouteToUID (ulong64, 8-aligned) +0x18, Route
// (vector<pair<C2DVector, unsigned char>>) +0x20.
// Shape: the intelligent pointer is the out-of-line base constructor plus its inline vtable store (`lea edi,[esi+0Ch]`
// addressed once); the UID's two words and the vector's three pointers follow as five stores of one `xor eax,eax` register
// (init-list scalar + member object with an inline zeroing constructor, all after the derived vtable store).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;

#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma pack(pop)

struct SRouteNode;                                          // pair<C2DVector, unsigned char>
struct CRetailVector_RouteNode {                            // retail std::vector, 12 bytes
    SRouteNode* _Myfirst;
    SRouteNode* _Mylast;
    SRouteNode* _Myend;
    CRetailVector_RouteNode() : _Myfirst(0), _Mylast(0), _Myend(0) { }
};

class CTCPreCalculatedNavigationRoute : public CTCBase {   // vtable 0x01242444
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCPreCalculatedNavigationRoute();   // 0x004E2BC7, called by the deleting destructor 0x004E2BAB
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
    CIntelligentPointer<const CThing>     PThingToCalculateRouteTo;       // +0x0c
    unsigned __int64        ThingToCalculateRouteToUID;     // +0x18
    CRetailVector_RouteNode Route;                          // +0x20
    CTCPreCalculatedNavigationRoute(CThing& thing);
};

CTCPreCalculatedNavigationRoute::CTCPreCalculatedNavigationRoute(CThing& thing)
    : CTCBase(thing)
    , PThingToCalculateRouteTo()
    , ThingToCalculateRouteToUID(0)
    , Route()
{
}

#pragma optimize("", on)   // the copy of CIntelligentPointer<T>'s deleting destructor gets the setting that Fable.exe has for it; the function above is not affected
