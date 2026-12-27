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
#ifdef FABLE_RETAIL_VT_CTCSMOKEGENERATOR
// Off by default. Constructor and virtual functions as in Ego_r.pdb and FableWin.pdb; class table 0x01265D74, slot beside each. Declarations only.
public:
    CTCSmokeGenerator(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;                                              // slot 21
    virtual CCharString GetClassTypeName() const;                                                   // slot 22
    virtual void OnSerialise(CPersistContext&, bool);                                               // slot 1
    virtual void OnCreate();                                                                        // slot 4
    virtual bool HasFrameUpdate() const;                                                            // slot 8
    virtual void OnKill();                                                                          // slot 14
    virtual void Copy(const CTCBase&);                                                              // slot 12
protected:
    virtual bool IsSerialisable() const;                                                            // slot 28
#endif // FABLE_RETAIL_VT_CTCSMOKEGENERATOR
};
FABLE_STATIC_ASSERT_AT(28, sizeof(CTCSmokeGenerator::CGenerationPos) == 0x14);
FABLE_STATIC_ASSERT_AT(29, sizeof(CTCSmokeGenerator) == 0x20);
#endif
