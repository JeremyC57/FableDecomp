#ifndef FABLE_ENGINE_CTCCREATUREFLYONSPLINE_H
#define FABLE_ENGINE_CTCCREATUREFLYONSPLINE_H
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_containers.h"

class CCardinalSpline;

// Ego_r member names and types. Retail vector size 12 shifts the tail
// by four bytes in 007dcf90. Table 0126f9f4 overrides 0,8,9,11,21,22.
#ifdef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
#endif
class CTCCreatureFlyOnSpline : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
#endif
public:
    CTCCreatureFlyOnSpline(CThing&);
#ifndef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
    virtual bool HasFrameUpdate() const;
#endif
#ifndef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
    virtual void FrameUpdate();
#endif
#ifndef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
#endif
#ifndef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
    virtual ETCInterfaceType GetInterfaceType() const;
#endif
#ifndef FABLE_RETAIL_VT_CTCCREATUREFLYONSPLINE
    virtual CCharString GetClassTypeName() const;
#endif

protected:
    CCountedPointer<CCardinalSpline> PSpline;
    std::vector<CEnginePrimitiveHandle> EngineHandles;
    float Progress;
    float DeltaProgress;
    bool Looping;
};
#endif
