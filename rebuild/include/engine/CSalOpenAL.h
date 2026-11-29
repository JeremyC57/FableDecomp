#ifndef FABLE_CSAL_OPENAL_H
#define FABLE_CSAL_OPENAL_H
#include "CodaEnvironment.h"
#include "EAX40.h"
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CodaPCM.h"
#include "engine/KernelStreaming.h"
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
extern const GUID SAL_EAX30_BufferProperties;
#endif
extern const GUID SAL_EAX30_ListenerProperties;
class CSalHw:public CCodaObjectBase {
public:virtual ~CSalHw();
};
// Layout: SDK CSalOpenAL members; native resolver and global object prove +e8/+f0.
// This retail library version has one extra pointer before those SDK slots.
// Entire 0x1b0 native object is preserved; unmodelled API pointers remain opaque.
class CSalOpenAL:public CSalHw {
public:
 virtual ~CSalOpenAL();
 void* ALGetProcAddress(unsigned char*);
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
 int GetError() {
  if (!m_pGetError)
   m_pGetError = (int (__cdecl*)())GetALProcAddress("alGetError");
  return m_pGetError();
 }
 int EnumToCRESULT(int error) const {
  switch (error) {
  case AL_NO_ERROR: return C_OK;
  case AL_OUT_OF_MEMORY: return C_ERR_OUTOFMEMORY;
  default: return C_ERR_NORESOURCES;
  }
 }
 int CheckError() { return EnumToCRESULT(GetError()); }
 void GenBuffers(unsigned int count, unsigned int* buffers) {
  if (!m_pGenBuffers)
   m_pGenBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alGenBuffers");
  m_pGenBuffers(count,buffers);
 }
 void DeleteBuffers(unsigned int count, unsigned int* buffers) {
  if (!m_pDeleteBuffers)
   m_pDeleteBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alDeleteBuffers");
  m_pDeleteBuffers(count,buffers);
 }
 void BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency) {
  if (!m_pBufferData)
   m_pBufferData = (void (__cdecl*)(unsigned int, int, void*, unsigned int, unsigned int))GetALProcAddress("alBufferData");
  m_pBufferData(buffer,format,data,size,frequency);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifdef FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
 void SourceF(unsigned int source, int param, float value) {
  if (!m_pSourceF)
   m_pSourceF = (void (__cdecl*)(unsigned int, int, float))GetALProcAddress("alSourcef");
  m_pSourceF(source, param, value);
 }
#endif
 unsigned int GetUpdateFlags() const { return m_ffUpdate; }
 void SourceI(unsigned int source, int param, int value) {
  if (!m_pSourceI)
   m_pSourceI = (void (__cdecl*)(unsigned int, int, int))GetALProcAddress("alSourcei");
  m_pSourceI(source, param, value);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
 void SourceQueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers);
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
 float GetHeadroomGain() const { return m_fHeadroomGain; }
 int EAX3SetSource(unsigned int property, unsigned int source, void* value, unsigned int size) {
  return EAXSet(&SAL_EAX30_BufferProperties, property, source, value, size);
 }
 void SourceFv(unsigned int source, int param, float* values) {
  if (!m_pSourceFv) m_pSourceFv = (void (__cdecl*)(unsigned int,int,float*))GetALProcAddress("alSourcefv");
  m_pSourceFv(source,param,values);
 }
#endif
 int EAXSet(const GUID* guid,unsigned int property,unsigned int source,void* value,unsigned int size){
  if(!m_pEAXSet)m_pEAXSet=(int(__cdecl*)(const GUID*,unsigned int,unsigned int,void*,unsigned int))ALGetProcAddress((unsigned char*)"EAXSet");
  return m_pEAXSet(guid,property,source,value,size);
 }
 int EAXSetGlobal(const GUID* guid,unsigned int property,void* value,unsigned int size){return EAXSet(guid,property,0,value,size);}
 int EAX3SetGlobal(unsigned int property,void* value,unsigned int size){return EAXSetGlobal(&SAL_EAX30_ListenerProperties,property,value,size);}
private:
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
 // Inferred: the retail buffer reaches the SDK-private Suspend and Resume bodies.
 // Friendship tests that access path while keeping the SDK private API private.
 friend class CSalOpenALBuffer;
 void* GetALProcAddress(const char* function_name) {
  if (m_bRouter)
   return ALGetProcAddress((unsigned char*)function_name);
  else
   return (void*)::GetProcAddress(m_hModule, function_name);
 }
 void Suspend() {
  if (!m_pSuspendContext)
   m_pSuspendContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule,"alcSuspendContext");
  m_pSuspendContext(m_pContext);
  m_bSuspended = true;
 }
 void Resume() {
  if (!m_pProcessContext)
   m_pProcessContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule,"alcProcessContext");
  m_pProcessContext(m_pContext);
  m_bSuspended = false;
 }
 bool IsSuspended() const { return m_bSuspended; } // Descriptive: native 0x00C4D810.
 HMODULE m_hModule;
 unsigned char Opaque008[0x14];
 void (__cdecl* m_pSuspendContext)(void*);
 void (__cdecl* m_pProcessContext)(void*);
 unsigned char Opaque024[8];
 void (__cdecl* m_pGenBuffers)(unsigned int, unsigned int*);
 void (__cdecl* m_pDeleteBuffers)(unsigned int, unsigned int*);
 unsigned char Opaque034[4];
 void (__cdecl* m_pBufferData)(unsigned int, int, void*, unsigned int, unsigned int);
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifdef FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
 unsigned char Opaque03c[0x14];
 void (__cdecl* m_pSourceF)(unsigned int, int, float);
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
 void (__cdecl* m_pSourceFv)(unsigned int, int, float*);
 unsigned char Opaque058[4];
