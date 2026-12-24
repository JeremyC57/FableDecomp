// 0x00705FE0 CTCHeroAttachableAppearanceModifiers::HandleMessage: a message of type 3 sets the first bit of the flag byte +0x14, any other type changes nothing.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HANDLEMESSAGE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
namespace NTCMessages {
class CMessageBase { public: virtual ~CMessageBase(); virtual long GetType() const; };
CMessageBase::~CMessageBase() { }
long CMessageBase::GetType() const { return 0; }
}
static int g_calls;
struct TestMessage : NTCMessages::CMessageBase { long type; TestMessage(long t) : type(t) { } virtual long GetType() const { ++g_calls; return type; } };

static int Run(long type, unsigned char before, unsigned char after)
{
    static double storage[0x48 / 8 + 1]; unsigned char* raw = (unsigned char*)storage;
    std::memset(raw, 0xA5, 0x48); raw[0x14] = before;
    CTCHeroAttachableAppearanceModifiers* o = (CTCHeroAttachableAppearanceModifiers*)raw;
    TestMessage m(type); g_calls = 0;
    o->CTCHeroAttachableAppearanceModifiers::HandleMessage(m);
    if (g_calls != 1 || raw[0x14] != after) return 1;
    for (int i = 0; i < 0x48; ++i) if (i != 0x14 && raw[i] != 0xA5) return 1;
    return 0;
}
int main()
{
    if (Run(3, 0x00, 0x01)) { printf("FAIL set\n"); return 1; }
    if (Run(5, 0x00, 0x00)) { printf("FAIL noset\n"); return 1; }
    if (Run(3, 0x80, 0x81)) { printf("FAIL or\n"); return 1; }
    if (Run(2, 0x81, 0x81)) { printf("FAIL keep\n"); return 1; }
    printf("00705fe0_TEST PASS\n");
    return 0;
}
