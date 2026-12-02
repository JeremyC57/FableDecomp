// CSubDefClassBase::CSubDefClassBase() -- the definition's default constructor: CResource, the def base defaults, the vtable
// Leaf: ??0CSubDefClassBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C0C0, 29 bytes, thiscall, plain `ret`.
// Identity (proven): stores vtable 0x01231D54 (RTTI .?AVCSubDefClassBase@@); Ego_r.pdb CSubDefClassBase: no members of its own (the base
//   of the sub-definitions: CSmashableDef, COpinionOfHeroDef, CActionUseDef ... call it). Name: Ego_r.pdb ??0CSubDefClassBase@@QAE@XZ.
// Callees: CResource::CResource() 0x009FBEC0.
// Header port (wfn4 F-WN3A-5, owner of the Option S thin row 0x0044F620): the out-of-line constructor engine/CSubDefClassBase.h declares
//   (0x0044C0C0), over the inline private CDefClassBase() of engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE_CTORS with the
//   CTOR_SUBDEF_FRIEND opt-in: PDefManager 0, the three flag bits cleared; its CDefPointeeBase / CDefClassBase vftable stores are dead
//   under this class's and drop out). Was a row-local CResource / CDefClassBase / CSubDefClassBase model. Its vftable store makes VC7.1
//   emit ??_7CSubDefClassBase@@6B@ and with it the pick-any ??_GCSubDefClassBase@@UAEPAXI@Z (the header's inline destructor).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#include "engine/CSubDefClassBase.h"
CSubDefClassBase::CSubDefClassBase()
{
}
