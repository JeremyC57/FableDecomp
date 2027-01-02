// CEngine::Release() -- deletes the engine through its virtual destructor (slot 0)
// Leaf: ?Release@CEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B23990; slot 3 of the class table 0x012A0F3C.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CIENGINE_INHERITED_VALIDATE
#define FABLE_RETAIL_CIENGINE_CTOR
#define FABLE_RETAIL_CIENGINE_INLINE_DTOR
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#define FABLE_RETAIL_CENGINE_TYPED_MEMBERS
#include "fable_string.h"
#include "engine/CInitBaseClass.h"
#include "engine/CEngine.h"

void CEngine::Release()
{
    delete this;
}
