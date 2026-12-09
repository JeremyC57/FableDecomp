#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWFILTER_CTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalSwBaseVoice.h"
#ifdef P_BASE_DTOR
CSalBaseVoice::~CSalBaseVoice() { if ((unsigned char)~(unsigned char)(m_ffParams >> 31) & 1) Release(); }
#endif
#ifdef P_BASE_CTOR
CSalBaseVoice::CSalBaseVoice() { m_ffParams = 0x80000000; }
#endif
#ifdef P_BASE_REL
void CSalBaseVoice::Release() { m_ffParams = 0x80000000; }
#endif
#ifdef P_SW_REL
void CSalSwBaseVoice::Release() { m_PlayBuffer.Release(); m_pcBuffer = 0; CSalBaseVoice::Release(); }
#endif
#ifdef P_SW_DTOR
inline CSalSwBuffer::~CSalSwBuffer() {}
CSalSwBaseVoice::~CSalSwBaseVoice() { if ((unsigned char)~(unsigned char)(m_ffParams >> 31) & 1) Release(); }
#endif
#ifdef P_SW_CTOR
CSalSwBaseVoice::CSalSwBaseVoice()
{
    m_FormatBuffer.Create(m_asFormatBuffer, 0x80, 2, 1, 0, 0);
    m_ProcessBuffer.Create(m_asProcessBuffer, 0x80, 2, 6, 0, 0);
}
#endif
