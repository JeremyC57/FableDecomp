#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
extern "C" void* __cdecl malloc(unsigned int size);          // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14

#pragma pack(push, 1)
#include "engine/C3DVector.h"
#pragma pack(pop)

template <class T> class CArray {                       // retail CArray: an STLport vector (first, last, end)
public:
    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    CArray() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
    CArray(const CArray& other);                        // 0x006F0810 (the vector<C3DVector> copy constructor)
    ~CArray()
    {
        if (m_pFirst != 0)
            free(m_pFirst);
    }
};

// Same-TU stand-in for the out-of-line copy constructor 0x006F0810 (STLport vector copy: allocate size() elements, copy
// them), compiled under auto_inline(off) + noinline: retail's whole-program build knew it only reads `other`, so the
// default temporary handed to it stays known-empty and its release folds away. Only operator[] is graded.
#pragma auto_inline(off)
template <class T> __declspec(noinline) CArray<T>::CArray(const CArray& other)
{
    unsigned int n = other.m_pLast - other.m_pFirst;
    m_pFirst = n ? (T*)malloc(n * sizeof(T)) : 0;
    m_pLast = m_pFirst;
    m_pEnd = m_pFirst + n;
    for (const T* p = other.m_pFirst; p != other.m_pLast; ++p, ++m_pLast)
        *m_pLast = *p;
}
#pragma auto_inline(on)

namespace std {
template CArray<C3DVector>& map<unsigned long, CArray<C3DVector> >::operator[](const unsigned long&);
}
 // namespace std