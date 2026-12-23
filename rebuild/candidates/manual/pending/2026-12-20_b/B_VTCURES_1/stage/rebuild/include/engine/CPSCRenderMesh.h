#ifndef FABLE_ENGINE_CPSCRENDERMESH_H
#define FABLE_ENGINE_CPSCRENDERMESH_H
#include "engine/CPSCBase.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitiveHandle.h"
// NParticleEngine::CPSCRenderMesh, the mesh renderer component. Base, member names, types and offsets: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, 100 bytes);
// retail offsets as read in the landed rows of the class (constructor 0x00B012E0, GetComponentCost 0x00B00DB0, WriteBinary 0x00AFEE00).
// Virtuals: every override of the retail vftable 0x0129F96C (32 slots; the slots not listed hold CPSCBase bodies). Names and access: Ego_r.pdb and FableWin.pdb;
// GetComponentType / GetComponentSubType: FableWin.pdb. All are declared, none is defined here.
// The constructor needs FABLE_RETAIL_CPSCBASE_CTOR in the unit that defines it.
namespace NParticleEngine {
class CPSCRenderMesh : public CPSCBase {
protected:
    long          BankIndex;                    // +0x0c
    long          TrailBankIndex;               // +0x10
    CRGBColour    TrailStartColour;             // +0x14
    CRGBColour    TrailMidColour;               // +0x18
    CRGBColour    TrailEndColour;               // +0x1c
    CRGBColour    StartColour;                  // +0x20
    CRGBColour    MidColour;                    // +0x24
    CRGBColour    EndColour;                    // +0x28
    unsigned long BlendMode : 3;                // +0x2c
    unsigned long TrailBlendMode : 3;
    unsigned long BlendOp : 3;
    unsigned long TrailBlendOp : 3;
    unsigned long FadeInEndInteger : 10;
    unsigned long FadeOutBeginInteger : 10;
    unsigned long TrailLengthInteger : 12;      // +0x30
    unsigned long FlickerMinAlphaInteger : 10;
    unsigned long FlickerMinSizeInteger : 10;
    unsigned long StartRenderSizeX : 11;        // +0x34
    unsigned long StartRenderSizeY : 11;
    unsigned long StartRenderSizeZ : 11;        // +0x38
    unsigned long CentredOnPos : 1;
    unsigned long AlphaFadeEnable : 1;
    unsigned long EndRenderSizeX : 11;          // bit 13
    unsigned long EndRenderSizeY : 11;          // +0x3c
    unsigned long EndRenderSizeZ : 11;
    unsigned long SizeFadeEnable : 1;
    unsigned long FlickerEnable : 1;
    unsigned long TrailUseStartColour : 1;
    unsigned long TrailUseMidColour : 1;
    unsigned long TrailUseEndColour : 1;
    unsigned long UseRenderSizeParam : 1;
    unsigned long FlickerBias : 8;              // +0x40
    unsigned long FlickerSpeed : 12;
    unsigned long AlphaFadeMinimum : 7;
    unsigned long UseStartColour : 1;
    unsigned long SizeFadeMinimum : 7;          // +0x44
    unsigned long UseMidColour : 1;
    unsigned long TrailWidth : 10;              // bit 8
    unsigned long UseEndColour : 1;
    unsigned long RenderSizeParam;              // +0x48
    CEnginePrimitiveHandle PrimHandle;          // +0x4c
    long          ChildPrimIndex;               // +0x54
    CEnginePrimitiveHandle TrailPrimHandle;     // +0x58
    long          ChildTrailPrimIndex;          // +0x60
public:
    CPSCRenderMesh();                                                                                   // 0x00B012E0
    virtual ~CPSCRenderMesh();                                                                          // slot 0 0x00B05AD0 (deleting); 0x00B017F0
    static CPSCBase* FABLE_FASTCALL Alloc();                                                            // 0x00AF7D80
    virtual CPSCBase* DatabaseClone() const;                                                            //  2 0x00B05AB0
    virtual CCharString GetClassTypeName() const;                                                       //  3 0x00B05A50
    virtual EPSCType GetComponentType() const;                                                          //  4 0x00B05A70
    virtual EPSCSubType GetComponentSubType() const;                                                    //  5 0x00B05A80
    virtual CCharString GetGUIName() const;                                                             //  6 0x00B05A90
    virtual void PreparePrimitives(const float time, const CEnginePrimitivePrepareInfo& info, CParticleSystem& system,
                                   const CParticleUpdateParameters<unsigned long, unsigned long>& params, CEnginePrimitiveHandle& handle);   // 13 0x00B03CA0
    virtual void InterpolateTo(const CPSCBase& other, const float t);                                   // 14 0x00AFF1B0
    virtual void ReadBinary(CDataInputStream& in);                                                      // 15 0x00AFFFE0
    virtual void WriteBinary(CDataOutputStream& out) const;                                             // 16 0x00AFEE00
    virtual void DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo& info);   // 17 0x00B027D0
    virtual void DatabaseCopy(const CPSCBase& other);                                                   // 18 0x00AFEB90
    virtual bool AddToBoundingSphere(C3DBoundingSphere& bsphere_list, const float interpolate, CParticleSystem& system,
                                     const CParticleUpdateParameters<unsigned long, unsigned long>& params);   // 19 0x00B01900
    virtual void GetComponentCost(CParticleSystemCost& cost, const CParticleSystem& system, const float, const float);   // 20 0x00B00DB0
    virtual bool Initialise(CIEngine* engine, CParticleSystem& system, const CParticleUpdateParameters<unsigned long, unsigned long>& params,
                            CEnginePrimitiveHandle& handle);                                            // 28 0x00AFF0A0
    virtual void ClearAllPrimitives(CIEngine* engine, CEnginePrimitiveHandle& handle);                  // 29 0x00B01250
};
}
FABLE_STATIC_ASSERT_AT(66, sizeof(NParticleEngine::CPSCRenderMesh)==0x64);
#endif
