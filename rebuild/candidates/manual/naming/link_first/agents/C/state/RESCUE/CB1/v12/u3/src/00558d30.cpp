// Leaf: ??_GCNavButton@NUISystem@@UAEPAXI@Z
#define FABLE_RETAIL_CNAVBUTTON_VTABLE
#include "engine/NUISystem_CNavButton.h"
namespace NUISystem {
// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CNavButton* component)
{
    component->CNavButton::~CNavButton();
}
}
