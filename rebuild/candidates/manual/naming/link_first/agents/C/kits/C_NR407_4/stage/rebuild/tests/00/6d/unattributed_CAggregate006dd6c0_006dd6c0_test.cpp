// Behaviour test for 0x006DD6C0, the implicit destructor of CCreatureAction_ShowToSheatheTrophy. It links the row's object.
// The two intelligent pointers of the base CCreatureAction_ShowTrophy are destroyed, the later member first (+0xB5, then +0xA8), then the CCreatureActionBase part.
#include <cstdio>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=??1CCreatureAction_ShowToSheatheTrophy@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroy@4")
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@BaseDestroy@4")

static unsigned char g_object[0xC0];                   // sizeof CCreatureAction_ShowToSheatheTrophy in Fable.exe (static assert of its engine header; Ego_r.pdb has 0xCC)
static int g_count; static int g_order[4];
static void Note(int what) { if (g_count < 4) g_order[g_count] = what; ++g_count; }
extern "C" void __fastcall Run(void* object);
extern "C" void __fastcall PointerDestroy(unsigned char* pointer) { Note(int(pointer - g_object)); }
extern "C" void __fastcall BaseDestroy(unsigned char* object) { Note(0x1000 + int(object - g_object)); }

int main()
{
    unsigned char before[0xC0]; std::memset(g_object, 0xCD, sizeof g_object); std::memcpy(before, g_object, sizeof before);
    Run(g_object);
    if (g_count != 3 || g_order[0] != 0xB5 || g_order[1] != 0xA8 || g_order[2] != 0x1000 || std::memcmp(before, g_object, sizeof before)) {
        std::printf("006dd6c0_TEST FAIL %d: %x %x %x\n", g_count, g_order[0], g_order[1], g_order[2]);
        return 1;
    }
    std::printf("006dd6c0_TEST PASS\n");
    return 0;
}
