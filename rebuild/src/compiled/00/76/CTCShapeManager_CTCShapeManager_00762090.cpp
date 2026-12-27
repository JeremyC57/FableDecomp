// CTCShapeManager::CTCShapeManager(CThing& thing) -- the shape-manager component: empty shape list, flags cleared, registered in the global shape-manager vector, selection at end()
// Leaf: ??0CTCShapeManager@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00762090, 124 bytes (+int3 pad to 128), `ret 4`, returns this.
// Identity: the vtable it stores, 0x0126A2A4, is .?AVCTCShapeManager@@ (RTTI locator; rtti-vtables.tsv); Ego_r.pdb
//   ??0CTCShapeManager@@QAE@AAVCThing@@@Z. The catalog's "CEngineSubPrimitive2DClockSprite_Vector_PushBack" is an
//   autoname. Only caller 0x004D3C43 (CTCShapeManager::Alloc).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800; std::vector<CTCShapeManager*>::_M_insert_overflow(pos, x,
//   const __true_type&, fill_len, atend) @ 0x00765210 on the global vector @ 0x013BAD80 (its atexit cleanup is
//   0x01229AB0).
// Shape: one zero register (ecx) for the PersistantShapes vector words and the three flag bytes (initialiser list);
//   the body's inline STLport push_back(this): `this` is an rvalue, so its const-ref temporary is stored into the dead
//   `thing` argument slot (`mov [esp+8],esi`) and the growth path's empty __true_type tag is homed on that same slot;
//   the placement-new null test reuses the zero register and finish is re-read after the store. The overflow callee
//   has a same-TU auto_inline(off) body that reads x only through its reference and never touches the tag (GOTCHAS
//   retry 10e/10f), which is what lets VC7.1 put both temporaries on the argument slot. SelectedShape =
//   PersistantShapes.end() is the last body statement.
// Layout: Ego_r.pdb CTCShapeManager with retail 12-byte STLport vectors: CTCBase (vptr, ParentThing +4, ToBeRemoved +8,
//   IsInGlobalUpdateTCs +9), PersistantShapes +0x0C, SelectedShape +0x18, Activated +0x1C, NewShapeActivated +0x1D,
//   LeavingShape +0x1E, ClosedShapeBounds +0x20 (C2DBoxF, no constructor code). Local CTCBase model: engine/CTCBase.h
//   carries the vptr as a data member and no constructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHAPEMANAGER_DRAWSHAPES
#define FABLE_RETAIL_CTCSHAPEMANAGER_ONSERIALISE
#define FABLE_RETAIL_CTCSHAPEMANAGER_VSLOTS
#define FABLE_RETAIL_CTCSHAPEMANAGER_CTOR
#define FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCShapeManager.h"

CTCShapeManager::CTCShapeManager(CThing& thing)
    : CTCBase(thing), Activated(false), NewShapeActivated(false), LeavingShape(false)
{
    RegisteredInstantiations.push_back(this);
    SelectedShape = PersistantShapes.end();
}
