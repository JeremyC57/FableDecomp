// Leaf: ?BeginLoading@C3DAnimationInfo@@QBEX_N@Z
// Flags: /O2 /Oy /W3
// 00A26730, 249 bytes. The request uses the animation bank's own queue.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#include "engine/C3DAnimationInfo.h"
#include "engine/CBankFileAsyncEntry.h"

extern EThreadedFilePriority g_AnimationReadPriority;

void C3DAnimationInfo::BeginLoading(bool wait) const
{
    if (!Data.IsNull())
        return;

    unsigned long size = GetBank()->GetEntryDataSize(GetIndex());
    CCountedPointer<CBankFileAsyncEntry> entry = GetBank()->GetAsyncEntry(GetIndex());
    Data.Reset(new CAnimationData(this));
    Data->FileData = entry->BeginReadDataAutoAlloc(0, size, g_AnimationReadPriority);
    Data->SetResourceSize(size);
    GetBank()->GetAnimationResourceBank().AddToLoadingQueue(*Data);
}
