#ifndef FABLE_LIBPK_CSTREAMBANKLOOKUP_H
#define FABLE_LIBPK_CSTREAMBANKLOOKUP_H
#include "libpk/PKCTRList.h"
#include "libpk/CStreamBlockReader.h"
// Descriptive keyed lookup, native FindByKey slot17,16-byte container (C0EDF0 constructs the next field at +0x48).
class CStreamBankLookup:public PKCTRList<void> {
public:
 CStreamBankLookup();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
 virtual void TransferAllFrom(CStreamBankLookup*);
 virtual void* FindByKey(const void*);
 unsigned char Unrecovered08[8];
};
#endif
