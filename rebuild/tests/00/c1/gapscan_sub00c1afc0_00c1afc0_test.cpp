// Behaviour test for 0x00C1AFC0 PKCStaticQueue<SFileRequest>::IsFull(), linked with the row object.
#include <cstdio>
struct SFileRequest;
#include "libpk/PKCStaticQueue.h"
struct SQueue { void* Table; unsigned long Capacity; void* Slots; unsigned long Used, Write; };   // the words of the queue
typedef PKCStaticQueue<SFileRequest> TQueue;

static long Full(unsigned long capacity, unsigned long used) { SQueue q = { 0, capacity, 0, used, 7 }; return ((TQueue*)&q)->TQueue::IsFull(); }

int main()
{
    bool ok = Full(4, 3) == 0 && Full(4, 4) == 1 && Full(4, 5) == 1 && Full(0, 0) == 1 && Full(0x80000000, 1) == 0 && Full(1, 0x80000000) == 1;   // unsigned
    std::printf(ok ? "PASS_00c1afc0\n" : "00c1afc0_TEST FAIL\n");
    return ok ? 0 : 1;
}
