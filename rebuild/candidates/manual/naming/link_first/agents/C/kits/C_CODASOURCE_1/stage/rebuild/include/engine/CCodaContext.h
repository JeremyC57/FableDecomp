// Retail opt-in (Codex pass20): SDK CodeView and native00c3d470; PROCESS branch only, default preserved.
#ifndef FABLE_CCODACONTEXT_H
#define FABLE_CCODACONTEXT_H
#if defined(FABLE_RETAIL_CCODACONTEXT_SETERROR) || (defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE))
#include "engine/CODA_PlatformTypes.h"
#endif
#include "engine/CCodaObjectBase.h"
#if defined(FABLE_RETAIL_CODA_OUTPUT_CONFIG) || defined(FABLE_RETAIL_CCODACONTEXT_SETTINGS)
#include "engine/CodaProcessingTypes.h"
#endif
#ifdef FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CodaPlatformDesc.h"
#endif
// Layout: SDK 2.10 CodeView member names; native offsets are 12 bytes below the SDK debug donor.
// The SDK release also retains eight more base bytes than this native fork; see VENDOR_COMPILER_EVIDENCE.txt.
// Native 00c3d030 confirms all accessed offsets, and list stride 0x14.
typedef struct _CRESOURCEDESC {                         // CODA.h (SDK 2.10 ProgrammingReference: CODA_Create's parameter)
    int n2DSources;
    int n3DSources;
    int nListeners;
    int nEnvironments;
} CRESOURCEDESC;
class CSalPlatform;
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
class CCodaSource;
#endif
class CCoda2DSource;
class CCoda3DSource;
class CCodaListener;
class CCodaEnvironment;
class CCodaEAX;
class CCodaObject;
class CCodaObjectList : public CCodaObjectBase { public: // SDK 2.10 CodeView, 20 bytes
#ifdef FABLE_RETAIL_CCODACONTEXT_PROCESS
    CCodaObject* GetObjects()const{return m_pObjects;}
#endif
#if (defined(FABLE_RETAIL_CCODA3DSOURCE_COMMIT) || defined(FABLE_RETAIL_CCODA_BUFFERS)) && !defined(FABLE_RETAIL_CCODACONTEXT_PROCESS)
    // Retail opt-in (hand3c, row 0x00C41FB0): SDK 2.10 CodeView ?GetObjects@CCodaObjectList@@QBEPAVCCodaObject@@XZ (Dbg COMDAT:
    // return m_pObjects); the same body as the PROCESS branch above.
    CCodaObject* GetObjects()const{return m_pObjects;}
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
    CCodaObject* GetFree() const;
    void RemoveFree();
    void Add(CCodaObject*);
#endif
#ifdef FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
    void CreateStatic(CCodaObject*,unsigned int,unsigned int);
#endif
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_API
    // Retail opt-in (CX1_CODALIST_1; add-only, default off): the SDK 2.10 CCodaObjectList members, each byte-identical to
    // CODAApi.lib ObjectList.obj: CreateStatic 0x00C3C8C0, Release 0x00C3C930, GetFree 0x00C3C9A0, Add 0x00C3C9B0, Remove 0x00C3C9E0,
    // AddFree 0x00C3CA00, RemoveFree 0x00C3CA30, RemoveFreeObject 0x00C3CA50 (the profiles above declare some of them already).
#ifndef FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
    void CreateStatic(CCodaObject*,unsigned int,unsigned int);
#endif
    void Release();
#ifndef FABLE_RETAIL_CCODACONTEXT_CREATE3D
    CCodaObject* GetFree() const;
    void RemoveFree();
    void Add(CCodaObject*);
#endif
    void Remove(CCodaObject*);
    void AddFree(CCodaObject*);
    void RemoveFreeObject(CCodaObject*);
#endif
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_ISCREATED
    // Retail opt-in (row 0x00C3C980): the SDK 2.10 ?IsCreated@CCodaObjectList@@QBE_NXZ (CODAApi.lib ObjectList.obj, 23 bytes, byte-identical).
    bool IsCreated() const;
#endif
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_EQ
    // Retail opt-in (CX1_CODAVOICE_1): the SDK 2.10 inline ??8CCodaObjectList@@QBE_NABV0@@Z (SalContext.obj pick-any COMDAT, 33 bytes):
    // the same two chains. CSalContext::ReleaseVoice 0x00C4D070 expands it.
    bool operator==(const CCodaObjectList& o) const { return m_pObjects == o.m_pObjects && m_pFree == o.m_pFree; }
#endif
#ifdef FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
    // Retail opt-in (CX1_CODALISTCD_1; add-only, default off): the SDK 2.10 out-of-line constructor ??0CCodaObjectList@@QAE@XZ
    // (CODAApi.lib ObjectList.obj, strong COMDAT, 27 bytes; native 0x00C3C8A0) and destructor ??1CCodaObjectList@@UAE@XZ (strong,
    // 38 bytes; native 0x00C3CAA0, EH-framed in the /EHsc fork build). Retail vftable 0x012B586C: slot 0 ??_G 0x00C3CB00.
    CCodaObjectList();
    ~CCodaObjectList();
#endif
    int GetNumFree() const { return m_nFree; }
private:
    CCodaObject* m_pObjects;                             // +0x04
    CCodaObject* m_pFree;                                // +0x08
    int m_nFree;                                         // +0x0c
    unsigned int m_nObjects;                             // +0x10
};
#if !defined(FABLE_RETAIL_CCODACONTEXT_SETERROR) && !defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) && !defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) && !defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE) && !defined(FABLE_RETAIL_CCODAOBJECTLIST_API)
class CCodaObject : public CCodaObjectBase { };
#endif // Original context base has no object-list links in native
//          // release layout: vptr only (debug adds m_DebugTest/links)
#if defined(FABLE_RETAIL_CCODACONTEXT_SETERROR) || defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) || (defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE)) || defined(FABLE_RETAIL_CCODAOBJECTLIST_API)
class CCodaContext : public CCodaObjectBase { public:
#else
class CCodaContext : public CCodaObject { public:
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_LIFETIME
    // Retail opt-in (rows 0x00C3D7D0, 0x00C3CB30, 0x00C3D160; default off): SDK 2.10 ??0 / ??1CCodaContext@@ and ?Release@CCodaContext@@UAEXXZ.
    // Retail's vtable 0x012B5870 has two slots, ??_G 0x00C3CBB0 and Release 0x00C3D160; the SDK's IsXxx queries between them are absent.
    CCodaContext();
    virtual ~CCodaContext();
    virtual void Release();
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
    // Retail opt-in (rows 0x00C3DF10, 0x00C3DDE0, 0x00C3D6A0; default off): SDK 2.10 members, matched by their calls.
    CCodaEAX* CreateEAX();
    CCodaEnvironment* CreateEnvironment();
    void ReleaseEnvironment(CCodaEnvironment* pEnvironment);
#endif

#ifdef FABLE_RETAIL_CCODACONTEXT_LISTENERS
    // Retail opt-in (GEN_SDK_3, rows 0x00C3DCD0, 0x00C3D660; default off): SDK 2.10 ?CreateListener@ and ?ReleaseListener@CCodaContext@@ (CodaContext.obj).
    CCodaListener* CreateListener();
    void ReleaseListener(CCodaListener* pListener);
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_SETTINGS
    // Retail opt-in (GEN_SDK_3, rows 0x00C3D310, 0x00C3D3E0; default off): SDK 2.10 ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z and
    // ?SetMacroFxFactor@CCodaContext@@QAEXM@Z (CodaContext.obj). The arguments of the enumeration: 0 C_COORDS_LHS, 1 C_COORDS_RHS (CODA.h).
    void SetCoords(CCOORDINATES coords);
    void SetMacroFxFactor(float fFactor);
#endif
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
    bool SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation);
private:
    void SetValidSpeakers(COUTPUTCONFIG config);
public:
#endif
#ifdef FABLE_RETAIL_SOUND_POSITION_WRAPPERS
    void Commit();
#endif
#if defined(FABLE_RETAIL_CCODACONTEXT_SETERROR) || (defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE))
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
    void SetError(int error);
    CCoda3DSource* Create3DSource(unsigned int ffCaps);
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE2D
    // Original SDK CodeView and native00C3DA60; same owner/public calling convention.
    CCoda2DSource* Create2DSource(unsigned int ffCaps);
#endif
    void ReleaseSource(CCodaSource*);
#else
    void SetError(int);
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_PROCESS
    void Process();
#endif
#endif
#ifdef FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
    bool Create(const CRESOURCEDESC*,const CPLATFORMDESC*);
#endif
#ifdef FABLE_RETAIL_PASS22_CCODA3D_CREATE
    CSalPlatform& GetSal(){return *m_pSal;}
    unsigned int GetHFReference()const{return m_uiHFReference;}
#ifdef FABLE_RETAIL_CCODACONTEXT_GETUPDATE
    // Retail opt-in (row 0x00C43A10; default off): SDK 2.10 ?GetUpdate@CCodaContext@@QBEIXZ (an in-class body).
    unsigned int GetUpdate()const{return m_ffUpdate;}
#endif
#ifdef FABLE_RETAIL_CCODA3DSOURCE_COMMIT
    // Retail opt-in (hand3c, row 0x00C41FB0): SDK 2.10 CodeView ?GetZAxis@CCodaContext@@QBEMXZ (Dbg COMDAT: return m_fZAxis;
    // retail 0x00C4215E `fld [0x0143BBE4]` = CODA + 0x8C).
    float GetZAxis()const{return m_fZAxis;}
    // ?GetDopplerSpeed@ / ?GetRolloffFactor@CCodaContext@@QBEMXZ (Dbg COMDATs; retail 0x0143BBF0 / 0x0143BBF8 = CODA + 0x98 / + 0xA0).
    float GetDopplerSpeed()const{return m_fDopplerSpeed;}
    float GetRolloffFactor()const{return m_fRolloffFactor;}
#endif
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_PLAYCALLBACK
    // Retail opt-in (rows 0x00C3D2D0, 0x00C3D2F0 and 0x00C42DD0; needs the member tail): GameCODA SDK 2.10 CodaContext.obj
    // ?GetPlayCallback@CCodaContext@@QAEXPAP6GXPAXII@ZPAI@Z (27 bytes) and ?SetHFReference@CCodaContext@@QAEXI@Z (31 bytes). Declarations only.
    void GetPlayCallback(void (FABLE_STDCALL **ppfnCallback)(void*, unsigned int, unsigned int), unsigned int* pCallbackData);
    void SetHFReference(unsigned int uiFrequency);
#endif
    CRESOURCEDESC* GetResourceCounts(CRESOURCEDESC* pResourceDesc) const;   // descriptive name: absent from SDK 2.10
#ifdef FABLE_RETAIL_CSALSW3D_CALCPARAMS
    // Retail opt-in (hand4c w24, row 0x00C54C10; needs the member tail: define FABLE_RETAIL_PASS22_CCODA3D_CREATE too): SDK 2.10
    // CodeView public accessors ?GetEAX@CCodaContext@@QBEPAVCCodaEAX@@XZ / ?GetDistanceUnits@ / ?GetMacroFxFactor@ (QBEMXZ).
    CCodaEAX* GetEAX()const{return m_EAX;}
    float GetDistanceUnits()const{return m_fDistanceUnits;}
    float GetMacroFxFactor()const{return m_fMacroFxFactor;}
#endif
private:
    CSalPlatform* m_pSal;                                // +0x04
    CCoda2DSource* m_2DSourceMem;                                 // +0x08
    CCoda3DSource* m_3DSourceMem;                                 // +0x0c
    CCodaListener* m_ListenerMem;                                 // +0x10
    CCodaEnvironment* m_EnvironmentMem;                              // +0x14
    CCodaEAX* m_EAX;                                         // +0x18
    CCodaObjectList m_2DSources;                         // +0x1c (m_nFree +0x28)
    CCodaObjectList m_3DSources;                         // +0x30
    CCodaObjectList m_Listeners;                         // +0x44
    CCodaObjectList m_Environments;                      // +0x58
    int m_nMax2DSources;                                 // +0x6c
    int m_nMax3DSources;                                 // +0x70
    int m_nMaxListeners;                                 // +0x74
    int m_nMaxEnvironments;                              // +0x78
#if defined(FABLE_RETAIL_CCODACONTEXT_SETERROR) || (defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE))
    void (FABLE_STDCALL *m_pfnErrorCallback)(int );
    void (FABLE_STDCALL *m_pfnPlayCallback)(void * ,unsigned int ,unsigned int );
    unsigned int m_PlayCallbackData;
    unsigned int m_uiHFReference;
    float m_fZAxis;
    float m_fDistanceUnits;
    float m_fDopplerFactor;
    float m_fDopplerSpeed;
    float m_fMacroFxFactor;
    float m_fRolloffFactor;
    unsigned int m_ffUpdate;
#else
    unsigned char UnmodelledTail[0x2c];
#endif
// // SDK release size 0xa8; no tail member used here.
};
#ifdef FABLE_RETAIL_CCODA_BUFFERS
// Retail opt-in (rows 0x00C3CDE0, 0x00C3D160; default off): SDK 2.10 Buffer globals, the list at 0x0143BC00 and the function at 0x00C3CDE0.
class CSalBuffer;
extern CCodaObjectList CODA_Buffers;
void __cdecl CodaReleaseBuffer(CSalBuffer* pBuffer);
#endif
#if defined(FABLE_RETAIL_CCODACONTEXT_CREATE3D) || (defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE))
// Retail opt-in (Codex pass20): SDK SetError reads the process-wide latch, then calls this context's callback.
extern int CODA_Error;
extern CCodaContext CODA;
// FABLE_RETAIL_CCODACONTEXT_SETERROR_CALL (rows 0x00C33DC0, 0x00C35EC0; default off): SetError stays a call, 0x00C3D090.
#if (defined(FABLE_RETAIL_CCODACONTEXT_CREATE3D) || defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE)) && !defined(FABLE_RETAIL_CCODACONTEXT_SETERROR_CALL)
inline void CCodaContext::SetError(int error) {
 if(CODA_Error==0) { CODA_Error=error; if(m_pfnErrorCallback)m_pfnErrorCallback(error); }
}
#endif // existing inline-body profiles
#endif
#endif
