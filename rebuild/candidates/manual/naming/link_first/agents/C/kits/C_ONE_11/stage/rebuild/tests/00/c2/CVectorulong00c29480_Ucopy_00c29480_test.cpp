// Behaviour test for 0x00C29480 on the row's own object: Dinkumware vector<PKCHandleBasedMemoryPool::CHeader*>::_Ucopy moves [first, last) to ptr and returns ptr + count
#include <stdio.h>
#include <stdlib.h>

class PKCHandleBasedMemoryPool { public: class CHeader; };
typedef PKCHandleBasedMemoryPool::CHeader* Item;
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {      // declared only as far as the call needs it; the function is that of the row's object
protected:
    template <class I> T* _Ucopy(I first, I last, T* ptr);      // 0x00C29480
    T* _Ufill(T* ptr, unsigned int count, const T& value);
    void _Xlen() const;
};
// The object also holds the insertion 0x00C295B0, which this test never calls; what that one needs only has to link.
template <class T, class A> T* vector<T, A>::_Ufill(T*, unsigned int, const T&) { abort(); return 0; }
template <class T, class A> void vector<T, A>::_Xlen() const { abort(); }
template <class I, class J> J __fastcall copy_backward(I, I, J last) { abort(); return last; }
template <class I, class T> void __fastcall fill(I, I, const T&) { abort(); }
template class vector<Item>;
template Item* __fastcall copy_backward(Item*, Item*, Item*);
template void __fastcall fill(Item*, Item*, const Item&);
}
struct Vector : std::vector<Item> {
    Item* Copy(Item* first, Item* last, Item* ptr) { return this->_Ucopy(first, last, ptr); }
};

static Item At(unsigned int n) { return reinterpret_cast<Item>(n); }

int main()
{
    Item buf[10];
    for (int i = 0; i < 10; ++i) buf[i] = At(100u + i);
    Vector v;
    Item dst[7] = { 0, 0, 0, 0, 0, 0, At(7u) };
    bool ok = v.Copy(buf, buf + 6, dst) == dst + 6;
    for (int i = 0; i < 6; ++i) ok = ok && dst[i] == At(100u + i);
    ok = ok && dst[6] == At(7u);                             // nothing behind the end
    ok = ok && v.Copy(buf, buf + 5, buf + 2) == buf + 7;     // overlapping, to the right
    ok = ok && buf[0] == At(100u) && buf[1] == At(101u) && buf[2] == At(100u) && buf[6] == At(104u) && buf[7] == At(107u);
    ok = ok && v.Copy(buf, buf, dst) == dst && dst[0] == At(100u);
    if (!ok) { printf("00c29480_TEST FAIL\n"); return 1; }
    printf("00c29480_TEST PASS\n");
    return 0;
}
