#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
namespace NGlobalConsole { bool ForcePrimitiveFadeDistance; long PrimitiveFadeDistance; }
namespace NGraphicAppearance { class CTCGraphicAppearance { public: unsigned long vptr; void* parent; float GetFadeDistance() const; }; }
struct BaseDef { unsigned char prefix[0x48]; float distance; };
struct Thing { unsigned char prefix[0x70]; BaseDef* def; };
int main()
{
    using namespace NGlobalConsole;
    NGraphicAppearance::CTCGraphicAppearance appearance = {0,0};
    BaseDef def = {0};
    Thing thing = {0};
    thing.def = &def;
    for (long i=0; i<8192; ++i) {
        ForcePrimitiveFadeDistance = (i&1)!=0;
        PrimitiveFadeDistance = (i-4096)*515;
        def.distance = (i-4096)*0.125f;
        appearance.parent = ForcePrimitiveFadeDistance ? 0 : &thing;
        const float expected = ForcePrimitiveFadeDistance ? static_cast<float>(PrimitiveFadeDistance) : def.distance;
        if (appearance.GetFadeDistance()!=expected) return 1;
    }
    puts("004bc180_TEST PASS 8192 cases, 4096 forced signed distances and 4096 definition distances");
    return 0;
}
