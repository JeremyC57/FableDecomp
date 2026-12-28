// Behaviour test for 0x00A14E80: CNavigatorManager::IsNavigationMapLoaded(map) -- whether the list of quad trees has one of that map
// Lists of 0 to 5 trees; each number that is in and each beside.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(const void* manager, void* edx, long map);
#pragma comment(linker, "/alternatename:@Function@12=?IsNavigationMapLoaded@CNavigatorManager@@QBE_NJ@Z")
struct Node { Node* Next; Node* Previous; long Fields[2]; long Index; };
int main()
{
    char manager[0x40]; Node nodes[6];
    for (int count = 0; count < 6; ++count) {
        memset(manager, 0x5A, sizeof manager); At<Node*>(manager, 0x24) = &nodes[0];                                       // node 0 is the header; its number must not count
        for (int i = 0; i <= count; ++i) { nodes[i].Next = &nodes[i == count ? 0 : i + 1]; nodes[i].Previous = &nodes[i ? i - 1 : count]; nodes[i].Fields[0] = nodes[i].Fields[1] = 77; nodes[i].Index = i ? i * 10 - 20 : 77; }
        for (long map = -25; map < 90; ++map) { bool in = false; for (int i = 1; i <= count; ++i) in |= nodes[i].Index == map; CHECK(Function(manager, 0, map) == in); }
    }
    printf(g_fails ? "00a14e80_TEST FAIL\n" : "00a14e80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
