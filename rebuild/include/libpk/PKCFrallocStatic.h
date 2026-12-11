// PKCFrallocStatic<T> -- libpk's fixed pool (new shared header, chunk 1023; the model of the landed accessor rows 0x00C13700 /
// 0x00C13620): the element count at +4 and the element block at +0x10; Get(index) is the out-of-line bounds-checked accessor
// (0x00C13700 for CPlaybackSlot, 0x00C13620 for CSoundEvent). The class name is the warning's own header file
// "libpk\PKCFrallocStatic.h"; member spellings are the landed accessor's.
#ifndef FABLE_LIBPK_PKCFRALLOCSTATIC_H
#define FABLE_LIBPK_PKCFRALLOCSTATIC_H
#ifdef FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
// Native ring at +0x14 contains one pointer per node. The allocation at +0x10
// has a 20-byte stride. The tree's Add and Remove paths use both slots.
template<class T> class PKCFrallocStatic {
public:
    explicit PKCFrallocStatic(unsigned long count);
#ifdef FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
    ~PKCFrallocStatic();
#else
    ~PKCFrallocStatic() throw();
#endif
    virtual void Return(T* object);
    virtual T* Take();
    T* Get(unsigned long index);
    long GetReadIndex() const;
    unsigned long m_count;
    unsigned long AvailableCount;
    unsigned long WriteIndex;
    T* m_pData;
    T** FreeList;
};
#ifdef FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
// The 00C22520 unwind states distinguish seven trivial-node pools from the
// event array, whose element destructor is called by its vector destructor.
struct PKCTRRedblackNode;
template<> PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic() throw();
#endif
#else
template<class T> class PKCFrallocStatic {
public:
    long m_0;
    unsigned long m_count;                      // +4
    long m_8;
    long m_c;
    T* m_pData;                                 // +0x10
    T* Get(unsigned long index);                // 0x00C13700 <CPlaybackSlot>
};
#endif
#ifdef FABLE_RETAIL_LISTENER_POOL_BODY_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
template<class T> T*PKCFrallocStatic<T>::Get(unsigned long index){
 if(index>=m_count){
  {CString line;
   line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << (long)31 << ") : " << "Error: Fralloc overflow" << "\n";
   if(g_pfnAssertHook)g_pfnAssertHook(line.m_pchData);
  }
  CDebugBreak();
 }
 return &m_pData[index];
}
#endif
#endif

