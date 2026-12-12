// C32X s3a: Codex pass 32 test; FABLE_TEST_LINK_SUBJECT makes it link the row object (the leaf is declaration-only here).
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#endif
#include "00a43cd0.cpp"

typedef std::vector<CLipSyncDataBankEntry> Entries;
static unsigned deleted;
void CIVCountedPointeeBase::Delete() const { ++deleted; }

struct EntryFields {
    CIVCountedPointeeBase* owner;
    float duration;
};

static void seed(CLipSyncDataBankEntry& entry,CIVCountedPointeeBase* owner,float duration)
{
    EntryFields fields={owner,duration};
    if (owner) owner->AddRef();
    memcpy(&entry,&fields,sizeof(entry));
}

static bool run()
{
    if (sizeof(CLipSyncDataBankEntry)!=sizeof(EntryFields)) return false;
    CIVCountedPointeeBase a,b;
    a.IVRefCount=b.IVRefCount=0;
    {
        CLipSyncDataBankEntry aa,bb,empty;
        seed(aa,&a,3);
        seed(bb,&b,9);
        seed(empty,0,17);
        {
            Entries entries;
            entries._M_fill_insert(entries.begin(),0,aa);
            if (entries.size() || a.GetRefCount()!=1) return false;
            entries._M_fill_insert(entries.begin(),4,aa);
            entries._M_fill_insert(entries.begin()+2,1,bb);
            if (entries.size()!=5 || a.GetRefCount()!=5 || b.GetRefCount()!=2) return false;
            // The source aliases the tail. Its original value must survive the backward shift.
            entries._M_fill_insert(entries.begin(),1,entries[2]);
            entries._M_fill_insert(entries.end()-1,2,empty);
            const float expected[]={9,3,3,9,3,17,17,3};
            if (entries.size()!=8 || entries.capacity()!=8 || a.GetRefCount()!=5 || b.GetRefCount()!=3) return false;
            for (unsigned i=0;i<8;++i) if (entries[i].GetDuration()!=expected[i]) return false;
            entries._M_fill_insert(entries.end(),2,entries[1]);
            if (entries.size()!=10 || entries[8].GetDuration()!=3 || entries[9].GetDuration()!=3 ||
                a.GetRefCount()!=7 || b.GetRefCount()!=3) return false;
            entries._M_fill_insert(entries.begin()+1,0,bb);
            if (entries.size()!=10 || deleted) return false;
        }
        if (a.GetRefCount()!=1 || b.GetRefCount()!=1 || deleted) return false;
    }
    return !a.GetRefCount() && !b.GetRefCount() && deleted==2;
}

int main()
{
    if (!run()) return 1;
#ifndef LIPSYNC_VECTOR_TEST_ID
#define LIPSYNC_VECTOR_TEST_ID "00a43cd0"
#endif
    puts(LIPSYNC_VECTOR_TEST_ID "_TEST PASS");
    return 0;
}