// CGameScriptInterface::SetThingAndCarriedItemsNotAffectedByScreenFilter -- set filter bypass on the thing and its carried items
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail008A99F0 length232; genuine native packed intelligent pointer9bytes, base destructorA01C10, VT1238C6C slot0=4A9710.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Donor CThing is quarantined: donor Components+48/lifecycle groups+a1..a4 differ from retail Components+44/LifeFlags+91.
//   Include its actual declaration for provenance; the portable native projection below retains retail field boundaries.
//   Complete native CScriptThing virtual interface: all slots0..78, PDB signatures mapped to actual retail RTTI table1238C8C.
//   Generated engine header flattens vptr; this projection restores its real virtual ABI, with member layout checked against that header.
//   Native PDB CIntelligentPointer holds base8 plus bool1; retail vector stride9 confirms packed layout.
//   Donor environment SpellEffectInterface+1A8C differs from retail+1964. Native projection preserves pointer alignment on host.
//   wfr3 C05: the stand-in CarryingMethods gives way to engine/CTCCarrying.h; Ego_r.pdb ?SetAllCarriedThingsAsBypassFilter@CTCCarrying@@QAEXPAX@Z (0x006A2520, type 70).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008a99f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetThingAndCarriedItemsNotAffectedByScreenFilter@CGameScriptInterface@@UBEXAAVCScriptThing@@PAX@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_GETALLCARRIEDTHINGS
#define FABLE_RETAIL_CTCCARRYING_SETBYPASSFILTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"

#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::SetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing& script, void* key) const
{
    typedef NScreenEffect::CScreenEffectPriorityStack Stack;
    CThing* thing = script.GetPThing();
    Stack::ThingGraphicArgPassers entries;
    entries.push_back(Stack::CThingGraphicArgPasser(thing, true));
    World->GetEnvironment().GetSpellEffectInterpolator().ScreenFilterSetFlags(entries, key);
    CTCCarrying* carrying;
    if (thing->GetTC(&carrying))
        carrying->SetAllCarriedThingsAsBypassFilter(key);
}
