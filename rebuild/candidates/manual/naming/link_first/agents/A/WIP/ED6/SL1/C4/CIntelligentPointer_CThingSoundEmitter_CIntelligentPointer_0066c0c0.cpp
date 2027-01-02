// CIntelligentPointer<CThingSoundEmitter>::CIntelligentPointer(T* item) -- smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??0?$CIntelligentPointer@VCThingSoundEmitter@@@@QAE@PAVCThingSoundEmitter@@@Z
// Renamed (fistp2, 2026-10-24) from CIntelligentPointer::CIntelligentPointer @ 00/66/CIntelligentPointer_CIntelligentPointer_0066c0c0.cpp: the constructor stores vtable 0x0125B1B8, whose RTTI type descriptor (read from the exe) is `.?AV?$CIntelligentPointer@VCThingSoundEmitter@@@@` = CIntelligentPointer<CThingSoundEmitter>; body = CBaseIntelligentPointer() @ 0x00A01B10 then the vtable then SetPItem(argument) @ 0x00A01B90; the manifest's rtti-vtables.tsv lists the vtable as CIntelligentPointer without the template argument
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066C0C0, 32 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
class CThingSoundEmitter;
template CIntelligentPointer<CThingSoundEmitter>::CIntelligentPointer(CThingSoundEmitter*);
