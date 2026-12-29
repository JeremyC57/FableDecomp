// CIntelligentPointer<const CMessageEvent>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@$$CBVCMessageEvent@@@@QAE@PBVCMessageEvent@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/90/CIntelligentPointer_CIntelligentPointer_0090ed40.cpp: the constructor stores vtable 0x0128B0C0, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@$$CBVCMessageEvent@@@@` = CIntelligentPointer<const CMessageEvent>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090ED40, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENT
#include "engine/CMessageEvent.h"
#define FABLE_SIZE_OWNER_POINTEE const CMessageEvent
#define FABLE_SIZE_OWNER_POINTEE_DECLARED
#include "engine/CIntelligentPointer_SizeOwner.inl"   // the scalar deleting destructor that the table asks for is compiled for size
template CIntelligentPointer<const CMessageEvent>::CIntelligentPointer(const CMessageEvent*);
