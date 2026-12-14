// Leaf: ??4?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"


namespace {
template<class T>
FABLE_FORCEINLINE void destroy_range(T* first,T* last)
{
    for (; first!=last; ++first)
        first->~T();
}

template<class T>
FABLE_FORCEINLINE T* assign_range(const T* first,const T* last,T* result)
{
    for (int count=last-first; count>0; --count) {
        *result=*first;
        ++first;
        ++result;
    }
    return result;
}

template<class T>
inline T* construct_range(const T* first,const T* last,T* result)
{
    T* to=result;
    for (; first!=last; ++first,++to)
        std::_Construct(to,*first);
    return to;
}
template<class T,class A>
FABLE_FORCEINLINE T* allocate_range(A& alloc, unsigned int n,const T* first,const T* last)
{
    T* result=alloc.allocate(n);
    construct_range(first,last,result);
    return result;
}

}

namespace std {
template<class T,class A>
vector<T,A>& vector<T,A>::operator=(const vector<T,A>& source)
{
    if (&source!=this) {
        const size_type n=source.size();
        if (n>size_type(this->_M_end_of_storage._M_data-this->_M_start)) {
            T* storage=allocate_range(this->_M_end_of_storage,n,source.begin(),source.end());
            destroy_range(this->_M_start,this->_M_finish);
            this->_M_end_of_storage.deallocate(this->_M_start,size_type(this->_M_end_of_storage._M_data-this->_M_start));
            this->_M_start=storage;
            this->_M_end_of_storage._M_data=this->_M_start+n;
        } else if (this->size()>=n) {
            T* last=assign_range(source.begin(),source.end(),this->_M_start);
            destroy_range(last,this->_M_finish);
        } else {
            assign_range(source.begin(),source.begin()+this->size(),this->_M_start);
            __uninitialized_copy(source.begin()+this->size(),source.end(),this->_M_finish,__false_type());
        }
        this->_M_finish=this->_M_start+n;
    }
    return *this;
}
template vector<CWideString>& vector<CWideString>::operator=(const vector<CWideString>&);
}
