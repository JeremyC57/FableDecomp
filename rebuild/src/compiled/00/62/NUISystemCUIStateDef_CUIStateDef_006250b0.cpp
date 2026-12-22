// NUISystem::CUIStateDef::CUIStateDef(const CUIStateDef& other) -- copy constructor: the inlined CParentDefClassBase copy (CDefClassBase copy, InstantiationName, SubDefInfoMap vector + Dirty), own vtable, then the graphic index, state-change flag/type, position, zoom, colour, update time, the ChildrenNotAffected vector and the linear-change flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006250B0, length 157 bytes (padded to 160), `ret 4`.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C, the SubDefInfo vector copy ctor
// @ 0x0046EECF, vector<unsigned long> copy ctor @ 0x00535470.
// Vtables: 0x01230CBC (CParentDefClassBase, the inlined base's store) then 0x0125871C (NUISystem::CUIStateDef, see the
// landed dtor 0x00624DC0).
// Layout (retail; def classes are byte packed, CParentDefClassBase 0x39 bytes (the CVectorMap is 16 bytes default packed) then 4-aligned members, i.e. PDB - 4):
// InstantiationName +0x25, SubDefInfoMap +0x29 (Dirty +0x36), GraphicIndex +0x3c, StateChangeFlag +0x40,
// StateChangeType +0x44, Position +0x48, Zoom +0x50, Colour (CRGBFloatColour) +0x58, UpdateTime +0x68,
// ChildrenNotAffected +0x6c (12-byte vector), LinearChange +0x78.
// Leaf: ??0CUIStateDef@NUISystem@@QAE@ABV01@@Z
// B_SH_SORT_SKELMORPH (2026-12-22): the row-local def-class model is replaced by engine/NUISystem_CUIStateDef.h; its copy of 0x0046EE98 equals the home. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_PARENTDEF_ORIGINAL_COPY_BODY_PASS33
#define FABLE_RETAIL_CPARENTDEFCLASSBASE_SUBDEF_MAP_COPY_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
namespace NUISystem {
CUIStateDef::CUIStateDef(const CUIStateDef& other)
    : CParentDefClassBase(other), GraphicIndex(other.GraphicIndex), StateChangeFlag(other.StateChangeFlag),
      StateChangeType(other.StateChangeType), Position(other.Position), Zoom(other.Zoom), Colour(other.Colour),
      UpdateTime(other.UpdateTime), ChildrenNotAffected(other.ChildrenNotAffected), LinearChange(other.LinearChange)
{
}
}
namespace {
// Fidelity: scaffolding, not retail: with a local object destroyed in this TU, VC7.1 expands ~CUIStateDef in the pick-any
// `??_G` copy that the vtable pulls in, as the home 0x00625160 has it (70 bytes; 30 without). Internal to this TU; never called.
void CopyLocal(const NUISystem::CUIStateDef& other) { NUISystem::CUIStateDef local(other); }
}
