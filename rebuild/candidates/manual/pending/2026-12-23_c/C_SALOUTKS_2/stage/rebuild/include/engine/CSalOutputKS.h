#ifndef FABLE_CSAL_OUTPUT_KS_H
#define FABLE_CSAL_OUTPUT_KS_H
#include "KernelStreaming.h"
#include "CodaEnvironment.h"
#ifdef FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
// NF404 opt-in (see the block after the classes): the Win32 imports the inline member bodies call.
extern "C" {
 __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE);
 __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);
 __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION*);
}
#endif
#ifdef FABLE_RETAIL_CSALOUTPUTKS_RELEASEBUFFER
// Opt-in (kit C_SALOUTKS_1, row 0x00C5EAD0 CSalOutputKS::ReleaseBuffer; needs FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS): the Win32 imports of
// CSalEvent::Set and CSalThread::Wait. Both stand out of line in Fable.exe too, 0x00C5E150 and 0x00C5E200; neither address has a landed row.
extern "C" {
 __declspec(dllimport) BOOL __stdcall SetEvent(HANDLE);                          // IAT 0x0143FDE0
 __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE, DWORD);       // IAT 0x0143FEAC
}
#endif
#ifdef FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
// NF447 opt-in (the GameCODA render rows: 0x00C6CC60 / 0x00C6D150 / 0x00C6D630 / 0x00C6F3E0 ...): the Win32 imports of CSalMutex::Enter / Leave.
extern "C" {
 __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);   // IAT 0x0143FE0C
 __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);   // IAT 0x0143FE10
}
#endif
#ifdef FABLE_RETAIL_CSALOUTPUTKS_CREATEBUFFER
// Opt-in (kit C_SALOUTKS_2, row 0x00C5E650 CSalOutputKS::CreateBuffer; not together with FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS, which has a body of Close
// too): the bodies of CSalFile::Attach, CSalFile::Close, CSalEvent::Create and CSalThread::Create in the class, as in the GameCODA 2.10 SDK (CODAApi.lib,
// SalOutputKS.obj: all four pick-any). CreateBuffer has CSalEvent::Create expanded and calls the other three. Here: the Win32 imports that they call.
extern "C" {
 __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE);                       // IAT 0x0143FE30
 __declspec(dllimport) HANDLE __stdcall CreateThread(SECURITY_ATTRIBUTES*, DWORD, LPTHREAD_START_ROUTINE, void*, DWORD, DWORD*);   // IAT 0x0143FE68
}
#endif
#ifdef FABLE_RETAIL_CSALFILE_CREATE
// Opt-in (b1208 run 19, row 0x00C5E4E0 ?Create@CSalOutputKS@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z): the Win32 import CSalFile::Create calls.
extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char*, DWORD, DWORD, SECURITY_ATTRIBUTES*, DWORD, DWORD, HANDLE);
#endif
// All class and member names and access levels from original GameCODA SDK COFF.
class CSalFile {
public:
#ifdef FABLE_RETAIL_CSALFILE_CREATE
 // Opt-in (b1208 run 19, row 0x00C5E4E0): GameCODA 2.10 CODAApi.lib Release/SalOutputKS.obj ?Create@CSalFile@@QAE_NPBDKKPAU_SECURITY_ATTRIBUTES@@KKPAX@Z
 // (COMDAT: `m_hDevice = CreateFileA(...)`, then `!= -1`) and ?IsOpen@CSalFile@@QBE_NXZ; CODAApiDbg.lib's copy calls CreateFileA then IsOpen,
 // parameter names pName..hTemplate from its CodeView. Inline in retail (0x00C5E606..0x00C5E61A in CSalOutputKS::Create). Public.
 bool Create(const char* pName, DWORD dwAccess, DWORD dwShare, SECURITY_ATTRIBUTES* pSecurity, DWORD dwCreate, DWORD dwFlags, HANDLE hTemplate)
 {
  m_hDevice = CreateFileA(pName, dwAccess, dwShare, pSecurity, dwCreate, dwFlags, hTemplate);
  return IsOpen();
 }
 bool IsOpen() const { return m_hDevice != (HANDLE)-1; }
#endif
#ifdef FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
 CSalFile():m_hDevice((HANDLE)-1){}
#endif
 virtual ~CSalFile();
#ifdef FABLE_RETAIL_CSALOUTPUTKS_CREATEBUFFER
 void Attach(HANDLE device){Close();m_hDevice=device;}                                              // SDK, 47 B; 0x00C5E3F0
 void Close(){if(m_hDevice!=(HANDLE)-1){CloseHandle(m_hDevice);m_hDevice=(HANDLE)-1;}}              // SDK, 27 B; 0x00C5E3D0
#else
 void Attach(HANDLE);
 void Close();
#endif
 operator void*(){return m_hDevice;}
protected:HANDLE m_hDevice;
};
#ifdef FABLE_RETAIL_CSALOUTPUTKS_WRITE_DATA
extern "C" __declspec(dllimport) BOOL __stdcall DeviceIoControl(
    HANDLE, DWORD, void*, DWORD, void*, DWORD, DWORD*, OVERLAPPED*);
