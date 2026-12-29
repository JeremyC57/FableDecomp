// std::_Construct(std::pair<CIntelligentPointer<CThingObject>, bool>* p, const std::pair<CIntelligentPointer<CThingObject>, bool>& value) -- STLport placement copy (nothing for a null p)
// Flags: /Gr
// Leaf: ??$_Construct@U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@U12@@std@@YIXPAU?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CA600, length 45 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90; CIntelligentPointer vtable 0x0125A858.
// Shape: /Gr TU (__fastcall: destination in ecx, source in edx); `new (p) T(v)` null-tests the placement result, then the
// implicit pair copy constructor inlines the CIntelligentPointer copy constructor (base ctor, vtable store,
// SetPItem(other.GetPItem())) and the bool byte (`mov al ; mov [esi+8],al`).
// Name: the manifest label `_Cons_val<allocator<...>>` is the PDBs' later STL; the body is STLport 4.6 _construct.h _Construct, whose
// template arguments are <T, T> (as the landed 0x0074CC90). Both PDBs have the pair type; no PDB has this instance.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G 0x0065D7BA is size code
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;

template void std::_Construct<std::pair<CIntelligentPointer<CThingObject>, bool>, std::pair<CIntelligentPointer<CThingObject>, bool> >(std::pair<CIntelligentPointer<CThingObject>, bool>*, const std::pair<CIntelligentPointer<CThingObject>, bool>&);
