#ifndef FABLE_ENGINE_CTCCREATUREFLYONSPLINE_H
#define FABLE_ENGINE_CTCCREATUREFLYONSPLINE_H
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_containers.h"

class CCardinalSpline;

// Ego_r member names and types. Retail vector size 12 shifts the tail
// by four bytes in 007dcf90. Table 0126f9f4 overrides 0,8,9,11,21,22.
class CTCCreatureFlyOnSpline : public CTCBase {
public:
    CTCCreatureFlyOnSpline(CThing&);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;

protected:
    CCountedPointer<CCardinalSpline> PSpline;
    std::vector<CEnginePrimitiveHandle> EngineHandles;
    float Progress;
    float DeltaProgress;
    bool Looping;
};
#endif
