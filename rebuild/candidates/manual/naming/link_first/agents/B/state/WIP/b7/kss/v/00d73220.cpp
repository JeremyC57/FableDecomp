// NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::CHTG_Executioner(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script constructor: CEntityScriptBase(*parent.Game, me), ParentClass = &parent, an empty AudienceMembers, then PMasterData = data
// Leaf: ??0CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D73220, 67 bytes, thiscall, `ret 0Ch`, returns this.
// Identity (probable): stores the entity vtable 0x012D29B8 (after CEntityScriptBase's 0x012C3224); called only from the class's
//   Alloc (call at 0x00D731C1); the factory call at 0x00D731C1 sits in the CQ_HangingTreeGoodScript code; Ego_r.pdb CHTG_Executioner is that script's entity class with a vector (AudienceMembers, vector<CScriptThing>) after PMasterData. FableWin.pdb ??0CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me).
// Shape (family K068, representative 0x00D73220): the PDB constructor: base and ParentClass in the init list, the STLport
//   vector's inline default constructor (three zero stores after the vtable store), PMasterData assigned in the body.
// Port (link names, 00D732C0): the row-local owner, vector and entity models are gone; the entity is the one of engine/CQ_HangingTreeGoodScript.h
//   (opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS, as in the landed Alloc of this class). The unit now emits the class table with
//   retail's slots and the deleting destructor 0x00D732C0, which is an include row of this one.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // retail calls ~vector<CScriptThing> 0x008AC970
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
#include "engine/CQ_HangingTreeGoodScript.h"

NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::CHTG_Executioner(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
