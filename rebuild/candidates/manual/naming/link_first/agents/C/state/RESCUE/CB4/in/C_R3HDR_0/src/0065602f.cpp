// struct std::_List_node<class NPlayerGui::CStatBar::CChangeText> * __thiscall std::list<class NPlayerGui::CStatBar::CChangeText, class std::allocator<class NPlayerGui::CStatBar::CChangeText>>::_M_create_node(class NPlayerGui::CStatBar::CChangeText const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065602F, oracle length 33 bytes.
// Leaf: ?_M_create_node@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@IAEPAU?$_List_node@VCChangeText@CStatBar@NPlayerGui@@@2@ABVCChangeText@CStatBar@NPlayerGui@@@Z
// Caller: the list's insert 0x00656239. Callees: malloc and the copy constructor of CChangeText 0x0065564B (the 0x24-byte element at +0x08).
#pragma optimize("s", on)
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
// CChangeText is a protected member class of CStatBar: the typedef only gives the instantiation access to the type.
template std::_List_node<NPlayerGui::CStatBar::CChangeText > * std::list<NPlayerGui::CStatBar::CChangeText, std::allocator<NPlayerGui::CStatBar::CChangeText > >::_M_create_node(NPlayerGui::CStatBar::CChangeText const &);
