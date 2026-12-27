// CCreatureAction_BriarRoseConcentrateInto::CCreatureAction_BriarRoseConcentrateInto(const CCreatureAction_BriarRoseConcentrateInto&) -- copy constructor: base CCombatActionBase(other), own vtable (0x01287904), Imposter copied, PTarget copy-constructed via GetPItem/SetPItem
// Leaf: ??0CCreatureAction_BriarRoseConcentrateInto@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E8D60, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (the inline
// CIntelligentPointer copy constructor, as in the landed 0x008C3D10 shape; its vtable 0x01238C6C)
// Shape: the implicit memberwise copy: base copy out of line, vtable, the Imposter byte (`mov al`), then the
// pointer member's inline copy constructor (its address in edi). The manifest label "CCreatureAction_ActivateQuest"
// is rejected: the vtable stored is CCreatureAction_BriarRoseConcentrateInto's (rtti-vtables.tsv).
// The retail layout is byte-packed (bool members followed by unaligned dwords/vectors: +0x115, +0x125...), as the
// PDB-derived engine headers also declare (#pragma pack(push, 1)); the pragma here reproduces that real layout.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_BRIARROSECONCENTRATEINTO
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO_CONSTRUCTORS
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BriarRoseConcentrateInto.h"
CCreatureAction_BriarRoseConcentrateInto::CCreatureAction_BriarRoseConcentrateInto(const CCreatureAction_BriarRoseConcentrateInto& other)
    : CCombatActionBase(other)
    , Imposter(other.Imposter)
    , PEnemy(other.PEnemy)
{
}
