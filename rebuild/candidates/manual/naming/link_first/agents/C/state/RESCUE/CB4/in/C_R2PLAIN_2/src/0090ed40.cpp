// CIntelligentPointer<const CMessageEvent>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCMessageEvent@@@@QAE@PBVCMessageEvent@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/90/CIntelligentPointer_CIntelligentPointer_0090ed40.cpp: the constructor stores vtable 0x0128B0C0, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCMessageEvent@@@@` = CIntelligentPointer<const CMessageEvent>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090ED40, 32 bytes.
// Model: the shared engine/CIntelligentPointer.h (retail branch), as the landed deleting destructor 0x008FEB21 of the same instantiation.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMESSAGEEVENT
#include "fable_string.h"
#include "engine/CMessageEvent.h"
#include "engine/CIntelligentPointer.h"
class CMessageEvent;
// Fidelity: scaffolding, not retail: the deleting destructor of this instantiation (0x008FEB21) is compiled for size, the other members for speed; VC7.1 gives
// the generated function the mode in force when it reads the next declaration (as engine/CIntelligentPointer.h does for its owners).
template<> inline CIntelligentPointer<const CMessageEvent>::~CIntelligentPointer() { }
template<> inline CIntelligentPointer<const CMessageEvent>::CIntelligentPointer();
#pragma optimize("s", on)
template<> inline CIntelligentPointer<const CMessageEvent>::CIntelligentPointer() { }
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<const CMessageEvent>) == 8);
#pragma optimize("", on)

template CIntelligentPointer<const CMessageEvent>::CIntelligentPointer(const CMessageEvent*);
