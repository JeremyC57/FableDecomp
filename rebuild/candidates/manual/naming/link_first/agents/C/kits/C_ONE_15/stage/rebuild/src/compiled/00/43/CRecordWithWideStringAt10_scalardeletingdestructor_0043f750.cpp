// NPlayerGui::CStatBar::CChangeText::`scalar deleting destructor'(unsigned int flags) -- destroys the CWideString member at +0x10, frees the object when bit 0 is set
// Leaf: ??_GCChangeText@CStatBar@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe @ 0x0043F750, 33 bytes, `ret 4`; one caller, the STLport list<T>::erase at 0x00655A52, which
// destroys a node's value (+8) through it with flags 0 before freeing the node. Catalog label
// CLandscapeBackgroundPatch::`vector_deleting_destructor' is wrong (no array loop, no vptr). Body: ~CWideString (0x0099B510) on
// +0x10, then `operator delete(this)` (0x00BFE9BC) when (flags & 1); returns this.
// Name: the list it is erased from is std::list<NPlayerGui::CStatBar::CChangeText>; no vptr and no other non-trivial member.
// Shape: a class whose only non-trivial member is the CWideString (user-declared, non-virtual destructor); `delete` on it makes
// VC7.1 emit the scalar deleting destructor, as retail did.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXTS
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
void DeleteChangeText(NPlayerGui::CStatBar::CChangeText* p)                 // emission helper, not a retail function
{
    delete p;
}