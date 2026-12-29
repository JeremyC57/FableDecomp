#ifndef FABLE_LIBPK_CPTRARRAY_H
#define FABLE_LIBPK_CPTRARRAY_H
// CPtrArray<T> -- libpk's growing array (descriptive: no PDB, no RTTI, no file name in the strings). Layout from Add 0x00C1E8D0 and the
// destructors 0x00C0EF40 (CSample*), 0x00C1E600 (CBlendEntry*) and 0x00C34D00 (CPlaybackEntry*).
#ifdef FABLE_RETAIL_CPTRARRAY_DTOR
void __cdecl operator delete[](void* block);   // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it)
#endif
template <class T> struct CPtrArray {
    T*            m_data;                          // +0x00
    unsigned long m_capacity;                      // +0x04
    unsigned long m_count;                         // +0x08
#ifdef FABLE_RETAIL_CPTRARRAY_CTOR
    CPtrArray() : m_data(0), m_capacity(0), m_count(0) { }
#endif
#ifdef FABLE_RETAIL_CPTRARRAY_DTOR
    ~CPtrArray() { if (m_data) { delete[] m_data; m_data = 0; } }
#elif defined(FABLE_RETAIL_CPTRARRAY_DTOR_DECL)
    ~CPtrArray();                                  // out of line in retail
#endif
#ifdef FABLE_RETAIL_CPTRARRAY_GETAT                // opt-in (row 0x00C44CE0): expanded there, no copy of its own
    T GetAt(unsigned long index) const { return m_data[index]; }
#endif
    void Grow(unsigned long);
    void Add(T entry) {
        if (m_capacity - m_count == 0) Grow(1);
        m_data[m_count++] = entry;
    }
    long Find(T entry) {
        long found=-1;
        for (long i=m_count-1; i>=0 && found<0; --i)
            if (m_data[i]==entry) found=i;
        return found;
    }
#ifdef FABLE_RETAIL_CPTRARRAY_REMOVE               // the destructors 0x00C34B80, 0x00C34E60 and 0x00C42AD0 expand it; the other callers call it
    void Remove(T entry) {
        for (unsigned long i=Find(entry); i<m_count-1; ++i) m_data[i] = m_data[i+1];
        --m_count;
    }
#else
    void Remove(T);
#endif
};
#endif