#endif
class CSalKsPin:public CSalFile {
public:
 virtual ~CSalKsPin();
#ifdef FABLE_RETAIL_CSALOUTPUTKS_RELEASEBUFFER
 // Opt-in (row 0x00C5EAD0): the body of ?SetConnectionState@CSalKsPin@@QAE_NW4KSSTATE@@@Z in the GameCODA 2.10 SDK (CODAApi.lib, SalOutputKS.obj,
 // 22 B); Fable.exe expands it there and has it out of line as 0x00C5E0C0. Needs FABLE_RETAIL_CSAL_KS_PIN_PASS22_PROPERTIES (SetProperty 0x00C5E050).
 bool SetConnectionState(KSSTATE state)
 {
#ifdef _MSC_VER
  return SetProperty(__uuidof(KSPROPSETID_Connection),KSPROPERTY_CONNECTION_STATE,&state,sizeof(state));
#else
  // Public KS GUID value, equivalent to the compiler's UUID metadata on other compilers.
  const GUID connection={0x1d58c920,0xac9b,0x11cf,{0xa5,0xd6,0x28,0xdb,0x04,0xc1,0x00,0x00}};
  return SetProperty(connection,KSPROPERTY_CONNECTION_STATE,&state,sizeof(state));
#endif
 }
#else
 bool SetConnectionState(KSSTATE);
#endif
#ifdef FABLE_RETAIL_CSALOUTPUTKS_WRITE_DATA
 // CODAApiDbg.lib, SalOutputKS.obj, FrameUnlock calls this public pin method.
 bool WriteData(KSSTREAM_HEADER* header,OVERLAPPED* signal) {
    DWORD returned;
    BOOL status=DeviceIoControl(m_hDevice,0x002f8013,0,0,header,header->Size,&returned,signal);
    return !status && (signal || returned==header->Size);
 }
#endif
#ifdef FABLE_RETAIL_CSAL_KS_PIN_PASS22_PROPERTIES
 // Retail opt-in (Codex pass22): original GameCODA SDK symbol and native00C5E050 agree.
 bool SetProperty(const GUID&,unsigned long,void*,unsigned long);
#endif
};
class CSalEvent {
public:
#ifdef FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
 CSalEvent():m_handle(0){}
#endif
 virtual ~CSalEvent();
#ifdef FABLE_RETAIL_CSALOUTPUTKS_CREATEBUFFER
 bool Create(SECURITY_ATTRIBUTES* attributes,bool manual,bool initial,const char* name){m_handle=CreateEventA(attributes,manual?1:0,initial?1:0,name);return m_handle!=0;}   // SDK, 59 B; 0x00C5E0F0
#else
 bool Create(SECURITY_ATTRIBUTES* attributes,bool manual,bool initial,const char* name){m_handle=CreateEventA(attributes,manual,initial,name);return m_handle!=0;}
#endif
 void Close();
#ifdef FABLE_RETAIL_CSALOUTPUTKS_RELEASEBUFFER
 void Set(){SetEvent(m_handle);}                                                  // SDK ?Set@CSalEvent@@QAEXXZ (11 B), expanded in 0x00C5EAD0
#endif
 operator void*(){return m_handle;}
private:HANDLE m_handle;
};
class CSalThread {
public:
#ifdef FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
 CSalThread():m_handle(0){}
 void Close();
#endif
 virtual ~CSalThread();
#ifdef FABLE_RETAIL_CSALOUTPUTKS_RELEASEBUFFER
 bool Wait(DWORD timeout){if(!m_handle)return true;return WaitForSingleObject(m_handle,timeout)==0;}   // SDK ?Wait@CSalThread@@QAE_NK@Z (32 B), expanded in 0x00C5EAD0
#endif
#ifdef FABLE_RETAIL_CSALOUTPUTKS_CREATEBUFFER
 bool Create(LPTHREAD_START_ROUTINE start,void* param,SECURITY_ATTRIBUTES* attributes,unsigned int flags,unsigned int stackSize)   // SDK, 54 B; 0x00C5E180
 {
  m_handle=CreateThread(attributes,stackSize,start,param,flags,&m_threadId);
  return m_handle!=0;
 }
#else
 bool Create(LPTHREAD_START_ROUTINE,void*,SECURITY_ATTRIBUTES*,unsigned int,unsigned int);
#endif
 void SetPriority(int priority){SetThreadPriority(m_handle,priority);}
private:HANDLE m_handle;DWORD m_threadId;
};
class CSalMutex {
public:virtual ~CSalMutex();
#ifdef FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
 CSalMutex(){InitializeCriticalSection(&m_critSection);}
#endif
#ifdef FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
 // NF447 opt-in: the SDK's inline CSalMutex::Enter / Leave (CODAApiDbg.lib CodeView: public void Enter(), void Leave()); retail expands them
 // as `push <this+4> ; call [EnterCriticalSection]` (0x00C6CC6F..0x00C6CC7A in CSalRenderPanDelay::Process).
 void Enter(){EnterCriticalSection(&m_critSection);}
 void Leave(){LeaveCriticalSection(&m_critSection);}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
private:CRITICAL_SECTION m_critSection;
#else
private:CRITICAL_SECTION m_critSection;bool m_bActive;
#endif
};
class CSalOutput:public CCodaObjectBase {
public:
 virtual ~CSalOutput();
 virtual bool Create(const GUID*,HWND,bool)=0;
 virtual void Release()=0;
 virtual bool CreateBuffer(unsigned int,unsigned int)=0;
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
 // Descriptive method: native slot4 is called for the reverb output with frame samples.
 // C3F1B6 passes g_SalCaps.SWMixer.nFrameSamples; default C572C0 returns false/ret4.
 virtual bool CreateReverbBuffer(unsigned int);
#endif
 virtual void ReleaseBuffer()=0;
 virtual bool FrameIsReady()=0;
 virtual void* FrameLock()=0;
 virtual void FrameUnlock(void*)=0;
 virtual unsigned int GetMinBufferSamples()const=0;
};
struct KsPacketHeader {KSSTREAM_HEADER header;OVERLAPPED signal;};
// Layout: native receiver offsets and SDK full0x60 class agree.
class CSalOutputKS:public CSalOutput {
public:
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
 CSalOutputKS();
#endif
 virtual ~CSalOutputKS();
 virtual bool Create(const GUID*,HWND,bool);
 virtual void Release();
 virtual bool CreateBuffer(unsigned int,unsigned int);
 virtual void ReleaseBuffer();
 virtual bool FrameIsReady();
 virtual void* FrameLock();
 virtual void FrameUnlock(void*);
#ifdef FABLE_RETAIL_CSALOUTPUTKS_GETMINBUFFERSAMPLES
 // Opt-in (row 0x00C5ED90, whose class table holds it): in the class, as in the SDK (6 B, pick-any); 0x00C5ED80.
 virtual unsigned int GetMinBufferSamples()const{return 0x200;}
#else
 virtual unsigned int GetMinBufferSamples()const;
#endif
private:
 static unsigned long __stdcall NotifyProc(void*);
 CSalFile m_filter;
 CSalKsPin m_pin;
 KsPacketHeader* m_pPacketHeaderTable;
 HANDLE* m_pEventTable;
 char* m_pBuffer;
 unsigned int m_nFrames,m_nFrameCount,m_nFrameIndex;
 CSalEvent m_eventTerminate;
 CSalThread m_threadNotify;
 CSalMutex m_mutexFrameCount;
};
#ifdef FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
// NF404 opt-in (rows 0x00C5ECA0 ??1CSalOutputKS@@UAE@XZ and 0x00C5ED90 ??0CSalOutputKS@@QAE@XZ; needs FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
// for the retail slot order: ReleaseBuffer is slot 5, `call [0x012B9160]`): the member constructors and destructors as the retail TU expands
// them. The original GameCODA 2.10 SDK CODAApi.lib Release/SalOutputKS.obj defines ??1CSalFile 33 B, ??1CSalKsPin 33 B, ??1CSalEvent 32 B,
// ??1CSalThread 32 B and ??1CSalOutput 7 B, byte-identical (relocations masked) to the retail out-of-line copies the dtor's unwind funclets
// jump to (0x00C5EBD0 / 0x00C5EC50 / 0x00C5E420 / 0x00C5E480 / 0x00C56E60), and its ??0CSalOutputKS stores the same handles (-1 / -1 / 0 / 0).
// Retail also expands CSalMutex (vtable 0x012B8FC8: InitializeCriticalSection / DeleteCriticalSection on +4; out-of-line copy 0x00C5D570),
// which that SDK build calls out of line. Close() is the SDK's own member of CSalFile / CSalEvent / CSalThread (?Close@...@@QAEXXZ).
// Users also define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR (engine/CCodaObjectBase.h: the root destructor these inline bodies end in).
inline void CSalFile::Close(){if(m_hDevice!=(HANDLE)-1){CloseHandle(m_hDevice);m_hDevice=(HANDLE)-1;}}
inline CSalFile::~CSalFile(){Close();}
// FABLE_RETAIL_CSALOUTPUTKS_KSPIN_DTOR_DECL_ONLY (Fidelity: scaffolding, per TU): leaves ~CSalKsPin declared only, so the TU's ??_GCSalKsPin
// calls it out of line, as retail's 30-byte copy at 0x00C5EC80 does (vtable 0x012B9148 slot 0; the SDK 2.10 build expands it, 53 bytes).
// Users: 0x00C5ED90 (CSalOutputKS constructor, which emits that ??_G through the vtable it stores) and 0x00C5EC80. The TUs that destroy a
// CSalKsPin (0x00C5ECA0 ~CSalOutputKS, 0x00C5EC50) keep the inline body: retail ~CSalOutputKS expands ~CSalKsPin at +0xC.
#ifndef FABLE_RETAIL_CSALOUTPUTKS_KSPIN_DTOR_DECL_ONLY
inline CSalKsPin::~CSalKsPin(){}
#endif
inline void CSalEvent::Close(){if(m_handle){CloseHandle(m_handle);m_handle=0;}}
inline CSalEvent::~CSalEvent(){Close();}
inline void CSalThread::Close(){if(m_handle){CloseHandle(m_handle);m_handle=0;}}
inline CSalThread::~CSalThread(){Close();}
inline CSalMutex::~CSalMutex(){DeleteCriticalSection(&m_critSection);}
// FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY (NFB36 run cso; add-only, default off; Fidelity: scaffolding, per TU, as KSPIN_DTOR_DECL_ONLY
// above): leaves ~CSalOutput declared only, so a TU that stores the CSalOutput vtable emits ??_GCSalOutput in retail's 30-byte form (0x00C572D0,
// vtable 0x012B8DD0 slot 0: `call ??1CSalOutput` 0x00C56E60) instead of the 31-byte expansion (the SDK 2.10 SalOutputDs.obj form).
// Users: 0x00C572F0 (??0CSalOutputDs) and 0x00C5ED90 (??0CSalOutputKS), the two constructors that emit that ??_G, and the thin row 0x00C572D0.
// 0x00C56E60 keeps the inline body (its pick-any ??1CSalOutput copy, 7 bytes).
#ifndef FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY
inline CSalOutput::~CSalOutput(){}
#endif
#endif
#endif
