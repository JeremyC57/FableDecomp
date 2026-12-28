typedef unsigned int size_t; extern "C" void* __cdecl malloc(size_t); extern "C" void __cdecl free(void*); class CThing;
struct N { N* next; N* prev; CThing* data; };
namespace std { template<class T> class allocator {}; template<class T,class A> class list { N* node; public: list(const A&); };
template<> list<CThing*,allocator<CThing*> >::list(const allocator<CThing*>& a) { node=(N*)malloc(12); N* n=(N*)malloc(12); n->next=n; n->prev=n; node=n; } }
