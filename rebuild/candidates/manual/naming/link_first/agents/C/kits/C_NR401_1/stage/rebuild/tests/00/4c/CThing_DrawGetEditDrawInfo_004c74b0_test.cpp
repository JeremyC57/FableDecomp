// Behaviour test for 0x004C74B0, CThing::DrawGetEditDrawInfo. It links the row's object.
// Whatever stood there before: the player number of the thing with its sign, the colour 80 80 80 FF, an empty name, no effect radius in use; no other byte changes, and the result is true.
#include <cstdio>
#include <cstring>

class CCharString { public: const char* Text; const CCharString& operator=(const char* text); };
static int g_texts;
const CCharString& CCharString::operator=(const char* text) { ++g_texts; Text = text; return *this; }
class CEditEngineDrawInfo { public: unsigned char Before[0x10]; CCharString Fullname; unsigned char Colour[4]; long PlayerOwner; float EffectRadius; bool UsesEffectRadius; unsigned char After[7]; };
class CThing { public: virtual bool DrawGetEditDrawInfo(float, CEditEngineDrawInfo* info) const; };
#define CHECK(x) if (!(x)) { std::printf("004c74b0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    if (sizeof(CEditEngineDrawInfo) != 0x28) return 3;
    static signed char thing[0x100];
    for (int number = -128; number < 128; ++number) for (int fill = 0; fill < 256; fill += 85) {
        std::memset(thing, 7, sizeof thing); thing[0x90] = (signed char)number;
        CEditEngineDrawInfo info, want; std::memset(&info, fill, sizeof info); std::memset(&want, fill, sizeof want);
        g_texts = 0;
        CHECK(((CThing*)thing)->CThing::DrawGetEditDrawInfo(1.0f, &info))
        CHECK(g_texts == 1 && info.Fullname.Text != 0 && info.Fullname.Text[0] == 0)
        want.Fullname.Text = info.Fullname.Text; want.Colour[0] = want.Colour[1] = want.Colour[2] = 0x80; want.Colour[3] = 0xFF; want.PlayerOwner = number; want.UsesEffectRadius = false;
        CHECK(std::memcmp(&info, &want, sizeof info) == 0)
    }
    std::printf("004c74b0_TEST PASS\n");
    return 0;
}
