// PKCQueue<T> and PKCStaticQueue<T> -- libpk's queue interface and its fixed-capacity ring.
// Identity: the trace strings "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h" (line 57 "This queue is full!", line 67
//   "Nothing in this queue - you should have checked first!") name the file and the class; four vtables of four slots over one body
//   shape (0x012B2FC8, 0x012B8024, 0x012B80C8, 0x012B8364) are the instantiations. libpk has no PDB and no RTTI: names descriptive.
// Slots: 0 Pop, 1 Push, 2 GetCount, 3 IsFull; no destructor slot. Pop returns the item by value (a word in eax, a record through
//   the hidden pointer). Bodies stay in their rows: retail calls every instance out of line.
#ifndef FABLE_LIBPK_PKCSTATICQUEUE_H
#define FABLE_LIBPK_PKCSTATICQUEUE_H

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

#endif
