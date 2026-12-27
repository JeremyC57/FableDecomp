#ifndef FABLE_LIBPK_PKCAUTODELETEARRAY_H
#define FABLE_LIBPK_PKCAUTODELETEARRAY_H
// PKCAutoDeleteArray<T> -- libpk's owner of an array; the name comes from the file name in the trace strings, "libpk\PKCAutoDeleteArray.h"
// (libpk has no PDB or RTTI). Destructor of the unsigned short instance: 0x00C169A0.
template <class T> class PKCAutoDeleteArray {
public:
    PKCAutoDeleteArray() : Data(0), Count(0) { }
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_DTOR_DECL
    ~PKCAutoDeleteArray();                         // out of line in retail
#else
    ~PKCAutoDeleteArray()
    {
        if (Data) {
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_VECTOR_DELETE
            delete[] Data;                         // opt-in (C_LIBPK_4): 0x00C3B6B0 calls operator delete[] 0x00BFEB1C
#else
            delete Data;                           // retail calls the scalar operator delete 0x00BFE9BC
#endif
            Data = 0;
        }
    }
#endif
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
    // Opt-in (C_LIBPK_4): the two members whose trace strings name this file, lines 57 and 77. Declarations only.
    void Resize(unsigned long count);              // unsigned long: 0x00C31810
    T& operator[](unsigned long index);            // unsigned long: 0x00C2EBC0
#endif
    T* Data;                                       // +0x00
    unsigned long Count;                           // +0x04
};
#endif
