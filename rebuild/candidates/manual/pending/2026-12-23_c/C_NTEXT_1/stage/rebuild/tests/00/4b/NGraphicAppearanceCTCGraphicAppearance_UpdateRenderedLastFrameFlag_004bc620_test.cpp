// Behaviour test for 0x004BC620: NGraphicAppearance::CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const -- keeps the frame (+0x54) and whether one of the primitives was rendered (bit 6 of +0x59)
// Lists of 0 to 3 primitives, empty handles among them; without drawn primitives (bit 7) none is asked; the other bits stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateRenderedLastFrameFlag@CTCGraphicAppearance@NGraphicAppearance@@IBEXXZ")
struct Node { Node *next, *prev; long word[2]; void* primitive; }; struct Primitive { void** table; int answer; }; static void* g_table[6]; static unsigned char g_appearance[0x60]; static int g_asked;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static bool __fastcall WasRendered(Primitive* self) { CHECK(self->table == g_table); ++g_asked; return self->answer == 2; }
extern "C" long __fastcall GetFrame() { Log("frame"); return 4711; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
int main()
{
    char* const level = Here();
    for (int i = 0; i < 6; ++i) g_table[i] = (void*)Wrong; g_table[4] = (void*)WasRendered;
    for (int count = 0; count < 4; ++count) for (int all = 0; all < 27; ++all) for (int bits = 0; bits < 256; ++bits) {
        Node head, node[3]; Primitive primitive[3]; int k = all, asked = 0; bool yes = false; Node* last = &head; for (int n = 0; n < count; ++n, k /= 3) { primitive[n].table = g_table; primitive[n].answer = k % 3; node[n].primitive = k % 3 ? &primitive[n] : 0; node[n].word[0] = node[n].word[1] = 0; if (bits & 0x80 && !yes && k % 3) { ++asked; yes = k % 3 == 2; } last->next = &node[n]; node[n].prev = last; last = &node[n]; } last->next = &head; head.prev = last;
        memset(g_appearance, 0x5A, sizeof g_appearance); At<Node*>(g_appearance, 0x38) = &head; g_appearance[0x59] = (unsigned char)bits; g_asked = 0; (Dirty(), Function(g_appearance)); EXPECT("frame ");
        CHECK(g_asked == asked && At<long>(g_appearance, 0x54) == 4711 && g_appearance[0x59] == ((bits & ~0x40) | (yes ? 0x40 : 0)) && g_appearance[0x58] == 0x5A && g_appearance[0x5A] == 0x5A);
    }
    CHECK(Here() == level);
    printf(g_fails ? "004bc620_TEST FAIL\n" : "004bc620_TEST PASS\n");
    return g_fails ? 1 : 0;
}
