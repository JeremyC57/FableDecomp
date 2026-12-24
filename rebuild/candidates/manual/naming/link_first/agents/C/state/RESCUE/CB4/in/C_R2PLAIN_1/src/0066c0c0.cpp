// CIntelligentPointer<CThingSoundEmitter>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingSoundEmitter@@@@QAE@PAVCThingSoundEmitter@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/66/CIntelligentPointer_CIntelligentPointer_0066c0c0.cpp: the constructor stores vtable 0x0125B1B8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingSoundEmitter@@@@` = CIntelligentPointer<CThingSoundEmitter>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066C0C0, 32 bytes.
// Model: the shared engine/CIntelligentPointer.h (retail branch), as the landed deleting destructor 0x0066C0E0 of the same instantiation.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThingSoundEmitter.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<CThingSoundEmitter>::CIntelligentPointer(CThingSoundEmitter*);
