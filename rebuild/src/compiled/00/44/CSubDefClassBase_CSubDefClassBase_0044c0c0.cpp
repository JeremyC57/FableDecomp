// CSubDefClassBase::CSubDefClassBase() -- the definition base's constructor expanded, then this class's table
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
// Linkage: an inline function of engine/CSubDefClassBase.h. Fable.exe has this body expanded in 0x007D10C0, 0x007D10F0 and 0x007D26E0 and calls it elsewhere, so this row holds the pick-any copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#include "engine/CSubDefClassBase.h"

namespace {
// Scaffolding, not retail: a class below it, whose creation makes VC7.1 write the constructor (novtable: it leaves no class table of its own).
class __declspec(novtable) CAnySubDefClass : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext& context);
    virtual void Copy(const CDefClassBase* other);
    virtual unsigned long GetSizeofClass();
};
void* MakeOne() { return new CAnySubDefClass; }
}
