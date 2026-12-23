// Behaviour test for 0x0047931E CPersistTraits<std::list<COpinionTransientOffset> >::TransferBinaryOut(CDataOutputStream&, const std::list<COpinionTransientOffset>&):
// writes the count, then each 0x18-byte record in list order; an empty list writes the count 0 alone.
#include <stdio.h>
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
typedef std::list<COpinionTransientOffset> COffsets;
template<> void CPersistTraits<COffsets>::TransferBinaryOut(CDataOutputStream& os, const COffsets& value);   // the row
template unsigned int std::list<COpinionTransientOffset>::size() const;                                       // 0x00479359, the header's body

static int g_writes = 0, g_counts = 0;
static long g_count = -1, g_sizes[8];
static const void* g_data[8];
static void* g_this = 0;
// Stands for 0x00993EB0
void CDataOutputStream::WriteSLONG(long value) { g_this = this; g_count = value; ++g_counts; }

struct FakeStream {   // the stream's table: Write is slot 4
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void Write(const void* data, long size) { if (g_writes < 8) { g_data[g_writes] = data; g_sizes[g_writes] = size; } ++g_writes; }
};
struct Node { Node* next; Node* prev; unsigned char value[0x18]; };

int main(void)
{
    static Node head, a, b;
    head.next = &a; a.next = &b; b.next = &head;
    head.prev = &b; b.prev = &a; a.prev = &head;
    Node* storage = &head;                      // the list is one word: the sentinel pointer
    FakeStream fake; char traits[4];
    CDataOutputStream& stream = *(CDataOutputStream*)(void*)&fake;
    ((CPersistTraits<COffsets>*)(void*)traits)->TransferBinaryOut(stream, *(const COffsets*)(const void*)&storage);
    bool ok = sizeof(COffsets) == 4 && sizeof(COpinionTransientOffset) == 0x18 && g_this == (void*)&fake && g_counts == 1 && g_count == 2 && g_writes == 2
        && g_data[0] == a.value && g_sizes[0] == 0x18 && g_data[1] == b.value && g_sizes[1] == 0x18;
    head.next = head.prev = &head; g_writes = g_counts = 0; g_count = -1;
    ((CPersistTraits<COffsets>*)(void*)traits)->TransferBinaryOut(stream, *(const COffsets*)(const void*)&storage);
    ok = ok && g_counts == 1 && g_count == 0 && g_writes == 0;
    printf(ok ? "CPERSISTTRAITS_OPINION_TRANSFER_OUT_TEST PASS\n" : "CPERSISTTRAITS_OPINION_TRANSFER_OUT_TEST FAIL\n");
    return ok ? 0 : 1;
}
