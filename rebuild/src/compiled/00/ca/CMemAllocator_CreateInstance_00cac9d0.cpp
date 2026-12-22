// CMemAllocator::CreateInstance -- allocate DirectShow memory allocator, initialize lock/free-list/semaphore and buffer; retail00cac9d0 212bytes. Propagated engine label rejected: CUnknown00cacc80, criticalsection import0143fee4, CreateSemaphoreW0143fe54, vtables012bf83c/012bf810 match allocator destructor00caa410. This is no-RTTI strmbase; CMemAllocator owner inferred from allocator methods and buffer+60. No shared class header exists.
// Leaf: ?CreateInstance@CMemAllocator@@SGPAVCUnknown@@PAUIUnknown@@PAJ@Z
// Name fix (agentNF24, land1011de): the stand-ins CMemAllocatorNative / CBaseAllocatorNative / CUnknownAllocator respelled with the strmbase
//   class names (vendor amfilter.cpp / combase.h): the static CMemAllocator::CreateInstance (was a free CreateInstance returning
//   CMemAllocatorNative*), vtables 0x012BF83C / 0x012BF810 ??_7CMemAllocator@@6BCUnknown@@@ / ??_7CMemAllocator@@6BIMemAllocatorCallbackTemp@@@
//   (agentFAM08, as the renamed ~CMemAllocator 0x00CAA410 binds them) and ??0CUnknown@@QAE@PBGPAUIUnknown@@@Z 0x00CACC80 (as 0x00CAC830 binds it).
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?CreateInstance@CMemAllocator@@SGPAVCUnknown@@PAUIUnknown@@PAJ@Z -- 212 bytes verified against Fable.exe 0x00CAC9D0
// Flags: /EHsc
// B_SH_DSHOW_CTORS (2026-12-22): the CUnknown constructor it calls is the wide overload, CUnknown(LPCWSTR, IUnknown*) 0x00CACC80. Bytes unchanged.
#include "fable_compiler.h"
#ifdef _MSC_VER
#else
#define __declspec(x)
#define __stdcall
#define __forceinline inline
#define __cdecl
#endif
#include <stddef.h>
void* __cdecl operator new(size_t);
struct IUnknown;
struct CRITICAL_SECTION_ {void* DebugInfo;long LockCount,RecursionCount;void* OwningThread;void* LockSemaphore;unsigned long SpinCount;};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION_*); // import0143fee4
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreW(void*,long,long,const unsigned short*); // import 0143fe54 = KERNEL32 CreateSemaphoreW (Fable.exe import table)
struct __declspec(novtable) INonDelegatingUnknown {
 virtual long __stdcall NonDelegatingQueryInterface(const void*,void**)=0;
 virtual unsigned long __stdcall NonDelegatingAddRef()=0;
 virtual unsigned long __stdcall NonDelegatingRelease()=0;
};
class __declspec(novtable) CUnknown:public INonDelegatingUnknown { public:
 IUnknown* m_pUnknown;volatile long m_cRef;
 CUnknown(const unsigned short*,IUnknown*); //00cacc80 (??0CUnknown@@QAE@PBGPAUIUnknown@@@Z, NAME("CMemAllocator") is a NULL LPCTSTR)
 virtual ~CUnknown();
};
struct __declspec(novtable) IMemAllocatorCallbackTemp {
 virtual long __stdcall QueryInterface(const void*,void**)=0;
 virtual unsigned long __stdcall AddRef()=0;
 virtual unsigned long __stdcall Release()=0;
 virtual long __stdcall SetProperties(void*,void*)=0;
 virtual long __stdcall GetProperties(void*)=0;
 virtual long __stdcall Commit()=0;
 virtual long __stdcall Decommit()=0;
 virtual long __stdcall GetBuffer(void**,const void*,const void*,unsigned long)=0;
 virtual long __stdcall ReleaseBuffer(void*)=0;
 virtual long __stdcall SetNotify(void*)=0;
 virtual long __stdcall GetFreeCount(long*)=0;
};
struct CCritSecAllocator {CRITICAL_SECTION_ m_CritSec;CCritSecAllocator(){InitializeCriticalSection(&m_CritSec);}};
struct CAllocatorSampleList {void* First;long Count;CAllocatorSampleList():First(0),Count(0){}};
struct __declspec(novtable) CBaseAllocator:CUnknown,IMemAllocatorCallbackTemp,CCritSecAllocator {
 CAllocatorSampleList m_lFree;
 void* m_hSem;long m_lWaiting,m_lSize,m_lCount,m_lAllocated,m_lAlignment,m_lPrefix;
 long m_bChanged,m_bCommitted,m_bDecommitInProgress;
 void* m_pNotify;long m_fEnableReleaseCallback;
 FABLE_FORCEINLINE CBaseAllocator(IUnknown* outer,long* result):CUnknown(0,outer),m_lFree(),m_hSem(0),m_lWaiting(0),m_lSize(0),m_lCount(0),m_lAllocated(0),m_lAlignment(0),m_lPrefix(0),m_bChanged(0),m_bCommitted(0),m_bDecommitInProgress(0),m_pNotify(0),m_fEnableReleaseCallback(1){m_hSem=CreateSemaphoreW(0,0,0x7fffffff,0);if(!m_hSem)*result=(long)0x8007000e;}
};
struct CMemAllocator:CBaseAllocator {
 void* m_pBuffer;
 FABLE_FORCEINLINE CMemAllocator(IUnknown* outer,long* result):CBaseAllocator(outer,result),m_pBuffer(0){}
 static CUnknown* __stdcall CreateInstance(IUnknown* outer,long* result);
 virtual long __stdcall NonDelegatingQueryInterface(const void*,void**);
 virtual unsigned long __stdcall NonDelegatingAddRef();
 virtual unsigned long __stdcall NonDelegatingRelease();
 virtual long __stdcall QueryInterface(const void*,void**);
 virtual unsigned long __stdcall AddRef();virtual unsigned long __stdcall Release();
 virtual long __stdcall SetProperties(void*,void*);virtual long __stdcall GetProperties(void*);
 virtual long __stdcall Commit();virtual long __stdcall Decommit();
 virtual long __stdcall GetBuffer(void**,const void*,const void*,unsigned long);virtual long __stdcall ReleaseBuffer(void*);
 virtual long __stdcall SetNotify(void*);virtual long __stdcall GetFreeCount(long*);
 virtual ~CMemAllocator();
};
CUnknown* __stdcall CMemAllocator::CreateInstance(IUnknown* outer,long* result){return new CMemAllocator(outer,result);}
