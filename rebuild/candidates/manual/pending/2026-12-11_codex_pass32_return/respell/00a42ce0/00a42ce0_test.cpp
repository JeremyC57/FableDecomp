#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CLIPSYNCDATABANK_UPDATE
#define FABLE_RETAIL_CLIPSYNCDATABANK_RTTI_DECLS
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "engine/CLipSyncDataBank.h"
#ifndef FABLE_TEST_LINK_SUBJECT


CLipSyncDataBank::~CLipSyncDataBank()
{
    CloseData();
}

#endif

#include "../bank_fixture_vtables.h"
static unsigned base_destructed;
CBankFile::~CBankFile() {}
CBankFileAsync::~CBankFileAsync() { ++base_destructed; }
void CBankFile::Close() { abort(); }
void CLipSyncDataBank::Close() { abort(); }
static unsigned deleted;
void CIVCountedPointeeBase::Delete() const { ++deleted; }
static unsigned resource_released;
static void __fastcall observe_release(void* payload)
{
    if (payload!=&resource_released) abort();
    ++resource_released;
}
static bool run(unsigned n)
{
    CIVCountedPointeeBase owner;
    owner.IVRefCount=0;
    unsigned before=deleted;
    CLipSyncDataBank* bank=new CLipSyncDataBank;
    CLipSyncDataBankEntry sample;
    {
        struct { CIVCountedPointeeBase* owner; float duration; } value={&owner,1.5f};
        owner.AddRef();
        memcpy(&sample,&value,sizeof(sample));
    }
    bank->Entries._M_fill_insert(bank->Entries.begin(),n,sample);
    if (bank->Entries.size()!=n || owner.GetRefCount()!=1+n) return false;

    CCPPointerInfo* info=0;
    unsigned prior_resource=resource_released;
    if (n%3) {
        info=new CCPPointerInfo(n%3,observe_release,&resource_released);
        bank->ResourceBank.Data=reinterpret_cast<CResourceBank*>(&resource_released);
        bank->ResourceBank.Info=info;
    }
    delete bank;
    if (resource_released!=prior_resource+(n%3==1)) return false;
    if (n%3==2) {
        if (info->RefCount!=1) return false;
        delete info;
    }
    return owner.GetRefCount()==1 && before==deleted;
}
int main()
{
    for (unsigned i=0;i<9;++i) if (!run(i)) return 1;
    if (deleted!=9 || base_destructed!=9) return 1;
    puts("00a42ce0_TEST PASS");
    return 0;
}
