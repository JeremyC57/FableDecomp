#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CBaseObjectPointer.h"
#include "engine/CIntelligentPointer.h"

// An explicit instantiation can name a private member as a template argument.
// Capture its address without changing the class declaration or its access.
namespace {
typedef void (CBaseIntelligentPointer::*Clear)() const;
static Clear clearMethod;
template<Clear method> struct Capture {
    struct Install { Install() { clearMethod = method; } };
    static Install init;
};
template<Clear method> typename Capture<method>::Install Capture<method>::init;
template struct Capture<&CBaseIntelligentPointer::ClearData>;
}
int main()
{
    union { double alignment; unsigned char data[sizeof(CBaseIntelligentPointer)]; } image;
    const CBaseIntelligentPointer& ptr = *reinterpret_cast<const CBaseIntelligentPointer*>(image.data);
    for (int i=0;i<4096;++i) {
        unsigned long count = 1 + (i >> 2);
        CBaseObject* target = (i&1) ? reinterpret_cast<CBaseObject*>(&image) : 0;
        CBaseObjectPointer* node = (i&2) ? new CBaseObjectPointer : 0;
        if (node) { node->refcount = count; node->object = target; }
        else target = 0;
        memcpy(image.data + 4, &node, 4);
        if (!clearMethod) return 4;
        (ptr.*clearMethod)();
        CBaseObjectPointer* after = 0;
        memcpy(&after,image.data+4,4);
        bool released = true;
        if (after != (released ? 0 : node)) return 2;
        if (node && (target || count > 1)) {
            if (node->refcount != count - (released ? 1 : 0) || node->object != target) return 3;
            delete node;
        }
    }
    puts("00a01b20_TEST PASS");return 0;
}
