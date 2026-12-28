// Behaviour test for 0x00A0D4F0: CInputProcessManager::AddInputProcess(process) -- puts the process at the end of the list
// The list has its first and last place and a count; the place itself is part of the process. One process after the other is added and the whole list is read.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* manager, void* edx, void* process);
#pragma comment(linker, "/alternatename:@Function@12=?AddInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z")
struct Place { void* Data; Place* Next; Place* Previous; }; struct Process { long Head[2]; Place Position; long Tail; };
struct Manager { long Table; Place* First; Place* Last; long Count; long Behind; };
int main()
{
    Process processes[6]; Manager manager = { 0x77, 0, 0, 0, 0x78 };
    for (int n = 0; n < 6; ++n) {
        memset(&processes[n], 0x5A, sizeof(Process)); Function(&manager, 0, &processes[n]);
        CHECK(manager.Table == 0x77 && manager.Behind == 0x78 && manager.Count == n + 1 && manager.First == &processes[0].Position && manager.Last == &processes[n].Position);
        for (int i = 0; i <= n; ++i) CHECK(processes[i].Position.Data == &processes[i] && processes[i].Position.Next == (i < n ? &processes[i + 1].Position : 0) && processes[i].Position.Previous == (i ? &processes[i - 1].Position : 0) && processes[i].Head[0] == 0x5A5A5A5A && processes[i].Head[1] == 0x5A5A5A5A && processes[i].Tail == 0x5A5A5A5A);
    }
    printf(g_fails ? "00a0d4f0_TEST FAIL\n" : "00a0d4f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
