// NThingShot::CTCShotDefinitionBase::IsDecapitate() const -- the flag Decapitate
// Leaf: ?IsDecapitate@CTCShotDefinitionBase@NThingShot@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BED80.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_KNOCKDOWN_DECLS
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

bool NThingShot::CTCShotDefinitionBase::IsDecapitate() const { return Decapitate; }
