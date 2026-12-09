#ifndef FABLE_CSAL_VOICE_H
#define FABLE_CSAL_VOICE_H
#include "engine/CODA_PlatformTypes.h"
#include "engine/CCodaObject.h"
#include "engine/CodaSourceTypes.h"
class CCodaSource;struct _GUID;
class CSalVoice:public CCodaObject {
#if defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) && defined(FABLE_RETAIL_CSALVOICE_PURE_SLOTS)
 // Retail opt-in (NFB24 probe, NFB25 run salvoice): the retail CSalVoice vftable 0x012B8F78 (stored by ??0CSalVoice 0x00C596A0; 17 slots)
 // has __purecall 0x00BFEA08 in slots 1-3 and 7-16: every virtual but the destructor (slot 0, 0x00C596C0) and the three bool getters
 // (slots 4 / 5 / 6 = 0x00C3F430 / 0x00C3F440 / 0x00C3F450) is pure. The derived tables agree: 0x012B5C10 (CSalBaseVoice) still has
 // __purecall in slots 8 / 9 / 11 / 13 / 14. A TU that emits ??_7CSalVoice@@6B@ or a derived vftable defines this macro (with
 // FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS).
public:
#ifdef FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
 // Retail slot order (R-NFB4-1, NFB18): CSalBaseVoice 0x012B5C10 slot 2 is 0x00C59710 (8 bytes, SDK 2.10 ?Release@CSalBaseVoice, called by
 // both voice dtors 0x00C3F407 / 0x00C3F4C7) and slot 3 is 0x00C3F460 (ret 4, returns 0: the SDK SetBuffer shape), the same entry in all
 // five voice vftables. The other slots keep the PASS22 order.
 virtual int Create(const CCodaSource *)=0;
 virtual void Release()=0;
 virtual int SetBuffer(const CCodaSource *)=0;
#else
 virtual int Create(const CCodaSource *)=0;
 virtual int SetBuffer(const CCodaSource *)=0;
 virtual void Release()=0;
#endif
 virtual bool IsSoftware() const;
 virtual bool Is3D() const;
 virtual bool IsCreated() const;
public: virtual unsigned int PlayBuffer(const CCodaSource *)=0;
public: virtual unsigned int PlayQueue(CCodaSource *,CREFTIME )=0;
public: virtual unsigned int Update(CCodaSource *,CREFTIME )=0;
public: virtual unsigned int Resume(CREFTIME )=0;
public: virtual bool Stop(CREFTIME )=0;
public: virtual void ReleaseEnvelopes(CREFTIME )=0;
public: virtual unsigned int GetPlayCursor() const=0;
public: virtual void SetPlayCursor(unsigned int )=0;
public: virtual int EAXSet(const _GUID *,int ,void * ,int )=0;
public: virtual int EAXGet(const _GUID *,int ,void * ,int )=0;
#else
#ifdef FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
public:
 virtual int Create(const CCodaSource *);
 virtual int SetBuffer(const CCodaSource *);
 virtual void Release();
 virtual bool IsSoftware() const;
 virtual bool Is3D() const;
 virtual bool IsCreated() const;
#else
public: virtual int Create(const CCodaSource *);
public: virtual int SetBuffer(const CCodaSource *);
public: virtual bool IsVoice() const;
public: virtual bool IsSoftware() const;
public: virtual bool Is3D() const;
public: virtual void Release();
#endif
public: virtual unsigned int PlayBuffer(const CCodaSource *);
public: virtual unsigned int PlayQueue(CCodaSource *,CREFTIME );
public: virtual unsigned int Update(CCodaSource *,CREFTIME );
public: virtual unsigned int Resume(CREFTIME );
public: virtual bool Stop(CREFTIME );
public: virtual void ReleaseEnvelopes(CREFTIME );
public: virtual unsigned int GetPlayCursor() const;
public: virtual void SetPlayCursor(unsigned int );
public: virtual int EAXSet(const _GUID *,int ,void * ,int );
public: virtual int EAXGet(const _GUID *,int ,void * ,int );
#endif
#ifdef FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
 // Retail opt-in (NFB24 probe, NFB25 run salvoice): CSalVoice declares no destructor. Retail's ??1CSalVoice 0x00C3E4B0 is `jmp ??1CCodaObject`
 // and ??_GCSalVoice 0x00C596C0 calls it: the implicit members VC7.1 emits with ??_7CSalVoice@@6B@ (SDK 2.10 SalBaseVoice.obj carries the
 // same COMDATs). ~CSalBaseVoice 0x00C3F3D0 calls ~CCodaObject 0x00C4CF40 directly with no CSalVoice vptr store (a user-declared empty
 // inline destructor leaves that store: measured).
#else
public: virtual ~CSalVoice();
#endif
#ifdef FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR
 // Retail opt-in (NFB25 run salvoice): a declared default constructor, so that row 0x00C596A0 can define ??0CSalVoice@@QAE@XZ by itself.
 // In retail (and the SDK) the constructor is implicit and its out-of-line copy comes from the TU of ??0CSalBaseVoice 0x00C59BA0
 // (measured: that TU emits ??0CSalVoice / ??1CSalVoice / ??_GCSalVoice, all byte-equal to retail). Debt D-NFB25-1: once 0x00C59BA0 is
 // respelt, row 0x00C596A0 becomes that TU and this opt-in is retired. No other TU defines this macro.
public: CSalVoice();
#endif
};
#endif
