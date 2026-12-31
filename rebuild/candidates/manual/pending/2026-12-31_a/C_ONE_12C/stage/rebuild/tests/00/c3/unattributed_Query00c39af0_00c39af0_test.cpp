// Behaviour test for 0x00C39AF0 CInstanceStopMailbox::GetCount: links the row's object. The count comes from slot 2 of the queue at +0x18 while the section of the mailbox is held.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z=@Enter@12")
#pragma comment(linker, "/alternatename:??1PKCProtectionInstance@@QAE@XZ=@Leave@4")
#pragma comment(linker, "/alternatename:@CountRow@4=?GetCount@CInstanceStopMailbox@@QAEJXZ")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Queue { void** vft; }; struct Box { char section[0x18]; Queue* queue; char rest[16]; };
extern "C" long __fastcall CountRow(Box* self);
static Box g_box; static Queue g_queue; static void* g_table[8]; static int g_held, g_entered; static void* g_lock;
extern "C" {
void* __fastcall Enter(void* lock, int, void* section) { WANT(section == &g_box && g_held == 0); ++g_held; ++g_entered; g_lock = lock; return lock; }
void __fastcall Leave(void* lock) { WANT(lock == g_lock && g_held == 1); --g_held; }
}
static long __fastcall Count(Queue* q) { WANT(q == &g_queue && g_held == 1); return 7; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
int main()
{
    for (int i = 0; i < 8; ++i) g_table[i] = (void*)NotASlot;
    g_table[2] = (void*)Count; g_queue.vft = g_table; g_box.queue = &g_queue;
    WANT(CountRow(&g_box) == 7); WANT(g_held == 0 && g_entered == 1);
    printf(g_bad ? "00c39af0_TEST FAIL\n" : "00c39af0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
