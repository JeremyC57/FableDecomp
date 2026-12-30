#ifndef FABLE_LIBPK_PKCAUTODELETEARRAY_H
#define FABLE_LIBPK_PKCAUTODELETEARRAY_H
// PKCAutoDeleteArray<T> -- libpk's owner of an array; the name comes from the file name in the trace strings, "libpk\PKCAutoDeleteArray.h"
// (libpk has no PDB or RTTI). Destructor of the unsigned short instance: 0x00C169A0.
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
void __cdecl operator delete[](void* block);       // 0x00BFEB1C; without it VC7.1 frees the array with the scalar form
#endif
template <class T> class PKCAutoDeleteArray {
public:
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
    PKCAutoDeleteArray();                          // out of line in retail: 0x00C167B0 for unsigned short
#else
    PKCAutoDeleteArray() : Data(0), Count(0) { }
#endif
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_DTOR_DECL
    ~PKCAutoDeleteArray();                         // out of line in retail
#else
    ~PKCAutoDeleteArray()
    {
        if (Data) {
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
            delete[] Data;                         // the unsigned long array: operator delete[] 0x00BFEB1C (0x00C3B6B0)
#else
            delete Data;                           // retail calls the scalar operator delete 0x00BFE9BC
#endif
            Data = 0;
        }
    }
#endif
#if defined(FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG) || defined(FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS)
    // FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS: these two declarations alone, for the unsigned short instance (libpk/PKCWideString.h).
    void Resize(unsigned long count);              // 0x00C31810 for unsigned long, 0x00C169D0 for unsigned short
    T& operator[](unsigned long index);            // 0x00C2EBC0 for unsigned long, 0x00C16B10 for unsigned short: checks the range
#endif
    T* Data;                                       // +0x00
    unsigned long Count;                           // +0x04
};
#endif
