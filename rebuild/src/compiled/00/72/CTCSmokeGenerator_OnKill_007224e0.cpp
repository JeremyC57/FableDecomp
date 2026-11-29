// CTCSmokeGenerator::OnKill() -- kill every live smoke thing the generator spawned
// Leaf: OnKill
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007224E0, length 92 bytes; vtable 0x01265D74 (CTCSmokeGenerator) slot 14,
// the CTCBase OnKill slot (identity as the landed CTCCarryable/CTCBoastingArea slot-14 overrides).
// Callees: CBaseIntelligentPointer::GetPItem() @ 0x00A01B50 (three times per element), CThing::Kill(bool) @ 0x004C9B80.
// Layout: Ego_r.pdb CTCSmokeGenerator with the retail 12-byte vector: GenerationPositions first/last +0x10/+0x14,
// PositionsCreated +0x1c; a CGenerationPos is 0x14 bytes, its intelligent pointer at +0x0c (a 12-byte position first).
// The thing's flag byte +0x91 bit 0 marks it as already killed.
// Shape: `last` re-read every iteration; the loop keeps the element and its pointer member in two strength-reduced
// registers.
#include "engine/CThing.h"

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


struct CGenerationPos {                                     // CTCSmokeGenerator::CGenerationPos, 0x14 bytes
    float                   Position[3];                    // +0x00
    CIntelligentPointer<CThing> PThing;                         // +0x0c
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCSmokeGenerator stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCSmokeGenerator : public CTCBase  { public:
    float           GenerationDistance;                     // +0x0c
    CGenerationPos* m_pFirst;                               // +0x10 GenerationPositions
    CGenerationPos* m_pLast;                                // +0x14
    CGenerationPos* m_pEnd;                                 // +0x18
    bool            PositionsCreated;                       // +0x1c
    void OnKill();
};

void CTCSmokeGenerator::OnKill()
{
    if (PositionsCreated) {
        for (CGenerationPos* pos = m_pFirst; pos != m_pLast; ++pos) {
            if (pos->PThing.Get() && !pos->PThing.Get()->IsDead())
                pos->PThing.Get()->Kill(true);
        }
    }
}