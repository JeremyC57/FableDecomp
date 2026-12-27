extern "C" void __cdecl free(void*);
class CCardPositionsDef { public: virtual ~CCardPositionsDef(); unsigned char b[0x44]; };
namespace std { template<class T> class allocator{}; template<class T,class A=allocator<T> > class vector { protected: T* s; T* f; T* e; void _M_clear(); };
template<class T,class A> void vector<T,A>::_M_clear() { for (T* p=s;p!=f;++p) p->~T(); free(s);free(s); }
template void vector<CCardPositionsDef>::_M_clear(); }
