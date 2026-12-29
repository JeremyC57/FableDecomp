// Behaviour test for 0x00C1AFB0 PKCStaticQueue<SFileRequest>::GetCount(), linked with the row object.
#include <cstdio>
struct SFileRequest;
#include "libpk/PKCStaticQueue.h"
struct SQueue { void* Table; unsigned long Capacity; void* Slots; unsigned long Used, Write; };   // the words of the queue
typedef PKCStaticQueue<SFileRequest> TQueue;

int main()
{
    SQueue q = { 0, 11, 0, 22, 33 };
    bool ok = ((TQueue*)&q)->TQueue::GetCount() == 22 && q.Capacity == 11 && q.Used == 22 && q.Write == 33;
    q.Used = 0x80000001; ok &= ((TQueue*)&q)->TQueue::GetCount() == 0x80000001;
    std::printf(ok ? "PASS_00c1afb0\n" : "00c1afb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
