// PKCQueue<T> and PKCStaticQueue<T> -- libpk's queue interface and its fixed-capacity ring.
// Identity: the trace strings "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h" (line 57 "This queue is full!", line 67
//   "Nothing in this queue - you should have checked first!") name the file and the class; four vtables of four slots over one body
//   shape (0x012B2FC8, 0x012B8024, 0x012B80C8, 0x012B8364) are the instantiations. libpk has no PDB and no RTTI: names descriptive.
// Slots: 0 Pop, 1 Push, 2 GetCount, 3 IsFull; no destructor slot. Pop returns the item by value (a word in eax, a record through
//   the hidden pointer). Retail calls every instance out of line; the bodies stand below
//   the class, behind FABLE_RETAIL_PKCSTATICQUEUE_BODIES and _PUSH_POP.
#ifndef FABLE_LIBPK_PKCSTATICQUEUE_H
#define FABLE_LIBPK_PKCSTATICQUEUE_H

// The interface has a class table of its own for every item type, four pure slots each: 0x012B3084 (SFileRequest), 0x012B8014 (SDecoderMessage),
//   0x012B80D8 (the item of 0x00C49F10) and 0x012B8374 (unsigned long). Only its constructor stores it (0x00C1B1D0, 0x00C48D80, 0x00C49DC0,
//   0x00C4BE70); nothing in Fable.exe calls these four: the compiler
//   expands them in the constructor of the queue and drops the store there.
template<class T> class PKCQueue {              // the interface PKCMailbox drives
public:
    virtual T Pop() = 0;                        // slot 0
    virtual long Push(const T* item) = 0;       // slot 1
    virtual unsigned long GetCount() = 0;       // slot 2
    virtual long IsFull() = 0;                  // slot 3
};

template<class T> class PKCStaticQueue : public PKCQueue<T> {   // 0x14 bytes
public:
    PKCStaticQueue(long capacity);
    ~PKCStaticQueue();                          // not virtual
    virtual T Pop();
    virtual long Push(const T* item);
    virtual unsigned long GetCount();
    virtual long IsFull();
    int OldestIndex();                          // write index minus count, wrapped by the capacity
    unsigned long m_capacity;                   // +0x04
    T* m_pSlots;                                // +0x08
    unsigned long m_used;                       // +0x0c
    unsigned long m_writeIndex;                 // +0x10
};

#ifdef FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
#ifndef FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES
#endif
#endif
#ifdef FABLE_RETAIL_PKCSTATICQUEUE_BODIES
// Opt-in: the bodies. They belong in this file: the trace texts of Push and Pop name libpk\PKCStaticQueue.h, lines 57 and 67.
// GetCount (0x00C1AFB0 SFileRequest, 0x00C4BC00 unsigned long), IsFull (0x00C1AFC0, 0x00C4BC10), OldestIndex (0x00C4BF80 unsigned long).
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return m_used; }

template<class T> long PKCStaticQueue<T>::IsFull() { return m_used >= m_capacity; }

// Inline-budget: Pop 0x00C4BEB0 calls 0x00C4BF80; without noinline VC7.1 expands it there and 96 bytes of Pop differ.
#ifdef _MSC_VER
#define FABLE_PKCSTATICQUEUE_NOINLINE __declspec(noinline)
#else
#define FABLE_PKCSTATICQUEUE_NOINLINE
#endif
template<class T> FABLE_PKCSTATICQUEUE_NOINLINE int PKCStaticQueue<T>::OldestIndex()
{
    int index = (int)(m_writeIndex - m_used);
    if (index < 0)
        index += m_capacity;
    return index;
}
#endif

#ifdef FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR
// Opt-in: the constructor (0x00C48F80 SDecoderMessage, 0x00C4BE80 unsigned long) and the destructor (0x00C48DB0, 0x00C4BB00). Apart from the others, because they need
// the complete item type and the unit's declarations of operator new and delete, which decide between the array and the scalar form.
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity)
    : m_capacity(capacity),
      m_pSlots(new T[capacity]),
      m_used(0),
      m_writeIndex(0)
{
}

template<class T> PKCStaticQueue<T>::~PKCStaticQueue()
{
    delete[] m_pSlots;
}
#endif

#ifdef FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
// Opt-in: Push (0x00C4BB20 unsigned long) and Pop (0x00C4BEB0 unsigned long). Apart from the three above, because they need engine/CString.h, /EHsc and
// the complete item type.
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#ifndef FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#endif
#ifndef FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#endif
#include "engine/CString.h"

template<class T> long PKCStaticQueue<T>::Push(const T* item)
{
    if (m_used >= m_capacity) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h" << "(" << 57L << ") : " << "This queue is full!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    m_pSlots[m_writeIndex] = *item;
    m_writeIndex = (m_writeIndex + 1) % m_capacity;
    return ++m_used;
}

template<class T> T PKCStaticQueue<T>::Pop()
{
    if (!m_used) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h" << "(" << 67L << ") : " << "Nothing in this queue - you should have checked first!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    int index = OldestIndex();
    --m_used;
    return m_pSlots[index];
}
#endif

#endif
