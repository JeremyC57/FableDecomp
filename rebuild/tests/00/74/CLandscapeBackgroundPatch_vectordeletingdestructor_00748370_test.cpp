// Behaviour test for 0x00748370, the scalar deleting destructor of std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>. It links the row's object.
// The pointer at +0 is destroyed once, and with bit 0 of the flags the object is deleted after that; the object is returned and the function itself writes nothing of it.
#include <cstdio>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=??_G?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@QAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroy@4")

struct Object { unsigned char Bytes[0x10]; };          // sizeof std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> (Ego_r.pdb)
extern "C" Object* __fastcall Run(Object* object, int, unsigned int flags);
static Object g_object; static int g_pointers, g_deletes, g_bad;
void operator delete(void* block) { if (block != &g_object || g_pointers != 1) g_bad = 1; ++g_deletes; }
extern "C" void __fastcall PointerDestroy(Object* object) { if (object != &g_object || g_deletes) g_bad = 1; ++g_pointers; }
#define CHECK(x) if (!(x)) { std::printf("FAIL_00748370 line %d\n", __LINE__); return 1; }

int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        Object before; std::memset(&g_object, 0xCD, sizeof g_object); before = g_object; g_pointers = g_deletes = g_bad = 0;
        CHECK(Run(&g_object, 0, flags) == &g_object);
        CHECK(!g_bad && g_pointers == 1 && g_deletes == int(flags & 1));
        CHECK(!std::memcmp(&before, &g_object, sizeof before));   // the object is a static one here, it is still there
    }
    std::printf("PASS_00748370\n");
    return 0;
}
