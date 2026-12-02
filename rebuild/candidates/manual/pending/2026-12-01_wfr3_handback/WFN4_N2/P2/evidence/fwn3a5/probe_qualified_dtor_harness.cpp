// Leaf: ??_GCSubDefClassBase@@UAEPAXI@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSubDefClassBase.h"
namespace {
void EmitCSubDefClassBaseDeletingDestructor(CSubDefClassBase* p)
{
    p->CSubDefClassBase::~CSubDefClassBase();
}
}
