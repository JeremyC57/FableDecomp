#include <cstdio>

namespace NTCMessages {
class CMessageBase {
public:
    virtual ~CMessageBase() { }
    virtual unsigned long GetType() const = 0;
};
}
class CTCHeroAttachableAppearanceModifiers { public:
    virtual void HandleMessage(const NTCMessages::CMessageBase& message);
    char pad[0x10];
    unsigned char f14;                                       // +0x14
};

static unsigned long g_ret;
class CTestMessage : public NTCMessages::CMessageBase { public: virtual unsigned long GetType() const { return g_ret; } };

int main()
{
    CTestMessage m;

    CTCHeroAttachableAppearanceModifiers o1;
    o1.f14 = 0;
    g_ret = 3;
    o1.CTCHeroAttachableAppearanceModifiers::HandleMessage(m);
    if (o1.f14 != 1) { printf("FAIL set\n"); return 1; }

    CTCHeroAttachableAppearanceModifiers o2;
    o2.f14 = 0;
    g_ret = 5;
    o2.CTCHeroAttachableAppearanceModifiers::HandleMessage(m);
    if (o2.f14 != 0) { printf("FAIL noset\n"); return 1; }

    CTCHeroAttachableAppearanceModifiers o3;
    o3.f14 = 0x80;
    g_ret = 3;
    o3.CTCHeroAttachableAppearanceModifiers::HandleMessage(m);
    if (o3.f14 != 0x81) { printf("FAIL or\n"); return 1; }

    printf("00705fe0_TEST PASS\n");
    return 0;
}
