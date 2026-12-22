// CSalOpenAL::CSalOpenAL() -- own table 0x012B8C18, the mixer member, no library loaded, every entry point empty
// Leaf: ??0CSalOpenAL@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55CD0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ??0CSalOpenAL@@QAE@XZ (the same callees: ??0CSalSysMixerCtrl, ClearALFunctionPointers).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ??0CParticleTypePair_00c55cd0@@QAE@XZ.
// Shape: the two bodies before the constructor are those of 0x00C55B70 and 0x00C55C80, which precede it in retail. VC7.1 expands the second and sees that the first cannot
//   throw, so no EH state is stored after the member constructor.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_DESTRUCTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOpenAL.h"

inline void CSalOpenAL::ClearALFunctionPointers(bool all)
{
    if (all || m_bRouter) {
        m_pGenBuffers = 0;
        m_pDeleteBuffers = 0;
        m_pIsBuffer = 0;
        m_pBufferData = 0;
        m_pGetBufferF = 0;
        m_pGetBufferI = 0;
        m_pGenSources = 0;
        m_pDeleteSources = 0;
        m_pIsSource = 0;
        m_pSourceF = 0;
        m_pSourceFv = 0;
        m_pSource3f = 0;
        m_pSourceI = 0;
        m_pGetSourceF = 0;
        m_pGetSourceFv = 0;
        m_pGetSourceI = 0;
        m_pSourcePlay = 0;
        m_pSourcePlayV = 0;
        m_pSourcePause = 0;
        m_pSourcePauseV = 0;
        m_pSourceStop = 0;
        m_pSourceStopV = 0;
        m_pSourceRewind = 0;
        m_pSourceRewindV = 0;
        m_pSourceQueueBuffers = 0;
        m_pSourceUnqueueBuffers = 0;
        m_pListenerF = 0;
        m_pListener3f = 0;
        m_pListenerFv = 0;
        m_pListenerI = 0;
        m_pEnable = 0;
        m_pDisable = 0;
        m_pIsEnabled = 0;
        m_pGetBoolean = 0;
        m_pGetDouble = 0;
        m_pGetFloat = 0;
        m_pGetInteger = 0;
        m_pGetBooleanV = 0;
        m_pGetDoubleV = 0;
        m_pGetFloatV = 0;
        m_pGetIntegerV = 0;
        m_pGetString = 0;
        m_pDistanceModel = 0;
        m_pDopplerFactor = 0;
        m_pDopplerVelocity = 0;
        m_pGetError = 0;
        m_pIsExtensionPresent = 0;
        m_pGetProcAddress = 0;
        m_pGetEnumValue = 0;
        m_pEAXSet = 0;
        m_pEAXGet = 0;
    }
}

inline void CSalOpenAL::ClearFunctionPointers()
{
    ClearALFunctionPointers(true);
    m_pOpenDevice = 0;
    m_pCreateContext = 0;
    m_pMakeContextCurrent = 0;
    m_pCloseDevice = 0;
    m_pDestroyContext = 0;
    m_pSuspendContext = 0;
    m_pProcessContext = 0;
    m_pIsALCExtensionPresent = 0;
    m_pGetALCString = 0;
    m_pDevice = 0;
    m_strDevice = 0;
    m_bRouter = false;
    m_bSuspended = false;
}

CSalOpenAL::CSalOpenAL()
{
    m_hModule = 0;
    m_nRefCount = 0;
    m_bTriedToLoad = false;
    ClearFunctionPointers();
}
