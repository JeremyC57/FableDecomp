#ifndef FABLE_LIBPK_DINKUMWAREVECTOR_H
#define FABLE_LIBPK_DINKUMWAREVECTOR_H
// std::vector of the VC7.1 (Dinkumware) library, with which libpk was built; the engine uses STLport 4.6. Only what the rows need:
// ~vector 0x00C14460 (PKCStreamRequest*), 0x00C14490 (PKCRequest*). A translation unit that includes this uses no other std:: containers.
void __cdecl operator delete(void* block) throw();   // 0x00BFE9BC (nothrow, as VC7.1 <new> declares it)
namespace std {
template <class _Ty> class allocator {
public:
    void deallocate(_Ty* _Ptr, unsigned int) { operator delete(_Ptr); }
};
template <class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) { }
#ifdef FABLE_RETAIL_DINKUMWARE_VECTOR_DTOR_DECL
    ~vector();                                     // out of line in retail
#else
    ~vector() { _Tidy(); }
#endif
#ifdef FABLE_RETAIL_DINKUMWARE_VECTOR_INSERT     // opt-in (kit C_PKTABLES_4): insert of one element, over the called _Insert_n
    typedef _Ty* iterator;
    unsigned int size() const { return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); }
    iterator begin() { return (_Myfirst); }
    iterator end() { return (_Mylast); }
    iterator insert(iterator _Where, const _Ty& _Val)
    {
        unsigned int _Off = size() == 0 ? 0 : _Where - begin();
        _Insert_n(_Where, (unsigned int)1, _Val);
        return (begin() + _Off);
    }
    void _Insert_n(iterator _Where, unsigned int _Count, const _Ty& _Val);   // 0x00C14270 (PKCRequest*), 0x00C14080 (PKCStreamRequest*)
#endif
    void _Tidy()
    {
        if (_Myfirst != 0)
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
    }
    _Ax _Alval;                                    // +0x00 (an empty allocator padded to a word)
    _Ty* _Myfirst;                                 // +0x04
    _Ty* _Mylast;                                  // +0x08
    _Ty* _Myend;                                   // +0x0c
};
}
#endif
