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
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR
#include "fable_string.h"
#include "engine/CLipSyncDataBank.h"
#ifndef FABLE_TEST_LINK_SUBJECT


void CLipSyncDataBank::Close()
{
    CloseData();
    CBankFile::Close();
}

#endif

static unsigned closed;
static bool saw_empty=true;
void CBankFile::Close()
{
    ++closed;
    CLipSyncDataBank* p=static_cast<CLipSyncDataBank*>(this);
    if (!p->Entries.empty()) saw_empty=false;
}

#include "../bank_fixture_vtables.h"
static unsigned base_destructed;
CBankFile::~CBankFile() {}
CBankFileAsync::~CBankFileAsync() { ++base_destructed; }
CLipSyncDataBank::~CLipSyncDataBank() {}
static unsigned deleted;
void CIVCountedPointeeBase::Delete() const { ++deleted; }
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

    unsigned cap=bank->Entries.capacity();
    bank->CLipSyncDataBank::Close();
    bank->CLipSyncDataBank::Close();
    bool ok=saw_empty && bank->Entries.empty() && bank->Entries.capacity()==cap;
    delete bank;
    return ok && ! (deleted-before) && owner.GetRefCount()==1;
}
int main()
{
    for (unsigned i=0;i<9;++i) if (!run(i)) return 1;
    if (deleted!=9 || base_destructed!=9 || closed!=18) return 1;
    puts("00a42da0_TEST PASS");
    return 0;
}
