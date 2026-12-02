// Verify the native reset call, including what a virtual destructor sees of the owning smart pointer.
#include <cassert>
#include <cstdio>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_SCOPED_PTR_RESET_OWNER_PASS30
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "boost/scoped_ptr.h"

static int deleted;
static boost::scoped_ptr<CGamePlayerInterface>* watched;
static CGamePlayerInterface* expected;
class ReleaseProbe {
public:
    virtual ~ReleaseProbe() { ++deleted; assert(watched->get()==expected); }
};
static CGamePlayerInterface* probe() {
    // The native slot-0 deleting-destructor collaborator needs one virtual slot.
    return reinterpret_cast<CGamePlayerInterface*>(new ReleaseProbe);
}
int main()
{
    boost::scoped_ptr<CGamePlayerInterface> p;
    watched=&p;
    p.reset(0);
    assert(!deleted && p.get()==0);
    for (int i=0; i<96; ++i) {
        expected=probe();
        p.reset(expected);
        assert(deleted==i && p.get()==expected);
    }
    expected=0;
    p.reset(0);
    assert(deleted==96 && p.get()==0);
    std::puts("004193c4_TEST PASS");
    return 0;
}
