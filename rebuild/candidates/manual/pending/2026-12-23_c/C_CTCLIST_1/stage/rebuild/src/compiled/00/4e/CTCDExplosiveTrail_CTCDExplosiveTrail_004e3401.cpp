// CTCDExplosiveTrail::CTCDExplosiveTrail(CThing* owner) -- construct the explosive-trail driver: CTCDriverBase(owner), the PTarget intelligent pointer, Timer -1, Terminated false, an empty ComponentTraps list, an empty ThingsToIgnore vector and a null PDef
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E3401, length 80 bytes.
// Leaf: ??0CTCDExplosiveTrail@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
// the list<pair<CIntelligentPointer<CThing>, long>> constructor @ 0x004DB72D (out of line: head = malloc(0x14) linked to
// itself; takes the allocator by const reference). Vtables: CTCDExplosiveTrail @ 0x01242B4C (RTTI),
// CIntelligentPointer<CThing const> @ 0x01237F1C.
// The chunk label "CTCLightningOrb::CTCLightningOrb" is propagated: the vtable stored is CTCDExplosiveTrail's and the only
// caller is its factory (0x004E401E). Layout: PDB CTCDExplosiveTrail (0x3c; retail 0x30 with the 4-byte list and 12-byte
// vector): PTarget +0x0c, Timer +0x14, Terminated +0x18, ComponentTraps +0x1c, ThingsToIgnore +0x20, PDef +0x2c.
// Shape: size-optimised: pass-through `push [ebp+8]`, the default
// allocator temporary of the list constructor homed in the high byte of the dead argument slot (`lea eax,[ebp+0Bh]`; the
// empty allocator has a user constructor, so nothing is stored there), `or [..],-1` for Timer, the bool and the five
// trailing zero stores sharing ebx.
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#define FABLE_RETAIL_VT_CTCDEXPLOSIVETRAIL
class CThing;
#include "engine/CIntelligentPointer.h"
template<> inline CIntelligentPointer<const CThing>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<const CThing>::CIntelligentPointer() {}
#include "engine/CTCDExplosiveTrail.h"
typedef std::allocator<std::pair<CIntelligentPointer<CThing>, long> > CTrapAllocator;
extern template std::_List_base<std::pair<CIntelligentPointer<CThing>, long>, CTrapAllocator>::_List_base(const CTrapAllocator&);        // 0x004DB72D, a call here
// The deleting destructor of the pointer class takes the setting of the function that stores its table; its home 0x0048A4F0 is compiled for speed.
#pragma optimize("s", on)

CTCDExplosiveTrail::CTCDExplosiveTrail(CThing& owner)
    : CTCDriverBase(owner), Timer(-1), Terminated(false)
{
}
