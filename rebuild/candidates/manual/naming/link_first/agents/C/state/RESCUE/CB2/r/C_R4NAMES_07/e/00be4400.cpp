// public: void __thiscall std::vector<CTVertexLandscapeBackground, std::allocator<CTVertexLandscapeBackground>>::push_back(void)
// Leaf: ?push_back@?$vector@VCTVertexLandscapeBackground@@V?$allocator@VCTVertexLandscapeBackground@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE4400, oracle length 16 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
class CTVertexLandscapeBackground { public: long Values[6]; CTVertexLandscapeBackground() { } };   // 24 bytes, trivially destructible
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    void push_back(const T& x);                   // 0x00BE4380
    void push_back() { push_back(T()); }          // STLport 4.6 stl/_vector.h
private:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
};
template void vector<CTVertexLandscapeBackground>::push_back();
}
