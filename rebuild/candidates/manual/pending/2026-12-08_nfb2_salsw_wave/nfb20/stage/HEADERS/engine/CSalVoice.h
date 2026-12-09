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
public: virtual unsigned int PlayQueue(CCodaSource *,CREFTIME );
public: virtual unsigned int Update(CCodaSource *,CREFTIME );
public: virtual unsigned int Resume(CREFTIME );
public: virtual bool Stop(CREFTIME );
public: virtual void ReleaseEnvelopes(CREFTIME );
public: virtual unsigned int GetPlayCursor() const;
public: virtual void SetPlayCursor(unsigned int );
public: virtual int EAXSet(const _GUID *,int ,void * ,int );
public: virtual int EAXGet(const _GUID *,int ,void * ,int );
public: virtual ~CSalVoice();
};
#endif
