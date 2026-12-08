// std::vector::vector(unsigned int __n) -- (<char>) the zero-filled size constructor: allocate n elements, fill with char()
// Leaf: ??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00410F30, 77 bytes, thiscall, `ret 4`.
// Identity (DEF60 bq409): vector<char>::vector(size_type), FableWin.pdb ??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z (0x0188E700).
//   Retail's only callers are CWorld::LoadQuestsFromFile 0x004A0D90 (0x004A0DCF) and CWorldMap::LoadFromFile 0x00507C30 (0x00507DDE);
//   their FableWin twins call vector<char>(n) 0x0188E700 directly (0x01B42098, 0x01C79A1F), while every FableWin caller of
//   CArray<char>(n) 0x0188ADB0 has its retail twin call 0x00411910 (that address's row). Was the descriptive vector<signed char> stand-in
//   (no PDB name set has a vector<signed char> symbol).
// Callees: malloc 0x00BFEA0E (STLport __malloc_alloc through allocator<char>::allocate, skipped for n == 0).
// Shape (family M016, representative 0x00410F30): `_Vector_base(n, a)` zeroes the three words, allocates, sets
//   _M_end_of_storage = start + n; then `_M_finish = uninitialized_fill_n(_M_start, n, char())`, which STLport 4.6
//   specialises for the char types as memset (inlined /Oi as rep stosd + rep stosb).
extern "C" void* __cdecl malloc(unsigned int);
extern "C" void* __cdecl memset(void*, int, unsigned int);
namespace std {
template <class _Tp> class allocator {
public:
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
};
template <class _Tp, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _STLP_alloc_proxy(const _Alloc& __a, _Tp __p) : _Alloc(__a), _M_data(__p) { }
    _Tp _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base(unsigned int __n, const _Alloc& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0)
    {
        _M_start = _M_end_of_storage.allocate(__n);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + __n;
    }
    _Tp* _M_start;                                        // +0x00
    _Tp* _M_finish;                                       // +0x04
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;    // +0x08
};
inline char* uninitialized_fill_n(char* __first, unsigned int __n, const char& __val)
{
    memset(__first, __val, __n);
    return __first + __n;
}
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    explicit vector(unsigned int __n) : _Vector_base<_Tp, _Alloc>(__n, _Alloc())
    {
        this->_M_finish = uninitialized_fill_n(this->_M_start, __n, _Tp());
    }
};
template class vector<char>;
}