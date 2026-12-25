// CTCDiscovery::SetDiscovered(bool discovered, const CThing* discoverer) -- store the flag and the discoverer (dropped when not discovered)
// Naming (PLAN5 agent A, P4A_B6A): the self takes its Ego_r + FableWin spelling ?SetDiscovered@CTCDiscovery@@QAEX_NPBVCThing@@@Z, as its landed caller 0x009378F0 binds it; was ?SetDiscovered@CTCDiscovery@@QAEX_NPAVCBaseObject@@@Z. The intelligent pointer takes the thing as its CBaseObject base (offset 0, incomplete classes, no code).
// Leaf: ?SetDiscovered@CTCDiscovery@@QAEX_NPBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007509D0, length 90 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::SetPItem @ 0x00A01B90 (x2),
// ::GetPItem @ 0x00A01B50, ::~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x01237F1C = CIntelligentPointer<const CThing>.
// PDB CTCDiscovery (0x18 bytes): Discovered +0x0c, Discoverer (CIntelligentPointer<const CThing>) +0x0d
// (really unaligned: `lea ecx,[esi+0Dh]`; modelled under pack(1)).
// Shape: `ret 8`; the discoverer is cleared only when it is non-null and the flag is false (`jne ; test edi,edi ;
// je ; xor edi,edi`: the explicit `&& discoverer != 0` test is kept); the flag store is scheduled after the
// temporary's `lea`; the pointer goes through an inline CIntelligentPointer<const CThing>(item) temporary and the inline
// operator= (SetPItem(other.GetPItem())), the temporary dies through the out-of-line base destructor.
// Shape: the CIntelligentPointer<const CThing> operator= names the GetPItem() CALL result (`item = other.GetPItem(); SetPItem(item);`), which
//   keeps the member's address (this of SetPItem) after the source's GetPItem call and colours the registers as retail; the
//   inline `SetPItem(other.GetPItem())` form evaluates the inlined member's `this` first.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
class CBaseObject;
class CThing;

#include "engine/CThing.h"
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"


class CTCDiscovery { public:
    virtual void v00();
    unsigned char       _base[0x8];                         // CTCBase: ParentThing +4, flags +8/+9
    bool                Discovered;                         // +0x0c
    CIntelligentPointer<const CThing> Discoverer;                         // +0x0d CIntelligentPointer<const CThing>
    void SetDiscovered(bool discovered, const CThing* discoverer);
};
#pragma pack(pop)

void CTCDiscovery::SetDiscovered(bool discovered, const CThing* discoverer)
{
    if (!discovered && discoverer != 0)
        discoverer = 0;
    Discovered = discovered;
    Discoverer = CIntelligentPointer<const CThing>((const CThing*)((CBaseObject*)discoverer));
}