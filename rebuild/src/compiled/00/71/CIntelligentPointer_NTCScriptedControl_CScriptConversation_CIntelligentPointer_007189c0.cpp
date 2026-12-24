// CIntelligentPointer<NTCScriptedControl::CScriptConversation>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCScriptConversation@NTCScriptedControl@@@@QAE@PAVCScriptConversation@NTCScriptedControl@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/71/CIntelligentPointer_CIntelligentPointer_007189c0.cpp: the constructor stores vtable 0x01265804, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCScriptConversation@NTCScriptedControl@@@@` = CIntelligentPointer<NTCScriptedControl::CScriptConversation>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x007189C0, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
namespace NTCScriptedControl { class CScriptConversation; }
template <class T> CIntelligentPointer<T>::CIntelligentPointer(T* pointer) { SetPItem((CBaseObject*)pointer); }
template CIntelligentPointer<NTCScriptedControl::CScriptConversation>::CIntelligentPointer(NTCScriptedControl::CScriptConversation*);
