// public: bool __thiscall CThingFilter_HasTrackName::operator()(CThingTrackNode const &) const
// Leaf: ??RCThingFilter_HasTrackName@@QBE_NABVCThingTrackNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A7F30, length 60 bytes (+ int3 padding).
// Callees: Compare @ 0x00411570 (`__fastcall(a, b)`, 0 when equal).
// Layout: PDB CThingFilter_HasScriptData { CCharString Data; } (+0). The thing-side string sits at +0xE8 of the argument
// (a CThing-derived class in retail; local model). CCharString is one pointer to {chars +0, length +4} (landed model
// of 0x00A14EE0).
// Shape: the landed inline `operator==` (same block -> true; a null block -> false; lengths differ -> false; else
// `Compare(a, b) == 0` as `neg ; sbb al,al ; inc al`).
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKGLOBALDEFINITION
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_DRAW
#include "fable_string.h"
#include "engine/CGlobalDef.h"
#include "engine/CThingTrackNode.h"
#include "engine/CThingFilter_HasTrackName.h"

bool CThingFilter_HasTrackName::operator()(const CThingTrackNode& node) const
{
    return node.PeekTrackName() == TrackName;
}
