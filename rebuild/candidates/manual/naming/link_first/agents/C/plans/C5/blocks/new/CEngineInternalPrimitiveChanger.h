// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVECHANGER
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVECHANGER_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVECHANGER_H
#include "rebuild_abi.h"
class C3DBoundingBox;
class C3DBoundingSphere;
class C3DVector;
class CEngineCamera;
class CEngineInternalPrimitiveOcclusionBase;
class CEnginePersistentPrimitiveBase;
class CEnginePrimitive;
class CEnginePrimitiveAnimation;
class CEnginePrimitivePosition;
class CMatrix3x4;
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#endif
#include "engine/CEngineInternalPrimitiveBase.h"
class CEngineInternalPrimitiveChanger : public CEngineInternalPrimitiveBase {
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);                                                             // slot 5 0x00BC5AE0
    virtual void SetChildPrimitive(unsigned long, const CEnginePrimitive&, unsigned long);                                   // slot 8 0x00BC5C50
    virtual void ClearChildPrimitive(unsigned long);                                                                         // slot 10 0x00BC58E0
    virtual void ClearAllChildPrimitives();                                                                                  // slot 11 0x00BC5C00
    virtual CEnginePersistentPrimitiveBase* GetChildPrimitive(unsigned long);                                                // slot 12 0x00BC55B0
    virtual void PostRender();                                                                                               // slot 14 0x00BC57C0
    virtual bool GetWorldPosition(C3DVector&);                                                                               // slot 15 0x00BC56A0
    virtual bool GetBoundingBoxTransform(CMatrix3x4&);                                                                       // slot 16 0x00BC56D0
    virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox&);                                                                  // slot 17 0x00BC5700
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);                                                            // slot 18 0x00BC5730
    virtual bool GetBoundingSphereRadiusWorldSpace(float&);                                                                  // slot 19 0x00BC5760
    virtual bool IsInsideFrustum(const CEngineCamera&, bool);                                                                // slot 20 0x00BC5790
    virtual void SetAnimation(const CEnginePrimitiveAnimation&);                                                             // slot 23 0x00BC5620
    virtual void SetPosition(const CEnginePrimitivePosition&);                                                               // slot 24 0x00BC5660
    virtual CEngineInternalPrimitiveOcclusionBase* GetAsOcclusionPrimitive();                                                // slot 27 0x00BC57F0
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: size only
    unsigned char _body[0x28];
};
#endif
#endif
