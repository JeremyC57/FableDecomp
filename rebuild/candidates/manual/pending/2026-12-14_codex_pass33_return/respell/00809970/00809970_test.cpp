#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_TARGET_SIZE_OWNERS_PASS33
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#include "engine/NPlayerTargeting.h"


static void check(bool ok) { if(!ok) abort(); }
static void TestAppend()
{
    typedef std::vector<NPlayerTargeting::CTargetPoint> Points;
    typedef NPlayerTargeting::CTargetPoint Entry;
    unsigned plain=0, growth=0;
    for (unsigned seed=0;seed<512;++seed) {
        // An empty vector owns no storage. Drive the actual append, overflow and copy paths.
        Entry* bounds[3]={0,0,0};
        Points* list=reinterpret_cast<Points*>(bounds);
        check(sizeof(Points)==sizeof(bounds));
        union Image { double align; unsigned char data[sizeof(Entry)]; } image;
        memset(image.data,0,sizeof(image.data));
        Entry* item=reinterpret_cast<Entry*>(image.data);
        for (unsigned i=0;i<16;++i) {
            item->Index=long(seed*16+i);
            item->FrameRejected=long(seed)-long(i);
            item->TargetingPosition.X=float(seed);
            item->TargetingPosition.Y=float(i);
            item->TargetingPosition.Z=float(i+seed);
            bool full=bounds[1]==bounds[2];
            Entry* prior=bounds[0];
            list->push_back(*item);
            if (full) ++growth; else ++plain;
            check(bounds[0] && (bounds[0]!=prior)==full);
            check(bounds[1]==bounds[0]+i+1 && bounds[2]>=bounds[1]);
            for (unsigned j=0;j<=i;++j) {
                const Entry& x=bounds[0][j];
                check(x.Index==long(seed*16+j) && x.FrameRejected==long(seed)-long(j));
                check(x.TargetingPosition.X==float(seed) && x.TargetingPosition.Y==float(j));
                check(x.TargetingPosition.Z==float(j+seed));
            }
        }
        for (Entry* p=bounds[0];p!=bounds[1];++p) p->~Entry();
        free(bounds[0]);
    }
    check(plain && growth);
    printf("00809970_TEST PASS %u appends and %u growth paths\n",plain,growth);
}


int main() {
    TestAppend();
    return 0;
}
