// NF559 (2026-11-30): behaviour test for NUISystem::CClickable::Initialise (0x0055AC90) after the port onto engine/NUISystem_CClickable.h:
// the row now defines ?Initialise@CClickable@NUISystem@@UAEXXZ and calls ?Initialise@CHoverable@NUISystem@@UAEXXZ. The test supplies the
// base call (counted) and calls the member non-virtually on a zeroed object image: the hoverable base runs once, then the component's
// Time (+0x30) is copied into LastInputTime (+0x190). Was the HEAD test of the extern "C" stand-in FableClickableInit_0055ac90.
#include <cstdio>
#include <cstring>
namespace NUISystem {
class CHoverable { public: virtual void Initialise(); };
class CClickable : public CHoverable { public: virtual void Initialise(); };
}
static int g_base = 0;
void NUISystem::CHoverable::Initialise() { g_base++; }
int main()
{
    static unsigned char image[0x1a0];
    std::memset(image, 0, sizeof(image));
    float t = 12.5f; std::memcpy(image + 0x30, &t, 4);
    NUISystem::CClickable* c = reinterpret_cast<NUISystem::CClickable*>(image);
    c->NUISystem::CClickable::Initialise();
    float got; std::memcpy(&got, image + 0x190, 4);
    if (g_base != 1) { std::printf("BAD_BASE\n"); return 1; }
    if (got != 12.5f) { std::printf("BAD_COPY\n"); return 1; }
    std::printf("CLICKINIT_0055ac90_OK\n");
    return 0;
}
