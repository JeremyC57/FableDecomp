#ifndef FABLE_CCODA3DSOURCE_H
#define FABLE_CCODA3DSOURCE_H
#include "engine/CCodaSource.h"
#include "engine/CodaProcessingTypes.h"
class CCodaObjectList;
// Layout: SDK source256->native252; native final commit word472, complete size476.
#ifdef FABLE_RETAIL_SOUND_POSITION_WRAPPERS
// GameCODA 2.10 public CODA.h record used by the native position wrappers.
struct _C3DSOURCE {
    CVECTOR vPosition, vVelocity, vConeDirection;
    unsigned int uiConeInner, uiConeOuter;
    float fConeOuterGain, fMinDistance, fRefDistance, fMaxDistance, fRolloff, fDoppler;
    int iDirect, iDirectHF;
};
#endif
class CCoda3DSource:public CCodaSource {
public:
#if defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) && !defined(FABLE_RETAIL_CCODACONTEXT_CREATE3D)
 CCoda3DSource();
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
#ifndef FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_CTOR
 // SDK empty derived constructor calls the complete source constructor and installs the derived table.
 CCoda3DSource() {}
#else
 // Retail opt-in (C_CODACTOR_1, rows 0x00C3D970 and 0x00C3DB80; default off): the class declares no default constructor, the compiler makes it.
 // The type records of GameCODA 2.10 CODAApiDbg.lib mark it as compiler-generated (method attribute 0x103), CODAApi.lib emits it as a pick-any COMDAT.
#endif
 virtual bool Create(unsigned int);
#endif
#if defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE) && !defined(FABLE_RETAIL_CCODACONTEXT_CREATE3D)
 virtual bool Create(unsigned int);
#endif
#ifndef FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_DTOR
 virtual ~CCoda3DSource();
#else
 // Retail opt-in (CX1_CODADTOR_1, row 0x00C3D0E0): the destructor is compiler-generated. Retail 0x00C3D0E0 is a bare `jmp` to the
 // CCodaSource destructor with no vptr store, the shape VC7.1 gives only an implicit destructor of a class with nothing of its own to
 // destroy (a user-declared empty destructor stores ??_7CCoda3DSource first); GameCODA 2.10 CODAApi.lib emits it as a pick-any COMDAT.
#endif
 virtual bool Is3D()const;
#ifdef FABLE_RETAIL_CCODA3DSOURCE_FILTERS
 // Retail opt-in (CX1_CODAFILT_1, rows 0x00C41880 / 0x00C418A0): the GameCODA SDK 2.10 Coda3DSource.obj overrides of the CCodaSource filter
 // slots (6 and 7 of the 3D source vftable 0x012B5AB0); needs FABLE_RETAIL_CCODASOURCE_EAX for the base declarations. Add-only.
 virtual void SetLPFilter(const _CLPFILTER* pFilter);
 virtual void SetEQFilter(const _CEQFILTER* pFilter);
#endif
#ifdef FABLE_RETAIL_CCODA3DSOURCE_EFFECTIVEGAIN
 // Retail opt-in (row 0x00C412D0): the override of slot 5 of CCodaSource (vftable 0x012B5AB0), as in engine/CCoda2DSource.h. Declaration only; needs
 // FABLE_RETAIL_CCODASOURCE_EAX. Add-only.
 virtual float GetEffectiveGain() const;
#endif
#ifdef FABLE_RETAIL_CCODA3DSOURCE_ALLOCATEVOICE
 // Retail opt-in (row 0x00C418C0): the override of slot 8 of CCodaSource (vftable 0x012B5AB0), protected as in the GameCODA SDK 2.10. Declaration only;
 // needs FABLE_RETAIL_CCODASOURCE_EAX and FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE.
protected:
 virtual int AllocateVoice(const CSalBuffer* pBuffer, CSalVoice** ppVoice);
public:
#endif
#if defined(FABLE_RETAIL_CCODA3DSOURCE_SETTERS) && !defined(FABLE_RETAIL_SOUND_POSITION_WRAPPERS)
 // Retail opt-in (rows 0x00C41440..0x00C415E0): the GameCODA SDK 2.10 change-tested setters, out of line in CODAApi.lib Coda3DSource.obj and
 // byte-identical there. Declarations only, for the callers that call them; SetParams 0x00C41C40 and the setters' own rows see the bodies below.
 void SetMaxDistance(float value);                         // 0x00C41440
 void SetMinDistance(float value);                         // 0x00C41470
 void SetRefDistance(float value);                         // 0x00C414A0
 void SetRolloff(float value);                             // 0x00C414D0
 void SetDoppler(float value);                             // 0x00C41500
 void SetConeInner(unsigned int value);                    // 0x00C41530
 void SetConeOuter(unsigned int value);                    // 0x00C41550
 void SetConeOuterGain(float value);                       // 0x00C41570
 void SetDirect(int value);                                // 0x00C415A0
 void SetDirectHF(int value);                              // 0x00C415C0
 void SetMacroFx(float value);                             // 0x00C415E0
#endif
#ifdef FABLE_RETAIL_CCODA3DSOURCE_SETENVFXPARAMS
 void SetEnvFxParams(const _C3DSOURCEENVFX& params);       // 0x00C41E40; opt-in (rows 0x00C41E40, 0x00C4EA30): GameCODA SDK 2.10 Coda3DSource.obj. Declaration only.
#endif
#ifdef FABLE_RETAIL_SOUND_POSITION_WRAPPERS
 void SetPosition(const CCodaVector&);
 void SetVelocity(const CCodaVector&);
 void SetConeDirection(const CCodaVector&);
 void SetParams(const struct _C3DSOURCE&);
 void SetMaxDistance(float value) {
     if (m_fMaxDistance != value) {
         m_fMaxDistance = value;
         m_ffCommit |= 0x40000;
     }
 }
 void SetMinDistance(float value) {
     if (m_fMinDistance != value) {
         m_fMinDistance = value;
         m_ffCommit |= 0x40000;
     }
 }
 void SetRefDistance(float value) {
     if (m_fRefDistance != value) {
         m_fRefDistance = value;
         m_ffCommit |= 0x40000;
     }
 }
 void SetConeInner(unsigned int value) {
     if (m_uiConeInner != value) {
         m_uiConeInner = value;
         m_ffCommit |= 0x100000;
     }
 }
 void SetConeOuter(unsigned int value) {
     if (m_uiConeOuter != value) {
         m_uiConeOuter = value;
         m_ffCommit |= 0x100000;
     }
 }
 void SetConeOuterGain(float value) {
     if (m_fConeOuterGain != value) {
         m_fConeOuterGain = value;
         m_ffCommit |= 0x200000;
     }
 }
 void SetRolloff(float value) {
     if (m_fRolloff != value) {
         m_fRolloff = value;
         m_ffCommit |= 0x40000;
     }
 }
 void SetDoppler(float value) {
     if (m_fDoppler != value) {
         m_fDoppler = value;
         m_ffCommit |= 0x10000;
     }
 }
 void SetDirect(int value) {
     if (m_iDirect != value) {
         m_iDirect = value;
         m_ffCommit |= 0x400000;
     }
 }
 void SetDirectHF(int value) {
     if (m_iDirectHF != value) {
         m_iDirectHF = value;
         m_ffCommit |= 0x400000;
     }
 }
#endif

