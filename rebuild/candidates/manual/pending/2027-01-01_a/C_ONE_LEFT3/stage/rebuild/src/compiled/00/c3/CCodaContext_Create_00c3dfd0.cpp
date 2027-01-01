// CCodaContext::Create [0x00C3DFD0] -- create the platform and each requested static source/listener/environment resource array.
// Leaf: ?Create@CCodaContext@@QAE_NPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3DFD0, 642 bytes, `ret 8`.
//
// Unit: the eight functions of GameCODA 2.10's CodaContext.cpp from 0x00C3D090 to 0x00C3E252, in the order of Fable.exe; the rows of the other seven include
// this file. Names: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj (one source).
// CCodaContext::SetError 0x00C3D090 is an ordinary function. The seven behind it expand it, because its body stands before them in the same file; the callers in
// the other files of the library call it.
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_SETERROR_CALL   // no body from the header: SetError is defined here
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW   // the vector deleting destructors free the array with CodaFree 0x00C3C370
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE   // the slots of the class table
#define FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_CTOR
#define FABLE_RETAIL_CCODA3DSOURCE_EFFECTIVEGAIN
#define FABLE_RETAIL_CCODA3DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA3DSOURCE_ALLOCATEVOICE   // the nine slots of the class table 0x012B5AB0
#define FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
#define FABLE_RETAIL_CCODAEAX_LIFETIME
#include "engine/CCodaContext.h"
#include "engine/CCodaObject.h"
#include "engine/CCoda2DSource.h"
#include "engine/CCoda3DSource.h"
#include "engine/CodaCaps.h"
#include "engine/CCodaListener.h"
#include "engine/CodaEnvironment.h"
#include "engine/CCodaEAX.h"
#include "engine/CSalPlatform.h"

FABLE_STATIC_ASSERT(sizeof(CCodaContext)==168);
FABLE_STATIC_ASSERT(sizeof(CCodaSource)==252);
FABLE_STATIC_ASSERT(sizeof(CCoda2DSource)==444);
FABLE_STATIC_ASSERT(sizeof(CCoda3DSource)==476);

// 0x00C3D090, 35 bytes: keep the first error of the library in CODA_Error 0x0143BB48 and hand it to the callback.
void CCodaContext::SetError(int error)
{
    if (CODA_Error == 0) {
        CODA_Error = error;
        if (m_pfnErrorCallback)
            m_pfnErrorCallback(error);
    }
}

// 0x00C3DA00
bool CCodaContext::SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation)
{
    int error = m_pSal->SetOutputConfig(config, speakerSeparation);
    if (!error) {
        SetValidSpeakers(config);
        m_ffUpdate |= 0x8e02;
        return true;
    }
    CODA.SetError(error);
    return false;
}

// 0x00C3DA60
CCoda2DSource* CCodaContext::Create2DSource(unsigned int ffCaps)
{
 CCoda2DSource* pSource;
 if(m_nMax2DSources>0){
  CCodaObject* pObject=m_2DSources.GetFree();
  if(!pObject){CODA.SetError(-9);pSource=0;}
  else pSource=static_cast<CCodaSource*>(pObject)->Get2D();
 }else if(m_nMax2DSources==-1)pSource=new CCoda2DSource;
 else {CODA.SetError(-9);pSource=0;}
 if(!pSource)return pSource;
 if(!pSource->Create(ffCaps)){ReleaseSource(pSource);pSource=0;}
 if(m_nMax2DSources>0)m_2DSources.RemoveFree();
 m_2DSources.Add(pSource);
 return pSource;
}

// 0x00C3DB80
CCoda3DSource* CCodaContext::Create3DSource(unsigned int ffCaps)
{
 unsigned int ffSupported=g_SalCaps.SW3DVoice.ffCaps|g_SalCaps.HW3DVoice.ffCaps;
 unsigned int ffInvalid=ffCaps&~ffSupported;
 if(ffInvalid){CODA.SetError(-8);return 0;}
 CCoda3DSource* pSource;
 if(m_nMax3DSources>0){
  CCodaObject* pObject=m_3DSources.GetFree();
  if(!pObject){CODA.SetError(-9);pSource=0;}
  else pSource=static_cast<CCodaSource*>(pObject)->Get3D();
 }else if(m_nMax3DSources==-1)pSource=new CCoda3DSource;
 else {CODA.SetError(-9);pSource=0;}
 if(!pSource)return pSource;
 if(!pSource->Create(ffCaps)){ReleaseSource(pSource);pSource=0;}
 if(m_nMax3DSources>0)m_3DSources.RemoveFree();
 m_3DSources.Add(pSource);
 return pSource;
}

