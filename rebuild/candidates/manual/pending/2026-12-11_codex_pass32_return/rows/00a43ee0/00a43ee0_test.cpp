#define DELETING_FRAME 0
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "engine/CLipSyncFrameData.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>

static int destroyed, expectedCount;
static const void* expected[4];
static bool wrongOrder;
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString()
{
    if (destroyed >= expectedCount || this != expected[destroyed]) wrongOrder = true;
    ++destroyed;
}

struct ArrayImage { CLipSyncPhoneme* begin; CLipSyncPhoneme* end; CLipSyncPhoneme* limit; };
#ifdef FABLE_TEST_LINK_SUBJECT
struct CandidateFrame { void Release(); void* ReleaseWithFlags(unsigned int); };
#pragma comment(linker, "/alternatename:?Release@CandidateFrame@@QAEXXZ=??1CLipSyncFrameData@@QAE@XZ")
#pragma comment(linker, "/alternatename:?ReleaseWithFlags@CandidateFrame@@QAEPAXI@Z=??_GCLipSyncFrameData@@QAEPAXI@Z")
#endif

static bool check(unsigned int count, bool reserve, unsigned int flags)
{
    CLipSyncFrameData* frame = new CLipSyncFrameData;
    ArrayImage image = {0, 0, 0};
    if (count || reserve) {
        image.begin = static_cast<CLipSyncPhoneme*>(malloc((count + 1)*sizeof(CLipSyncPhoneme)));
        image.end = image.begin + count;
        image.limit = image.end + 1;
        for (unsigned int i=0; i<count; ++i) {
            new (image.begin+i) CLipSyncPhoneme;
            expected[i] = image.begin+i;
        }
    }
    memcpy(frame, &image, sizeof(image));
    destroyed=0;
    expectedCount=count;
    wrongOrder=false;
#ifdef FABLE_TEST_LINK_SUBJECT
    CandidateFrame* subject = reinterpret_cast<CandidateFrame*>(frame);
#if DELETING_FRAME
    if (subject->ReleaseWithFlags(flags)!=frame) return false;
#else
    subject->Release();
#endif
    if (!flags) ::operator delete(frame);
#else
    if (flags) delete frame;
    else { frame->~CLipSyncFrameData(); ::operator delete(frame); }
#endif
    return !wrongOrder && destroyed==static_cast<int>(count);
}
int main()
{
    for (unsigned int flags=0; flags<=DELETING_FRAME; ++flags) {
        if (!check(0,false,flags) || !check(0,true,flags) || !check(1,false,flags) || !check(4,false,flags)) return 1;
    }
    puts("00a43ee0_TEST PASS");
    return 0;
}