#else
 unsigned char Opaque054[8];
#endif
#else
 unsigned char Opaque03c[0x20];
#endif
 void (__cdecl* m_pSourceI)(unsigned int, int, int);
#ifdef FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31
 unsigned char Opaque060[0x2c];
 void (__cdecl* m_pSourceQueueBuffers)(unsigned int, unsigned int, unsigned int*);
 unsigned char Opaque090[0x50];
#else
 unsigned char Opaque060[0x80];
#endif
#else
 unsigned char Opaque03c[0xa4];
#endif
 int (__cdecl* m_pGetError)();
 unsigned char Opaque0e4[4];
 void* (__cdecl* m_pGetProcAddress)(unsigned char*);
 unsigned char Opaque0ec[4];
 int (__cdecl* m_pEAXSet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
 unsigned char Opaque0f4[4];
 float m_fHeadroomGain;
 unsigned char Opaque0fc[4];
#else
 unsigned char Opaque0f4[0x0c];
#endif
 void* m_pContext;
 bool m_bRouter;
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
 unsigned char Opaque105[3];
 unsigned int m_ffUpdate;
 unsigned char Opaque10c[0xa4];
#else
 unsigned char Opaque105[0xab];
#endif
 bool m_bSuspended; // Descriptive: native Suspend and Resume write +0x1B0.
#else
 void* m_hModule;
 unsigned char Opaque008[0xe0];
 void* (__cdecl* m_pGetProcAddress)(unsigned char*);
 unsigned char Opaque0ec[4];
 int (__cdecl* m_pEAXSet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
 unsigned char Opaque0f4[0xbc];
#endif
};
#ifdef FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31
inline void CSalOpenAL::SourceQueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers) {
 if (!m_pSourceQueueBuffers)
  m_pSourceQueueBuffers=(void (__cdecl*)(unsigned int,unsigned int,unsigned int*))GetALProcAddress("alSourceQueueBuffers");
 m_pSourceQueueBuffers(source,count,buffers);
}
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
inline void* CSalOpenAL::ALGetProcAddress(unsigned char* name)
{
    if (!m_pGetProcAddress) {
        m_pGetProcAddress = (void* (__cdecl*)(unsigned char*))::GetProcAddress(m_hModule, "alGetProcAddress");
        if (m_bRouter)
            m_pGetProcAddress = (void* (__cdecl*)(unsigned char*))m_pGetProcAddress((unsigned char*)"alGetProcAddress");
    }
    return m_pGetProcAddress(name);
}
#endif
extern CSalOpenAL g_OpenAL;
#endif