// 0x00C3DCD0
CCodaListener* CCodaContext::CreateListener()
{
    CCodaListener* pListener = 0;
    if (m_nMaxListeners > 0) {
        pListener = static_cast<CCodaListener*>(m_Listeners.GetFree());
    } else if (m_nMaxListeners == -1) {
        pListener = new CCodaListener;
    } else {
        CODA.SetError(-9);
    }
    if (!pListener)
        return 0;
    if (!pListener->Create()) {
        ReleaseListener(pListener);
        pListener = 0;
    }
    if (m_nMaxListeners > 0)
        m_Listeners.RemoveFree();
    m_Listeners.Add(pListener);
    return pListener;
}

// 0x00C3DDE0
CCodaEnvironment* CCodaContext::CreateEnvironment()
{
    CCodaEnvironment* pEnvironment = 0;
    if (m_nMaxEnvironments > 0) {
        pEnvironment = static_cast<CCodaEnvironment*>(m_Environments.GetFree());
    } else if (m_nMaxEnvironments == -1) {
        pEnvironment = new CCodaEnvironment;
    } else {
        CODA.SetError(-9);
    }
    if (!pEnvironment)
        return 0;
    int error = pEnvironment->Create();
    if (error) {
        CODA.SetError(error);
        ReleaseEnvironment(pEnvironment);
        pEnvironment = 0;
    }
    if (m_nMaxEnvironments > 0)
        m_Environments.RemoveFree();
    m_Environments.Add(pEnvironment);
    return pEnvironment;
}

// 0x00C3DF10
CCodaEAX* CCodaContext::CreateEAX()
{
    CCodaEAX* pEAX = new CCodaEAX(m_pSal->HasEAXHardwareSupport());
    if (!pEAX)
        return 0;
    m_EAX = pEAX;
    int error = pEAX->Create();
    if (error) {
        CODA.SetError(error);
        pEAX->Release();
        delete pEAX;
        pEAX = 0;
    }
    return pEAX;
}

// 0x00C3DFD0; its arrays make the compiler write the vector deleting destructors 0x00C3D8B0 0x00C3D910 0x00C3D9A0 0x00C3D0F0.
bool CCodaContext::Create(const CRESOURCEDESC* pcResources,const CPLATFORMDESC* pcPlatform)
{
    int nError=CSalContext::Create(pcResources,pcPlatform,&m_pSal);
    if(nError) {
        CODA.SetError(nError);
        return false;
    }
    if(pcResources) {
        m_nMax2DSources=pcResources->n2DSources;
        m_nMax3DSources=pcResources->n3DSources;
        m_nMaxListeners=pcResources->nListeners;
        m_nMaxEnvironments=pcResources->nEnvironments;
    }
    if(m_nMax2DSources>0) {
        m_2DSourceMem=new CCoda2DSource[m_nMax2DSources];
        if(!m_2DSourceMem)return false;
        m_2DSources.CreateStatic(m_2DSourceMem,sizeof(CCoda2DSource),m_nMax2DSources);
    }
    if(m_nMax3DSources>0) {
        m_3DSourceMem=new CCoda3DSource[m_nMax3DSources];
        if(!m_3DSourceMem)return false;
        m_3DSources.CreateStatic(m_3DSourceMem,sizeof(CCoda3DSource),m_nMax3DSources);
    }
    if(m_nMaxListeners>0) {
        m_ListenerMem=new CCodaListener[m_nMaxListeners];
        if(!m_ListenerMem)return false;
        m_Listeners.CreateStatic(m_ListenerMem,sizeof(CCodaListener),m_nMaxListeners);
    }
    if(m_nMaxEnvironments>0) {
        m_EnvironmentMem=new CCodaEnvironment[m_nMaxEnvironments];
        if(!m_EnvironmentMem)return false;
        m_Environments.CreateStatic(m_EnvironmentMem,sizeof(CCodaEnvironment),m_nMaxEnvironments);
    }
    m_EAX=0;
    return true;
}
