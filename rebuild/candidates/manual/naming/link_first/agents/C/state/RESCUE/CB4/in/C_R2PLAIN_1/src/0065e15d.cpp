// CIntelligentPointer<CThingTrackNode>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingTrackNode@@@@QAE@PAVCThingTrackNode@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/65/CIntelligentPointer_CIntelligentPointer_0065e15d.cpp: the constructor stores vtable 0x0125A89C, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingTrackNode@@@@` = CIntelligentPointer<CThingTrackNode>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E15D, 31 bytes.
// Model: the shared engine/CIntelligentPointer.h (retail branch), as the landed deleting destructor 0x0065E17C of the same instantiation.
#pragma optimize("s", on)   // size-optimised TU: push dword ptr [esp+8]
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThingTrackNode.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<CThingTrackNode>::CIntelligentPointer(CThingTrackNode*);
