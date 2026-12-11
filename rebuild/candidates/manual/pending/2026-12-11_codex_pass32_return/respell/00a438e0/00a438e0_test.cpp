#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "stlport/fable_containers.h"

static unsigned deleted;
void CIVCountedPointeeBase::Delete() const { ++deleted; }

#ifdef FABLE_TEST_LINK_SUBJECT
extern "C" CLipSyncDataBankEntry* __fastcall linked_copy(CLipSyncDataBankEntry*, CLipSyncDataBankEntry*, CLipSyncDataBankEntry*, const std::random_access_iterator_tag&, int*);
#pragma comment(linker, "/alternatename:@linked_copy@20=??$__copy@PAVCLipSyncDataBankEntry@@PAV1@H@std@@YIPAVCLipSyncDataBankEntry@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")
#define tested_copy linked_copy
#else
#define tested_copy std::__copy
#endif

static bool run()
{
    CIVCountedPointeeBase a, b;
    a.IVRefCount=b.IVRefCount=0;
    {
        CLipSyncDataBankEntry entries[5];
        for (unsigned i=0;i<5;++i) {
            struct { CIVCountedPointeeBase* owner; float duration; } value={i==3 ? 0 : i%2 ? &b : &a, float(i+1)};
            if (value.owner) value.owner->AddRef();
            memcpy(entries+i,&value,sizeof(entries[i]));
        }
        const std::random_access_iterator_tag tag;
        if (tested_copy(entries+2,entries+2,entries,tag,(int*)0)!=entries) return false;
        if (tested_copy(entries,entries+1,entries,tag,(int*)0)!=entries+1) return false;
        if (tested_copy(entries+1,entries+5,entries,tag,(int*)0)!=entries+4) return false;
        for (unsigned j=0;j<4;++j) if(entries[j].GetDuration()!=float(j+2)) return false;
        if (a.GetRefCount()!=3 || b.GetRefCount()!=1 || deleted) return false;
    }
    return !a.GetRefCount() && !b.GetRefCount() && deleted==2;
}

int main()
{
    if (!run()) return 1;
    puts("00a438e0_TEST PASS");
    return 0;
}
