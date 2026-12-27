// Behaviour test for 0x0074DDB0 CPersistContext_TransferableVector<CDefIndex>::Resize: hands the new length and a zero CDefIndex to the vector behind TransVector.
// LINKED test: it links the row object; vector<CDefIndex>::resize (0x004E8A87) is defined here under the row's own spelling.
// The test before compared a copy of a made-up function (vec_Umove over EWeaponClass) with itself.
#include <stdio.h>
class CDefIndex { public: long Index; };
namespace std {
template <class T> class allocator { };
template <class T, class A> class vector { public: T* First; T* Last; T* End; void resize(unsigned int size, const T& value); };
}
static void* g_vector; static unsigned int g_size; static long g_value = -1; static int g_calls;
namespace std { template <> void vector<CDefIndex, allocator<CDefIndex> >::resize(unsigned int size, const CDefIndex& value) { g_vector = this; g_size = size; g_value = value.Index; ++g_calls; } }
template <class T> class CPersistContext_TransferableVector {
public:
    std::vector<T, std::allocator<T> >* TransVector;                  // +4, behind the class table
    friend int main();
private:
    virtual void Resize(long size);
};
template <> void CPersistContext_TransferableVector<CDefIndex>::Resize(long size);
int main()
{
    std::vector<CDefIndex, std::allocator<CDefIndex> > items; void* raw[2] = { 0, &items };
    CPersistContext_TransferableVector<CDefIndex>* item = (CPersistContext_TransferableVector<CDefIndex>*)raw;
    item->CPersistContext_TransferableVector<CDefIndex>::Resize(7);
    bool ok = g_calls == 1 && g_vector == &items && g_size == 7 && g_value == 0;
    printf(ok ? "PARITY_OK\n" : "FAIL\n");
    return ok ? 0 : 1;
}
