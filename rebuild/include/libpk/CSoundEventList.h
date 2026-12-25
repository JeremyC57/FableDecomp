#ifndef FABLE_LIBPK_CSOUNDEVENTLIST_H
#define FABLE_LIBPK_CSOUNDEVENTLIST_H
#include "libpk/PKCTRList.h"
#if defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT) || defined(FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG)
// P50STREAM opt-in: the libpk event record keeps the struct key its landed spellings carry (0x00C12CD0 self
// ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@...; 9 of 11 table spellings are U).
struct CSoundEvent;
#else
class CSoundEvent;
#endif
class CSampleRef;
// Descriptive concrete keyed list. Shared family slots0..15 and native C1128B slot17.
class CSoundEventList:public PKCTRList<CSoundEvent> {
public:
 CSoundEventList();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
 virtual void TransferAllFrom(CSoundEventList*);
 virtual CSoundEvent* FindByKey(const CSampleRef*);
};
#endif
