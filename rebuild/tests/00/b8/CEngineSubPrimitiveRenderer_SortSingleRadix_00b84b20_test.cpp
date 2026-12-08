// 00b84b20 test: CEngineSubPrimitiveRenderer::SortSingleRadix -- one stable counting-sort pass on digit `radix` (10 bits) of each key;
// three passes sort fully; equal digits keep their input order.
#include <stdio.h>
#include <string.h>
struct CSortElement { unsigned long Key; void* Primitive; };
struct TRenderer {
    void SortSingleRadix(const CSortElement* source, CSortElement* destination, unsigned long count, unsigned long radix);
};
void TRenderer::SortSingleRadix(const CSortElement* source, CSortElement* destination, unsigned long count, unsigned long radix)
{
    unsigned long offsets[1024];
    unsigned long counts[1024];
    memset(counts, 0, sizeof(counts));
    for (unsigned long i = 0; i < count; ++i) {
        unsigned long value = (source[i].Key >> (radix * 10)) & 0x3ff;
        counts[value]++;
    }
    offsets[0] = 0;
    for (unsigned long j = 1; j < 1024; ++j)
        offsets[j] = offsets[j - 1] + counts[j - 1];
    for (unsigned long k = 0; k < count; ++k) {
        unsigned long value = (source[k].Key >> (radix * 10)) & 0x3ff;
        unsigned long index = offsets[value]++;
        destination[index] = source[k];
    }
}
int main()
{
    int ok = 1;
    unsigned long keys[7] = { 900000, 3, 70000, 3, 1024, 0x3fffffff, 2050 };
    CSortElement a[7], b[7];
    for (int i = 0; i < 7; ++i) { a[i].Key = keys[i]; a[i].Primitive = (void*)(i + 1); }
    TRenderer r;
    r.SortSingleRadix(a, b, 7, 0);                     // low digits: 900000&1023=896, 3, 70000&1023=368, 3, 0, 1023, 2
    unsigned long low[7] = { 1024, 2050, 3, 3, 70000, 900000, 0x3fffffff };
    for (int i = 0; i < 7; ++i) if (b[i].Key != low[i]) ok = 0;
    if (b[2].Primitive != (void*)2 || b[3].Primitive != (void*)4) ok = 0;   // stable
    r.SortSingleRadix(b, a, 7, 1);
    r.SortSingleRadix(a, b, 7, 2);
    unsigned long sorted[7] = { 3, 3, 1024, 2050, 70000, 900000, 0x3fffffff };
    for (int i = 0; i < 7; ++i) if (b[i].Key != sorted[i]) ok = 0;
    r.SortSingleRadix(b, a, 0, 0);                     // empty pass leaves destination alone
    if (a[0].Key != b[0].Key && a[0].Key == 0) ok = 0;
    printf(ok ? "00b84b20_TEST PASS\n" : "00b84b20_TEST FAIL\n");
    return ok ? 0 : 1;
}