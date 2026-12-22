#ifndef FABLE_ENGINE_CTCDPARTICLEEMITTER_H
#define FABLE_ENGINE_CTCDPARTICLEEMITTER_H
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
// Opt-in (Codex pass 20, row 0x008DAA80 NCreatureMode::CModeThunderLightningStorm::CreateSkyBeam): the complete Ego_r.pdb / FableWin.pdb class (members, accessors and layout as the
// pass 20 hand-back modelled it). Without the macro the earlier narrower model below is unchanged.
// Complete original owner from both original PDBs and native offsets.
#include "engine/CTCDriverBase.h"
#ifdef FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#include "engine/CRightHandedSet.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#endif
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
namespace NParticleEngine{class CParticleEmitter;template<class A,class B>class CParticleUpdateParameters;}
class CRightHandedSet;class C3DVector;
class CTCDParticleEmitter:public CTCDriverBase{
#ifdef FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
public:
 enum EAttachmentFlags { AF_NULL=1,AF_ATTACH_DUMMY=2,AF_ATTACH_HELPER=4,AF_MOVING=8,AF_DONT_DIE_WITH_ATTACHMENT=16,AF_USE_THING_ORIENTATION=32,AF_FLOAT_ON_WATER=64,AF_USE_OFFSET=128 };
private:
 class CParticleCreationParameters {
 public:
  bool InterpolatingParticle,ParticleCreationDisabled,UpdateParametersSet,AlwaysUpdateFlag;
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE_PASS33
  CParticleCreationParameters(long start, long end, float blend, const CRightHandedSet& axes);
  CParticleCreationParameters(long id, const CRightHandedSet& axes);
#endif
  long StartParticleID,EndParticleID;
  float Interpolate;
  CRightHandedSet RHSet;
  NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> UpdateParameters;
 };
#else
private:class CParticleCreationParameters;
#endif
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_PARTICLE_EMITTER;}
 virtual ETCInterfaceType GetInterfaceType() const;
 static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
 static CCharString FABLE_FASTCALL StatGetClassTypeName();
 virtual CCharString GetClassTypeName() const;
 static unsigned long FABLE_FASTCALL StatGetDriverType();
 virtual bool IsDriverType(long p0) const;
 CTCDParticleEmitter(const CTCDParticleEmitter & p0);
 CTCDParticleEmitter(CThing & p0);
 virtual void FrameUpdate();
 virtual bool HasFrameUpdate() const;
 virtual void OnCreate();
 virtual void OnKill();
 virtual void OnDie();
 virtual void CreateAdditionalTCs();
 virtual void OnSerialise(CPersistContext & p0, bool p1);
 virtual bool IsComponentSerialisable() const;
 virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0);
 virtual void OnSetInLimbo(bool p0);
 static CThing * FABLE_FASTCALL CreateIndependant(long p0, const C3DVector & p1, bool p2);
 static CThing * FABLE_FASTCALL Create(long p0, long p1, float p2, const C3DVector & p3, bool p4);
 static CThing * FABLE_FASTCALL Create(const CCharString & p0, const C3DVector & p1, bool p2);
 static CThing * FABLE_FASTCALL Create(long p0, const C3DVector & p1, bool p2);
 void AttachToThing(CThing & p0, long p1, const CCharString & p2, long p3, float p4);
 void UpdateEmitterThingAttachment(bool p0, float p1);
 void AttachToCamera(long p0, float p1);
 void Detach();
 void SetAsDrawable(bool p0);
 void SetToSleep();
 void SetAwake();
 void SetDieOffTimer(long p0);
 void SetEmitterUpdateParameters(const NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> & p0);
 void SetEmitterOrientation(const CRightHandedSet & p0);
 void SetEmitterPosition(const C3DVector & p0);
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_SETALWAYSUPDATE_VISIBLE
 // Add-only opt-in (row 0x006E0BE0 AttachToThing): the body of 0x006E0590 visible, as in retail's TU, which expands it in place (0x006E0D6D). Needs
 // engine/CParticleEmitter.h (FABLE_RETAIL_CPARTICLEEMITTER, _INTERPOLATE) above. Only for a TU in which every call is expanded: no copy is emitted.
 void SetAlwaysUpdate(bool p0) { AlwaysUpdate = p0; NParticleEngine::CParticleEmitter* emitter = PEmitter.Get(); if (emitter) emitter->SetAlwaysUpdate(p0); }
