// CTCFireheartMinigame::~CTCFireheartMinigame() -- the implicit destructor: PDef, the vector Handles and ScriptData in turn, then the CTCBase destructor by a tail jump
// Leaf: ??1CTCFireheartMinigame@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E7ED0, length 163 bytes (tail `jmp` to the base destructor). The only caller is the deleting destructor 0x007E7EB0,
//   slot 0 of vtable 0x012709CC (CTCFireheartMinigame, rtti-vtables.tsv). Both PDB name sets have the name.
// Callees: the def's virtual Delete (slot 1), each CEnginePrimitiveHandle's virtual destructor (slot 0 with 0), free 0x00BFEA14 (the vector block), the counted block's
//   delete function and operator delete 0x00BFE9BC, CBaseObject::~CBaseObject 0x0099A430, CTCBase::~CTCBase 0x00686830.
// Layout: engine/CTCFireheartMinigame.h (Ego_r.pdb names): ScriptData +0x78, Handles +0x8C, PDef +0x98.
// Shape: no store of the class's own vtable, which is what VC7.1 emits for an implicit destructor; the scripted-thing handle has one too, so the only vtable stored is
//   CScriptGameResourceObjectBase's (0x0126008C) right before ~CBaseObject.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object by name, so that VC7.1 emits the implicit destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFireheartMinigameDef.h"
#include "engine/CTCFireheartMinigame.h"

namespace {
void EmitCTCFireheartMinigameDestructor(CTCFireheartMinigame* p)
{
    p->CTCFireheartMinigame::~CTCFireheartMinigame();
}
}
