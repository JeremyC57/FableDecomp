// Leaf: ??0CAbilityTrackDef@@QAE@ABV0@@Z
#pragma optimize("s", on)
// CAbilityTrackDef::CAbilityTrackDef(const CAbilityTrackDef&) -- copy constructor: base CParentDefClassBase(other), own vtable, a dword at +0x3c, a vector<CAbilityTrackLevelDef> at +0x40 (out-of-line copy ctor), a dword at +0x4c
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004786CF, length 51 bytes.
// Pragma: #pragma optimize("s", on) -- the def module is size-optimised (one register for every copy pair).
// Callees: CParentDefClassBase::CParentDefClassBase(const&) @ 0x0046EE98,
//          vector<CAbilityTrackLevelDef>::vector(const vector&) @ 0x0047876B (12-byte retail vector at +0x40).
// Vtable 0x0123649C = CAbilityTrackDef (rtti-vtables.tsv). Members copied in declaration order:
// the dword before the vector, the vector by its copy constructor (this = &Abilities, the source
// member's address pushed), then the dword after it. Retail CParentDefClassBase is 0x3c bytes
// (engine/CParentDefClassBase.h).
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
#define FABLE_RETAIL_CABILITYTRACKDEF_MEMBERS          // the out-of-line destructor 0x00478722 and slots 18 to 20
#define FABLE_RETAIL_CABILITYTRACKDEF_COPY_CTOR_DECL
#include "engine/CAbilityTrackDef.h"

namespace std { template<> vector<CAbilityTrackLevelDef>::vector(const vector<CAbilityTrackLevelDef>&); }   // 0x0047876B, out of line

CAbilityTrackDef::CAbilityTrackDef(const CAbilityTrackDef& other)
    : CParentDefClassBase(other)
    , ExperienceStat(other.ExperienceStat)
    , Abilities(other.Abilities)
    , MaxedOutDescription(other.MaxedOutDescription)
{
}