#else
 void SetAlwaysUpdate(bool p0);
#endif
 C3DVector GetEmitterPosition() const;
 void EnterTimelineEnd();
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_ATTACHED_INLINE
 // Opt-in (wf14, row 0x004C9920 CThing::IsAffectedByBulletTime): FableWin.pdb ?IsAlwaysUpdating@CTCDParticleEmitter@@QBE_NXZ (0x01CF7300)
 // inline in retail (`movzx eax,byte ptr [eax+45h] ; shr eax,1` at 0x004C9B41). No layout change.
 bool IsAlwaysUpdating() const { return AlwaysUpdate; }
#else
 bool IsAlwaysUpdating() const;
#endif
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_GETPEMITTER_INLINE
 // Retail opt-in (chunk Q3, row 0x007CCF50): Ego_r.pdb ?GetPEmitter@CTCDParticleEmitter@@QBEPAVCParticleEmitter@NParticleEngine@@XZ is
 // inline in retail (no out-of-line copy is bound; 0x007CD239 `lea ecx,[ebp+14h] ; call GetPItem` reads PEmitter in place).
 NParticleEngine::CParticleEmitter * GetPEmitter() const { return PEmitter.Get(); }
#else
 NParticleEngine::CParticleEmitter * GetPEmitter() const;
#endif
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_ATTACHED_INLINE
 // FableWin.pdb ?PeekPThingAttachedTo@CTCDParticleEmitter@@QBEPBVCThing@@XZ (0x01CF7320, placed right after IsAffectedByBulletTime):
 // inline in retail (`lea edi,[eax+1Ch] ; call GetPItem 0x00A01B50`, three times at 0x004C9A01..0x004C9A24). No layout change.
 const CThing * PeekPThingAttachedTo() const { return PAttachedToThing.Get(); }
#else
 const CThing * PeekPThingAttachedTo() const;
#endif
protected:
 void ClearAttachments();
 bool IsParticleCreationDisabled() const;
 void SetParticleCreationDisabled(bool p0);
 void SetParticleID(long p0);
private:
 void SetPEmitter(NParticleEngine::CParticleEmitter * p0);
 void CreateParticleWaitingFor();
 void Construct(long p0, const C3DVector & p1, bool p2, bool p3);
 void UpdateEmitterCameraAttachment(bool p0);
 static void FABLE_FASTCALL SendCreationCriteriaSound(CThing & p0);
 static void FABLE_FASTCALL SendDestructionCriteriaSound(CThing & p0);
 CCharString EmitterName;
 long ParticleTypeID;
 CIntelligentPointer<NParticleEngine::CParticleEmitter> PEmitter;
 CIntelligentPointer<CThing> PAttachedToThing;
 unsigned long AttachmentFlags;
 CCharString AttachmentPosName;
 long AttachmentPosIndex;
 float FloatOffset;
 long DieOffTimer;
 long FramesLeftToWaitForParticleToCreate;
 CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters> PCreationParameters;
private:
 bool WaitingForParticleToLoad:1;
 bool ForceParticleToLoad:1;
 bool IndependantObject:1;
 bool ParticleCreationDisabled:1;
 bool ResetEmitterPosition:1;
 bool ResetEmitterOrientation:1;
 bool AttachedToCamera:1;
 bool Moving:1;
 bool AttachedToThing:1;
 bool AlwaysUpdate:1;
 bool Asleep:1;
