// CRumbleDef::~CRumbleDef() -- the compiler-generated destructor of CRumbleDef: QuakeDurations (+0x34) then QuakeIntensities (+0x28) (reverse declaration order), then the inline CDefPointeeBase::~CDefPointeeBase() (its vptr store) and a tail jump to CResource::~CResource()
// Leaf: ??1CRumbleDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E32C2, 33 bytes, thiscall, tail `jmp`.
// Identity: CRumbleDef -- proven; evidence: its only caller is the scalar deleting destructor 0x004E32A6 in slot 0 of vtable 0x0124273C
//   (RTTI .?AVCRumbleDef@@ : CSubDefClassBase, CDefClassBase, CDefPointeeBase, CResource, CIVCountedPointeeBase); FableWin.pdb names ??1CRumbleDef@@UAE@XZ; members per Ego_r.pdb CRumbleDef (Ego_r.pdb +0x28 / +0x38, retail +0x28 / +0x34 with 12-byte STLport maps).
// Label: the manifest's "~CAIStateGroup_HoverHornetQueen" is propagated across byte-identical bodies (no CAIStateGroup_HoverHornetQueen is involved
//   except at 0x00903383).
// Callees: the _Rb_tree destructors of map<EQuakeLength, float> @ 0x004DD5EE and map<EQuakeStrength, float> @ 0x004DD5AD (~map is expanded), CResource::~CResource @ 0x009FC550 (tail jmp).
// Shape: no vptr store of CRumbleDef's own (the destructor is implicit: VC7.1 stores the vptr only in user-written destructors);
//   the members' destructors run in reverse order, then CDefPointeeBase's inline user-written destructor stores vtable 0x01230BA0
//   (RTTI .?AVCDefPointeeBase@@) and the call to CResource::~CResource() becomes the tail `jmp`. A size-optimised TU (odd addresses, no
//   16-byte alignment): `#pragma optimize("s", on)`. The class is destroyed once (DestroyOne) so
//   that the destructor is emitted.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRUMBLEDEF_MAPS
#define FABLE_RETAIL_CRUMBLEDEF_VIRTUALS
#include "stlport/fable_map.h"
#include "engine/CSubDefClassBase.h"
#include "engine/NCreatureActionEvents.h"   // EQuakeStrength, EQuakeLength
#include "engine/CRumbleDef.h"
#pragma optimize("s", on)
extern template std::_Rb_tree<EQuakeStrength, std::pair<const EQuakeStrength, float>, std::_Select1st<std::pair<const EQuakeStrength, float> >, std::less<EQuakeStrength>, std::allocator<std::pair<const EQuakeStrength, float> > >::~_Rb_tree();   // 0x004DD5AD
extern template std::_Rb_tree<EQuakeLength, std::pair<const EQuakeLength, float>, std::_Select1st<std::pair<const EQuakeLength, float> >, std::less<EQuakeLength>, std::allocator<std::pair<const EQuakeLength, float> > >::~_Rb_tree();                 // 0x004DD5EE
namespace {
void DestroyOne(CRumbleDef* object) { object->CRumbleDef::~CRumbleDef(); }
}
