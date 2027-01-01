// Retail opt-in (Codex pass20): SDK CodeView and native00c3d470; PROCESS branch only, default preserved.
#ifndef FABLE_CODA_ENVIRONMENT_H
#define FABLE_CODA_ENVIRONMENT_H
// GameCODA2.10 public structures and original SDK COFF types.
#include "engine/CCodaObjectBase.h"
typedef unsigned int CUINT32;
typedef struct _CVECTOR                             /* Cartesian vector structure for listener and  */
{                                                   /* 3D source parameters                         */
    float   x;                                      /* X, Y, Z co-ordinates                         */
    float   y;
    float   z;
}
CVECTOR;
typedef struct _CENVIRONMENT                        /* Environment parameters                       */
{                                       
    CVECTOR vReflectionsPan;                        /* Reflections position control vector          */
    CVECTOR vReverbPan;                             /* Reverb position control vector               */
    int     iLevel;                                 /* in mB                                        */
    int     iLevelHF;                               /* in mB                                        */
    int     iLevelLF;                               /* in mB                                        */
    float   fDecayTime;                             /* -60 dB decay time in seconds                 */
    float   fDecayHFRatio;                          /* Fraction of time for HF to decay             */
    float   fDecayLFRatio;                          /* Fraction of time for LF to decay             */
    int     iReflections;                           /* Early reflections level in mB                */
    float   fReflectionsDelay;                      /* Early reflections delay in seconds           */
    int     iReverb;                                /* Late reverberation level in mB               */
    float   fReverbDelay;                           /* Late reverberation delay in seconds          */
    float   fSize;                                  /* Room size in metres                          */                      
    float   fDiffusion;                             /* 0 - 1                                        */
    float   fDensity;                               /* 0 - 1                                        */
    float   fEchoTime;                              /* Time lag between echoes in seconds           */
    float   fEchoDepth;                             /* Echo effect strength                         */
    float   fModulationTime;                        /* Pitch modulation period in seconds           */         
    float   fModulationDepth;                       /* Pitch modulation strength                    */
    CUINT32 uiHFReference;                          /* Frequency for HF effects                     */
    CUINT32 uiLFReference;                          /* Frequency for LF effects                     */
    float   fRolloff;                               /* Rolloff with distance                        */
    int     iAirAbsorptionHF;                       /* Air absorption in mB/unit                    */
}
CENVIRONMENT;
#if defined(FABLE_RETAIL_CCODACONTEXT_PROCESS) || defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) || defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE)
#include "engine/CCodaObject.h"
#else
class CCodaObject:public CCodaObjectBase {
public:
 virtual ~CCodaObject();
private:
 CCodaObject* m_pPrev;
 CCodaObject* m_pNext;
};
#endif
class CSalReverb;
class CCodaEnvironment:public CCodaObject {
public:
 virtual ~CCodaEnvironment();
#if defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) && !defined(FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME)   // the unit of CodaContext.cpp, row 0x00C3DFD0, has both
 CCodaEnvironment();
#endif
#ifdef FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
 // Retail opt-in (rows 0x00C3CEC0, 0x00C3DDE0, 0x00C40750 .. 0x00C40830; default off): SDK 2.10 members. Retail's vtable 0x012B5A84 has the destructor slot
 // only, so Release is no virtual function here (the SDK declares it virtual).
#ifdef FABLE_RETAIL_CCODAENVIRONMENT_CTOR_DECLARED
 CCodaEnvironment();                                    // rows 0x00C3CEC0, 0x00C3D0F0: no copy of the inline constructor of their own
#else
 CCodaEnvironment():m_pReverb(0){}
#endif
 int Create();
 void Release();
 void SetParams(const CENVIRONMENT& params);
#ifndef FABLE_RETAIL_CCODACONTEXT_PROCESS
 void Commit();
private:
 static unsigned int m_ffSourceCommit;
public:
#endif
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_PROCESS
 void Commit();
 void Process();
 static unsigned int GetSourceCommit(){return m_ffSourceCommit;}
 static void ClearSourceCommit(){m_ffSourceCommit=0;}
private:
 static unsigned int m_ffSourceCommit;
public:
#endif
 const CENVIRONMENT& GetParams()const{return m_Params;}
#ifdef FABLE_RETAIL_CCODAENVIRONMENT_SETTERS
 // Retail opt-in (rows 0x00C40C70, 0x00C40CC0, 0x00C40CF0; default off): SDK 2.10 CodaEnvironment.obj. Declarations only.
 void SetHFReference(unsigned int frequency);
 void SetRolloff(float rolloff);
 void SetAirAbsorptionHF(int absorption);
#endif
 unsigned int GetCommit()const{return m_ffCommit;}
private:
 CENVIRONMENT m_Params;
 unsigned int m_ffCommit;
 CSalReverb* m_pReverb;
};
#endif