public:
 virtual ~CTCDParticleEmitter();
 CTCDParticleEmitter & operator=(const CTCDParticleEmitter & p0);
};
FABLE_STATIC_ASSERT_AT(113, sizeof(CTCDParticleEmitter)==72);
#elif defined(FABLE_RETAIL_CTCDPARTICLEEMITTER_METHODS_ONLY)
// Partial mode (NF122, q6226 / q6227 / q6228): member declarations only, without the CTCBase base, for landed rows that still model
// CThing / ETCInterfaceType locally and so cannot include engine/CTCBase.h (0x0080D0B0, 0x0089F910, 0x0089F9E0). Name binding only:
// an includer must never size or derive from the class here. Ego_r.pdb / FableWin.pdb spellings:
// ?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z (Ego_r 0x00535970, FableWin 0x01D62B20; retail 0x006E11F0),
// ?SetEmitterOrientation@CTCDParticleEmitter@@QAEXABVCRightHandedSet@@@Z (Ego_r 0x00534990; retail 0x006E0480),
// ?SetAlwaysUpdate@CTCDParticleEmitter@@QAEX_N@Z (retail 0x006E0590), ?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z
// (retail 0x006E0BE0), as in the default class below.
class CThing;
class CCharString;
class C3DVector;
class CRightHandedSet;
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long effect, long low_effect, float blend, const C3DVector& pos, bool flag);   // 0x006E11F0
    void SetEmitterOrientation(const CRightHandedSet& orientation);                                   // 0x006E0480
    void SetAlwaysUpdate(bool always_update);                                                          // 0x006E0590
    void AttachToThing(CThing& thing, long attach_type, const CCharString& helper_name, long helper_index, float offset);   // 0x006E0BE0
};
#else
// New shared header (chunk 1024, row 0x007CD390 CTCMultiStrike::CTCMultiStrike): the particle-emitter component, interface
// TCI_PARTICLE_EMITTER (75; the row's inline GetTC looks up 0x4B). Declarations only, Ego_r.pdb / FableWin.pdb spellings:
// ?SetAlwaysUpdate@CTCDParticleEmitter@@QAEX_N@Z (retail 0x006E0590) and
// ?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z (retail 0x006E0BE0). Layout not modelled. Needs FABLE_RETAIL_CTCBASE.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CThing;
class CCharString;
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
class C3DVector;
#endif
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_GETEMITTERPOSITION_PASS26
class C3DVector;
#endif
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_UPDATEPARAMETERS
namespace NParticleEngine { template<class A,class B> class CParticleUpdateParameters; }
#endif
class CTCDParticleEmitter : public CTCBase {
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_PARTICLE_EMITTER; }
    void SetAlwaysUpdate(bool always_update);                                                          // 0x006E0590
    void AttachToThing(CThing& thing, long attach_type, const CCharString& helper_name, long helper_index, float offset);   // 0x006E0BE0
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_GETEMITTERPOSITION_PASS26
    // Ego_r 0x00534B30, FableWin 0x01D67100 and native Activate's returned position.
    C3DVector GetEmitterPosition() const;                                 // 0x006E0620
#endif
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_UPDATEPARAMETERS
    // Nested opt-in (w22 agent2042, row 0x007F2DC0 CTCLightningNode::FrameUpdate): Ego_r.pdb / FableWin.pdb
    // ?SetEmitterUpdateParameters@CTCDParticleEmitter@@QAEXABV?$CParticleUpdateParameters@KK@NParticleEngine@@@Z (retail 0x006E11A0, landed).
    void SetEmitterUpdateParameters(const NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long>& parameters);   // 0x006E11A0
#endif
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
    // Ego_r ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z (retail 0x006E0880, static __fastcall). Needs C3DVector.h.
    // (C3DVector is forward-declared above for rows that include this header first: chunk 2053 row 0x0087F3A0, w22 rows 0x007F26B0 / 0x007F2DC0.)
    static CThing* __fastcall Create(long effect, const C3DVector& pos, bool flag);
#ifdef FABLE_RETAIL_CTCDPARTICLEEMITTER_ATTACHTOCAMERA
    // Nested opt-in (B12A, row 0x00500540 CWorldMap::LoadRegion): Ego_r.pdb / FableWin.pdb ?AttachToCamera@CTCDParticleEmitter@@QAEXJM@Z
    // (the FULL class above declares it), out of line in retail at 0x006E0DB0 (0x00500737; FableWin 0x01C86CF9). Declaration only.
    void AttachToCamera(long priority, float time);                                                   // 0x006E0DB0
#endif
#ifdef FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26
    static CThing* FABLE_FASTCALL Create(long, long, float, const C3DVector&, bool);
#endif
#endif
};
#endif
#endif
