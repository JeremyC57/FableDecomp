#if !defined(FABLE_ENGINE_CPSCUPDATENORMAL_H) && !defined(FABLE_RETAIL_CPSCUPDATENORMAL_NO_CONTAINERS)
#define FABLE_ENGINE_CPSCUPDATENORMAL_H
#include "engine/CPSCBase.h"
#include "engine/CIntelligentPointer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
// Layout: both original PDB type records and donor Update02F3F4C0;
// native B0DC20 member accesses use the original retail container sizes.
namespace NParticleEngine {
class CParticleEmitter;
class CPSCUpdateNormal:public CPSCBase {
public:
 // Every virtual function of the class, in slot order of the retail vftable 0x0129FC1C; spellings and access from Ego_r.pdb and FableWin.pdb.
 virtual bool GetUpdateParam(C3DVector&,unsigned long,float,bool,const CParticleUpdateParameters<unsigned long,unsigned long>&,unsigned long);         // slot 1 0x00B0A6D0
 virtual CPSCBase* DatabaseClone() const;                                                                                                              // slot 2 0x00B0F970
 virtual CCharString GetClassTypeName() const;                                                                                                         // slot 3 0x00B0F880
 virtual EPSCType GetComponentType() const;                                                                                                            // slot 4 0x00B0F8A0
 virtual EPSCSubType GetComponentSubType() const;                                                                                                      // slot 5 0x00B0F8B0
 virtual CCharString GetGUIName() const;                                                                                                               // slot 6 0x00B0F8C0
 virtual void Update(CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,bool&);                                            // slot 9 0x00B0DC20
 virtual void CollectUpdateParameters(CParticleUpdateParameters<unsigned long,unsigned long>&,const unsigned long&);                                   // slot 10 0x00B0F210
 virtual void UpdateAddParticle(CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,C3DVector,C3DVector,float);             // slot 12 0x00B0CAD0
 virtual void PreparePrimitives(const float,const CEnginePrimitivePrepareInfo&,CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,CEnginePrimitiveHandle&); // slot 13 0x00B0C910
 virtual void InterpolateTo(const CPSCBase&,const float);                                                                                              // slot 14 0x00B0A920
 virtual void ReadBinary(CDataInputStream&);                                                                                                           // slot 15 0x00B0B860
 virtual void WriteBinary(CDataOutputStream&) const;                                                                                                   // slot 16 0x00B0B5C0
 virtual void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);                                                                // slot 17 0x00B0D360
 virtual void DatabaseCopy(const CPSCBase&);                                                                                                           // slot 18 0x00B0B370
 virtual void GetComponentCost(CParticleSystemCost&,const CParticleSystem&,const float,const float);                                                   // slot 20 0x00B0C7B0
 virtual bool GetParticleLifeSecs(float&);                                                                                                             // slot 21 0x00B0F8E0
 virtual long GetParticleCount();                                                                                                                      // slot 26 0x00B0C830
 virtual long GetDecalCount();                                                                                                                         // slot 27 0x00B0C8A0
 virtual bool Initialise(CIEngine*,CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,CEnginePrimitiveHandle&);            // slot 28 0x00B0A710
#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_CTOR
 CPSCUpdateNormal();                                                  // 0x00B0C9C0 (Ego_r.pdb + FableWin.pdb ??0CPSCUpdateNormal@NParticleEngine@@QAE@XZ)
#endif
#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_INLINE
 // NF158 opt-in (row 0x00B0F990 ??_GCPSCUpdateNormal): the destructor body (Ego_r.pdb ??1CPSCUpdateNormal@NParticleEngine@@UAE@XZ,
 // retail 0x00B0CA90: store the vtable, KillAllDecalEmitters, then the members) visible, so the scalar deleting destructor expands it.
#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_FORCEINLINE
 // Opt-in (row 0x00B0C9C0): a unit that only constructs the class compiles the deleting destructor before this body is known; retail's expands it.
 FABLE_FORCEINLINE
#endif
 virtual ~CPSCUpdateNormal() { KillAllDecalEmitters(); }
protected:
 void KillAllDecalEmitters();   // 0x00B0C730 (Ego_r + FableWin ?KillAllDecalEmitters@CPSCUpdateNormal@NParticleEngine@@IAEXXZ)
#else
 virtual ~CPSCUpdateNormal();                                         // 0x00B0CA90, both PDBs (slot 0 is 0x00B0F990)
#endif
protected:
 float GetCurrentFadeValue()const;
    unsigned long FadeInEndInteger : 10;           // +0x0c
    unsigned long FadeOutBeginInteger : 10;
    unsigned long UseParticleLifeSecs : 1;
    unsigned long UseRandomRotationAxis : 1;
    unsigned long UseRandomInitialRotation : 1;
    unsigned long UseAccelerationParam : 1;
    unsigned long StayWithEmitter : 1;
    unsigned long UseSystemLifeSecs : 1;
    unsigned long SystemAlphaFadeEnable : 1;
    unsigned long EmissionFadeEnable : 1;
    unsigned long ParticleCollideWithGround : 1;
    unsigned long ParticleDieOnCollision : 1;
    unsigned long UseAllAttractors : 1;
    unsigned long RandomisePosEnable : 1;
    bool RandomisePosDistVaryEnable : 1;           // +0x10
    bool SetOrientationFromDirection : 1;
    bool SetOrientationFromGame : 1;
    bool ParticleCreateDecal : 1;
    bool ParticleCreateDecalEmitter : 1;
    bool ParticleCollideWithAnything : 1;
    CCharString DecalEmitterName;                  // +0x14
    float SystemLifeSecs;                          // +0x18
    float ParticleLifeSecs;                        // +0x1c
    float WindFactor;                              // +0x20
    float GravityFactor;                           // +0x24
    float AirResistance;                           // +0x28
    float ParticleAccelerationScale;               // +0x2c
    float InitialRotationX;                        // +0x30
    float InitialRotationY;                        // +0x34
    float InitialRotationZ;                        // +0x38
    float RotationMinAngleSpeed;                   // +0x3c
    float RotationMaxAngleSpeed;                   // +0x40
    float ParticleBounce;                          // +0x44
    float SystemAlphaFadeMinimum;                  // +0x48
    float RandomisePosDistVaryScale;               // +0x4c
    float EmissionFadeMinimum;                     // +0x50
    C3DVector ParticleSystemOffset;                // +0x54
    C3DVector ParticleAcceleration;                // +0x60
    C3DVector RotationAxis;                        // +0x6c
    C3DVector RandomisePosSpeed;                   // +0x78
    C3DVector RandomisePosScale;                   // +0x84
    unsigned long AccelerationParam;               // +0x90
    unsigned long OrientFromGameParam;             // +0x94
    long LifeTimer;                                // +0x98
    std::list<CIntelligentPointer<CParticleEmitter> > DecalEmitterList;   // +0x9c
};
}
FABLE_STATIC_ASSERT_AT(63, sizeof(NParticleEngine::CPSCUpdateNormal)==0xa0);
#endif
#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_NO_CONTAINERS
// Add-only per-TU opt-in (NF462, 2026-11-26, ruling r460d on r451a / r459d): the class above without STLport. The typed view's
// std::list<CIntelligentPointer<CParticleEmitter> > DecalEmitterList (stlport/fable_containers.h -> <new>, which adds /DEFAULTLIB:"libcp" to
// the object's .drectve; retail's objects never had it, r450a) keeps its name and offset here as 4 opaque bytes (TLC STLport list); every
// other member is the typed view's, copied in its order. For TUs that only name or allocate the class (no member construction, destruction
// or list access). The typed view's declaration-only opt-ins are not carried; the inline-destructor opt-in destroys the list.
#if defined(FABLE_RETAIL_CPSCUPDATENORMAL_DTOR_INLINE)
#error "FABLE_RETAIL_CPSCUPDATENORMAL_NO_CONTAINERS cannot be combined with the typed view's _DTOR_INLINE opt-in"
#endif
#ifndef FABLE_ENGINE_CPSCUPDATENORMAL_H
#define FABLE_ENGINE_CPSCUPDATENORMAL_H
#include <stddef.h>
#include "engine/CPSCBase.h"
#include "fable_string.h"
namespace NParticleEngine {
class CParticleEmitter;
class CPSCUpdateNormal:public CPSCBase {
public:
 // Every virtual function of the class, in slot order of the retail vftable 0x0129FC1C; spellings and access from Ego_r.pdb and FableWin.pdb.
 virtual bool GetUpdateParam(C3DVector&,unsigned long,float,bool,const CParticleUpdateParameters<unsigned long,unsigned long>&,unsigned long);         // slot 1 0x00B0A6D0
 virtual CPSCBase* DatabaseClone() const;                                                                                                              // slot 2 0x00B0F970
 virtual CCharString GetClassTypeName() const;                                                                                                         // slot 3 0x00B0F880
 virtual EPSCType GetComponentType() const;                                                                                                            // slot 4 0x00B0F8A0
 virtual EPSCSubType GetComponentSubType() const;                                                                                                      // slot 5 0x00B0F8B0
 virtual CCharString GetGUIName() const;                                                                                                               // slot 6 0x00B0F8C0
 virtual void Update(CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,bool&);                                            // slot 9 0x00B0DC20
 virtual void CollectUpdateParameters(CParticleUpdateParameters<unsigned long,unsigned long>&,const unsigned long&);                                   // slot 10 0x00B0F210
 virtual void UpdateAddParticle(CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,C3DVector,C3DVector,float);             // slot 12 0x00B0CAD0
 virtual void PreparePrimitives(const float,const CEnginePrimitivePrepareInfo&,CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,CEnginePrimitiveHandle&); // slot 13 0x00B0C910
 virtual void InterpolateTo(const CPSCBase&,const float);                                                                                              // slot 14 0x00B0A920
 virtual void ReadBinary(CDataInputStream&);                                                                                                           // slot 15 0x00B0B860
 virtual void WriteBinary(CDataOutputStream&) const;                                                                                                   // slot 16 0x00B0B5C0
 virtual void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);                                                                // slot 17 0x00B0D360
 virtual void DatabaseCopy(const CPSCBase&);                                                                                                           // slot 18 0x00B0B370
 virtual void GetComponentCost(CParticleSystemCost&,const CParticleSystem&,const float,const float);                                                   // slot 20 0x00B0C7B0
 virtual bool GetParticleLifeSecs(float&);                                                                                                             // slot 21 0x00B0F8E0
 virtual long GetParticleCount();                                                                                                                      // slot 26 0x00B0C830
 virtual long GetDecalCount();                                                                                                                         // slot 27 0x00B0C8A0
 virtual bool Initialise(CIEngine*,CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,CEnginePrimitiveHandle&);            // slot 28 0x00B0A710
 virtual ~CPSCUpdateNormal();                                         // 0x00B0CA90, both PDBs (slot 0 is 0x00B0F990)
#ifdef FABLE_RETAIL_CPSCUPDATENORMAL_ALLOC
 // Opt-in (NF462, ruling r460d; the engine/NParticleEngine_CPSCOrbit.h pattern): the constructor and the class factory. Ego_r.pdb + FableWin.pdb: ??0CPSCUpdateNormal@NParticleEngine@@QAE@XZ (0x00B0C9C0, out of line),
 // ?Alloc@CPSCUpdateNormal@NParticleEngine@@SIPAVCPSCBase@2@XZ (0x00AF7E60, public static __fastcall; RegisterPSCs 0x00AF8170 binds it)
 // Declarations only.
 CPSCUpdateNormal();
 static CPSCBase* FABLE_FASTCALL Alloc();
#endif
protected:
 float GetCurrentFadeValue()const;
    unsigned long FadeInEndInteger : 10;           // +0x0c
    unsigned long FadeOutBeginInteger : 10;
    unsigned long UseParticleLifeSecs : 1;
    unsigned long UseRandomRotationAxis : 1;
    unsigned long UseRandomInitialRotation : 1;
    unsigned long UseAccelerationParam : 1;
    unsigned long StayWithEmitter : 1;
    unsigned long UseSystemLifeSecs : 1;
    unsigned long SystemAlphaFadeEnable : 1;
    unsigned long EmissionFadeEnable : 1;
    unsigned long ParticleCollideWithGround : 1;
    unsigned long ParticleDieOnCollision : 1;
    unsigned long UseAllAttractors : 1;
    unsigned long RandomisePosEnable : 1;
    bool RandomisePosDistVaryEnable : 1;           // +0x10
    bool SetOrientationFromDirection : 1;
    bool SetOrientationFromGame : 1;
    bool ParticleCreateDecal : 1;
    bool ParticleCreateDecalEmitter : 1;
    bool ParticleCollideWithAnything : 1;
    CCharString DecalEmitterName;                  // +0x14
    float SystemLifeSecs;                          // +0x18
    float ParticleLifeSecs;                        // +0x1c
    float WindFactor;                              // +0x20
    float GravityFactor;                           // +0x24
    float AirResistance;                           // +0x28
    float ParticleAccelerationScale;               // +0x2c
    float InitialRotationX;                        // +0x30
    float InitialRotationY;                        // +0x34
    float InitialRotationZ;                        // +0x38
    float RotationMinAngleSpeed;                   // +0x3c
    float RotationMaxAngleSpeed;                   // +0x40
    float ParticleBounce;                          // +0x44
    float SystemAlphaFadeMinimum;                  // +0x48
    float RandomisePosDistVaryScale;               // +0x4c
    float EmissionFadeMinimum;                     // +0x50
    C3DVector ParticleSystemOffset;                // +0x54
    C3DVector ParticleAcceleration;                // +0x60
    C3DVector RotationAxis;                        // +0x6c
    C3DVector RandomisePosSpeed;                   // +0x78
    C3DVector RandomisePosScale;                   // +0x84
    unsigned long AccelerationParam;               // +0x90
    unsigned long OrientFromGameParam;             // +0x94
    long LifeTimer;                                // +0x98
    unsigned char DecalEmitterList[0x4];                                  // +0x9c std::list<CIntelligentPointer<CParticleEmitter> >
};
}
FABLE_STATIC_ASSERT_AT(165, sizeof(NParticleEngine::CPSCUpdateNormal) == 0xa0);
#endif
#elif defined(FABLE_RETAIL_CPSCUPDATENORMAL_ALLOC)
#error "FABLE_RETAIL_CPSCUPDATENORMAL_ALLOC is declared on the containers-free view: define FABLE_RETAIL_CPSCUPDATENORMAL_NO_CONTAINERS too"
#endif // FABLE_RETAIL_CPSCUPDATENORMAL_NO_CONTAINERS