 void Commit(const CCodaObjectList&,const CCodaObjectList&,unsigned int);
#ifdef FABLE_RETAIL_CSALSW3D_CALCPARAMS
 // Retail opt-in (hand4c w24, row 0x00C54C10 CSalSw3DVoice::CalcParams): SDK 2.10 CodeView public accessor
 // ?Get3DParams@CCoda3DSource@@QBEABUCODA3DSOURCE@@XZ (the CODAApiDbg CalcParams calls it); the release reads m_3D in place.
 const CODA3DSOURCE& Get3DParams()const{return m_3D;}
#endif
#ifdef FABLE_RETAIL_CCODA3DSOURCE_HRTFMODE
 // NF445 opt-in (row 0x00C556E0 CSalSw3DVoice::Create): SDK 2.10 CodeView public accessor CCoda3DSource::GetHrtfMode (returns
 // CHRTFMODE m_HrtfMode); the release reads it in place (0x00C55727 `mov eax,[eax+1CCh]`, retail offset of m_HrtfMode).
 CHRTFMODE GetHrtfMode()const{return m_HrtfMode;}
#endif
#ifdef FABLE_RETAIL_CCODA3DSOURCE_COMMIT
 // Retail opt-in (hand3c, row 0x00C41FB0 Commit): the SDK 2.10 private helpers Commit uses. IsHeadRelative / IsMaxDistanceMuted are the Dbg
 // COMDAT ?IsHeadRelative@ / ?IsMaxDistanceMuted@CCoda3DSource@@ABE_NXZ bodies (status bits 0x40000 / 0x80000); the five Calc* are out of line (CODAApi.lib Commit
 // relocations at the retail call sites): 0x00C418F0, 0x00C41990, 0x00C41A20, 0x00C41A70, 0x00C41BB0.
private:
 bool IsHeadRelative()const{return (m_ffStatus & 0x40000) != 0;}
 bool IsMaxDistanceMuted()const{return (m_ffStatus & 0x80000) != 0;}
 float CalcDirectionAndDistance(CCodaVector& vDirection, const CCodaVector& cvPosition);
 float CalcDistanceGain()const;
 float CalcDoppler()const;
 float CalcConeGain()const;
 float CalcEnvFxGain(float fRolloff)const;
#endif
private:
 CODA3DSOURCE m_3D;
 CCodaVector m_vPosition;
 CCodaVector m_vVelocity;
 CCodaVector m_vConeDirection;
 float m_fMaxDistance;
 float m_fMinDistance;
 float m_fRefDistance;
 float m_fRolloff;
 float m_fDoppler;
 unsigned int m_uiConeInner;
 unsigned int m_uiConeOuter;
 float m_fConeOuterGain;
 int m_iDirect;
 int m_iDirectHF;
 _C3DSOURCEENVFX m_EnvFx;
 CHRTFMODE m_HrtfMode;
 float (FABLE_STDCALL *m_pfnDistanceCallback)(void * ,void * ,float ,unsigned int );
 unsigned int m_DistanceCallbackData;
 unsigned int m_ffCommit;
};
inline CCoda3DSource* CCodaSource::Get3D()const{return Is3D()?static_cast<CCoda3DSource*>(const_cast<CCodaSource*>(this)):0;}
#endif
