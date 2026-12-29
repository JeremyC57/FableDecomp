// Links the row object: CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing asks the pointer at +0x0C, reads the byte at +0x2D, then calls SetLastAwareInfo.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class __declspec(novtable) CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; };
class CTCPerceiveThing { public: void SetAsIndirectlyAwareOfPerceivedThing(); private: void SetLastAwareInfo(); };
static CBaseObject* g_item; static const void *g_asked, *g_set; static int g_calls;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_asked = this; return g_item; }
void CTCPerceiveThing::SetLastAwareInfo() { ++g_calls; g_set = this; }
#define CHECK(x) if (!(x)) { printf("007449e0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned char info[0x80];
    memset(info, 1, sizeof info); info[0x2d] = 0; g_item = 0;
    ((CTCPerceiveThing*)info)->SetAsIndirectlyAwareOfPerceivedThing();
    CHECK(g_calls == 0 && g_asked == info + 0x0c)
    g_item = (CBaseObject*)0x01234560;
    ((CTCPerceiveThing*)info)->SetAsIndirectlyAwareOfPerceivedThing();
    CHECK(g_calls == 1 && g_set == info)
    memset(info, 0, sizeof info); info[0x2d] = 1;
    ((CTCPerceiveThing*)info)->SetAsIndirectlyAwareOfPerceivedThing();
    CHECK(g_calls == 1)
    printf("BEHAVIOUR_OK\n");
    return 0;
}
