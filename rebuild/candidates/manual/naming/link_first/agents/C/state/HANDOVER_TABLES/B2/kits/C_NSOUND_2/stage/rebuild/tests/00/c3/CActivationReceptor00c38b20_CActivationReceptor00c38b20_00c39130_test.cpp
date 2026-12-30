// Behaviour test of 0x00C39130, run on the object of the row: the five channels in their order, each box over its own queue with a limit of 1; state 0, the decoder, the volume at 0, no length, position, loop count or streamer, scale 1
#define ROW "00c39130"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#include <new>
static char* g_at; static int g_k; static long Off(const void* p) { return (const char*)p - g_at; } struct CMessageQueue;
static void Queue(const void* p) { Throw(); static const long at[5] = { 0, 0x2c, 0x60, 0x94, 0xcc }; CHECK(Off(p) == at[g_k]); Step("q"); }
static void Box(const void* box, const void* queue, long limit) { static const long b[5] = { 0x0c, 0x40, 0x74, 0xac, 0xd8 }, q[5] = { 0, 0x2c, 0x60, 0x94, 0xcc }; CHECK(Off(box) == b[g_k] && Off(queue) == q[g_k] && limit == 1); char s[2] = { (char)('1' + g_k++), 0 }; Step(s); }
class CInstanceFinalMessage; class CInstanceFormatMessage; class CInstanceFrameMessage; struct SInstanceStartMessage; class CInstanceStopMessage; template <class T> class PKCOneShotQueue { public: PKCOneShotQueue(); };
#define PART(TAG, ITEM, BOX, CHANNEL) template<> PKCOneShotQueue<ITEM>::PKCOneShotQueue() { Queue(this); } struct BOX { BOX(CMessageQueue* queue, long maximum); }; BOX::BOX(CMessageQueue* q, long n) { Box(this, q, n); } struct CHANNEL { ~CHANNEL(); }; CHANNEL::~CHANNEL() { Step("x"); }
PART(1, CInstanceFinalMessage, CInstanceFinalMailbox, CInstanceFinalChannel)
PART(2, CInstanceFormatMessage, CInstanceFormatMailbox, CInstanceFormatChannel)
PART(3, CInstanceFrameMessage, CInstanceFrameMailbox, CInstanceFrameChannel)
PART(4, SInstanceStartMessage, CInstanceStartMailbox, CInstanceStartChannel)
PART(5, CInstanceStopMessage, CInstanceStopMailbox, CInstanceStopChannel)
class CASyncDecoder { public: CASyncDecoder(); ~CASyncDecoder(); }; CASyncDecoder::CASyncDecoder() { CHECK(Off(this) == 0xfc && W(g_at, 0xf8) == 0); Step("d"); } CASyncDecoder::~CASyncDecoder() { Step("x"); }
struct CInterpolatedFloat { CInterpolatedFloat(float, float); }; CInterpolatedFloat::CInterpolatedFloat(float a, float b) { CHECK(Off(this) == 0x138 && a == 0 && b == 0); Step("v"); }
class PKCCriticalSection { public: ~PKCCriticalSection(); }; PKCCriticalSection::~PKCCriticalSection() { } class PKCSemaphore { public: ~PKCSemaphore(); }; PKCSemaphore::~PKCSemaphore() { }
class CInstance { public: CInstance(); };
int main()
{
    static long raw[0x184 / 4]; memset(raw, 0x55, sizeof raw); g_at = (char*)raw; CInstance* p = new (raw) CInstance; CHECK((void*)p == raw); ORDER("q1q2q3q4q5dv"); CHECK(raw[0xf8 / 4] == 0 && raw[0x16c / 4] == 0 && raw[0x170 / 4] == -1 && raw[0x174 / 4] == -1 && raw[0x178 / 4] == -1 && F(raw, 0x17c) == 1.0f && raw[0x180 / 4] == 0x55555555);
    g_k = 0; THROWS(new (raw) CInstance);
    if (g_bad) { printf("00c39130_TEST FAIL\n"); return 1; }
    printf("00c39130_TEST PASS\n");
    return 0;
}
