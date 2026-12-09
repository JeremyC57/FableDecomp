#ifndef FABLE_CSAL_VOICE_H
#define FABLE_CSAL_VOICE_H
#include "engine/CODA_PlatformTypes.h"
#include "engine/CCodaObject.h"
#include "engine/CodaSourceTypes.h"
class CCodaSource;struct _GUID;
class CSalVoice:public CCodaObject {
#if defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) && defined(FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER)
 // Retail opt-in (R-NFB4-1, NFB18): retail vftable slot order. CSalBaseVoice 0x012B5C10 slot 2 is 0x00C59710 (8 bytes, SDK 2.10
 // ?Release@CSalBaseVoice, called by both voice dtors 0x00C3F407 / 0x00C3F4C7) and slot 3 is 0x00C3F460 (ret 4, returns 0: the SDK
 // SetBuffer shape), the same entry in all five voice vftables. The other slots keep the PASS22 order.
public:
 virtual int Create(const CCodaSource *);
 virtual void Release();
 virtual int SetBuffer(const CCodaSource *);
 virtual bool IsSoftware() const;
 virtual bool Is3D() const;
 virtual bool IsCreated() const;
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
#endif
public: virtual unsigned int PlayBuffer(const CCodaSource *);
#ifdef FABLE_RETAIL_CSALVOICE_PURE_SLOTS
 // Staged opt-in (NFB24 ctor probe): retail vftable 0x012B5C10 (CSalBaseVoice) has __purecall 0x00BFEA08 in slots 8 / 9 / 11 / 13 / 14,
 // so PlayQueue, Update, Stop, GetPlayCursor and SetPlayCursor are pure in CSalVoice and not overridden by CSalBaseVoice.
public: virtual unsigned int PlayQueue(CCodaSource *,CREFTIME )=0;
public: virtual unsigned int Update(CCodaSource *,CREFTIME )=0;
#else
public: virtual unsigned int PlayQueue(CCodaSource *,CREFTIME );
public: virtual unsigned int Update(CCodaSource *,CREFTIME );
#endif
public: virtual unsigned int Resume(CREFTIME );
#ifdef FABLE_RETAIL_CSALVOICE_PURE_SLOTS
public: virtual bool Stop(CREFTIME )=0;
#else
public: virtual bool Stop(CREFTIME );
#endif
public: virtual void ReleaseEnvelopes(CREFTIME );
#ifdef FABLE_RETAIL_CSALVOICE_PURE_SLOTS
public: virtual unsigned int GetPlayCursor() const=0;
public: virtual void SetPlayCursor(unsigned int )=0;
#else
public: virtual unsigned int GetPlayCursor() const;
public: virtual void SetPlayCursor(unsigned int );
#endif
public: virtual int EAXSet(const _GUID *,int ,void * ,int );
public: virtual int EAXGet(const _GUID *,int ,void * ,int );
#ifdef FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
 // Staged opt-in (NFB24 ctor probe): ~CSalBaseVoice 0x00C3F3D0 calls ~CCodaObject 0x00C4CF40 directly and ??0CSalBaseVoice 0x00C59BA0
 // calls ??0CCodaObject 0x00C4CF20 directly, with no CSalVoice vptr store in either: CSalVoice declares no constructor or destructor
 // (a user-declared empty inline destructor leaves a ??_7CSalVoice store in ~CSalBaseVoice: measured).
#else
public: virtual ~CSalVoice();
#endif
};
#endif
