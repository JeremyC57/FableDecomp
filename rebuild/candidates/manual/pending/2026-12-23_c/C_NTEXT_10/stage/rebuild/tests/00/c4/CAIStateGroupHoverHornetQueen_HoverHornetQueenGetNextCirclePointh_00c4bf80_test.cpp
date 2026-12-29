// Behaviour test for 0x00C4BF80 PKCStaticQueue<unsigned long>::OldestIndex(), linked with the row object.
#include <cstdio>
#include "libpk/PKCStaticQueue.h"
struct SQueue { void* Table; unsigned long Capacity; void* Slots; unsigned long Used, Write; };   // the words of the queue
typedef PKCStaticQueue<unsigned long> TQueue;

static int Oldest(unsigned long capacity, unsigned long used, unsigned long write) { SQueue q = { 0, capacity, 0, used, write }; return ((TQueue*)&q)->OldestIndex(); }

int main()
{
    bool ok = Oldest(8, 3, 5) == 2 && Oldest(8, 5, 3) == 6 && Oldest(8, 5, 5) == 0 && Oldest(8, 8, 1) == 1 && Oldest(8, 1, 0) == 7;
    std::printf(ok ? "OK_HHQ_CIRCLE_TEST\n" : "00c4bf80_TEST FAIL\n");
    return ok ? 0 : 1;
}
