// SThingPointerWithFlag_00883180::SThingPointerWithFlag_00883180() -- a {CIntelligentPointer<const CThing> Thing; bool Flag} aggregate: the member pointer is built null, the flag cleared
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00883180, length 31 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem
// @ 0x00A01B90 (called with a null pointer).
// The single vtable store is 0x01238C6C = CIntelligentPointer<CThing const> (rtti-vtables.tsv), and
// no second vtable follows, so the 12-byte object is NOT derived from the pointer: it holds the
// pointer as its first member (its inline constructor is CBaseIntelligentPointer() + vtable +
// SetPItem(0), the same body as the out-of-line 0x004A96F0) and a bool at +8. The manifest's
// "CCombatAbilityUseProjectileWeaponDef" label is propagated; the struct is not in Ego_r.pdb, so
// it is named by its shape and address.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
class CThing;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
class CThing const;


struct SThingPointerWithFlag_00883180 {
    CIntelligentPointer<CThing> Thing;                              // +0
    bool                Flag;                               // +8
    SThingPointerWithFlag_00883180();
};

SThingPointerWithFlag_00883180::SThingPointerWithFlag_00883180()
    : Thing(0)
    , Flag(false)
{
}