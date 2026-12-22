#ifndef FABLE_ENGINE_CTCSMOKEGENERATOR_H
#define FABLE_ENGINE_CTCSMOKEGENERATOR_H
// CTCSmokeGenerator : CTCBase (Ego_r.pdb / FableWin.pdb members and function names; retail vtable 0x01265D74), the model of the landed row 0x00722740 moved
// to one shared header for 0x00722590 as well. Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CTHING and FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CTCSmokeGenerator : public CTCBase {
public:
    class CGenerationPos {                                               // 0x14 bytes
    public:
#ifdef FABLE_RETAIL_CTCSMOKEGENERATOR_GENERATIONPOS_CTOR
        CGenerationPos(const C3DVector& pos, CThing* smoke) : Pos(pos), PSmoke(smoke) {}
#endif
        C3DVector Pos;                                                   // +0x00
        CIntelligentPointer<CThing> PSmoke;                              // +0x0c
    };
    virtual void FrameUpdate();                                          // 0x00722740
protected:
    void CreatePositions();                                              // 0x00722590
public:
    float GenerationDistance;                                            // +0x0c
    std::vector<CGenerationPos> GenerationPositions;                     // +0x10
    bool PositionsCreated;                                               // +0x1c
};
FABLE_STATIC_ASSERT(sizeof(CTCSmokeGenerator::CGenerationPos) == 0x14);
FABLE_STATIC_ASSERT(sizeof(CTCSmokeGenerator) == 0x20);
#endif
