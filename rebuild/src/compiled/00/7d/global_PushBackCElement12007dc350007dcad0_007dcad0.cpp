// std::vector<vector<CCard*> >::push_back(const vector<CCard*>& x) -- STLport push_back: copy-construct at _M_finish when there is room (vector<CCard*> copy ctor @ 0x007DC350), else _M_insert_overflow @ 0x007DC9A0
// Leaf: ?push_back@?$vector@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@V?$allocator@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@@2@@std@@QAEXABV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@2@@Z
// C32X run u1 (in place): the CRetailVector_CElement12 stand-in becomes the STLport 4.6 member it is. Body statements unchanged.
//   Identity: its two callees are vector<CCard*>::vector(const vector&) @ 0x007DC350 and
//   vector<vector<CCard*> >::_M_insert_overflow @ 0x007DC9A0 (both landed under these std spellings), called with
//   (_M_finish, __x, __false_type(), 1, true): STLport's push_back. Retail has no direct call to 0x007DCAD0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DCAD0, oracle length 59 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call CElement12_007dc350::CElement12_007dc350(const CElement12_007dc350&) ; S: add dword ptr [esi+4],0xc ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call InsertGrow ; pop esi ; ret 4
//
// STLport 4.6 `push_back(const _Tp& __x)` for a non-POD element: `if (_M_finish != _M_end_of_storage) {
// _Construct(_M_finish, __x); ++_M_finish; } else _M_insert_overflow(_M_finish, __x, __false_type(), 1UL, true);`.
// The placement new keeps its null test; the empty __false_type temporary is homed in this function's dead argument
// slot, which is the address retail pushes.
class CCard;
inline void* operator new(unsigned int, void* p) { return p; }

namespace std {
template <class _Tp> class allocator { };
struct __false_type { __false_type() { } };
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;                                          // +0x00
    _Tp* _M_finish;                                         // +0x04
    _Tp* _M_end_of_storage;                                 // +0x08
    vector(const vector& __x);                              // 0x007DC350 for vector<CCard*>
    void push_back(const _Tp& __x)
    {
        if (this->_M_finish != this->_M_end_of_storage) {
            _Construct(this->_M_finish, __x);
            ++this->_M_finish;
        }
        else
            _M_insert_overflow(this->_M_finish, __x, __false_type(), 1UL, true);
    }
protected:
    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend = false);   // 0x007DC9A0
};

template void vector<vector<CCard*> >::push_back(const vector<CCard*>&);
}
