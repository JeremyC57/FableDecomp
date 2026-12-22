// PKCAutoDelete.h -- libpk's owner of one heap object. Identity (descriptive; libpk has no PDB or RTTI): the trace strings of its checked
// accessors name "d:\dev\audio\ver_fable_1.5_b\libpk\PKCAutoDelete.h" lines 32 and 42, and libpk names classes after their files. One
// instance per T: GetChecked 0x00C17740 and Release 0x00C17850 are the CBankData instances (callers 0x00C17400 and 0x00C17940).
// The two accessors are defined after the class and not declared inline: VC7.1 then emits them as pick-any COMDATs, calls them out of line
// as retail does, and still sees that they leave Object alone (retail keeps the owned pointer in a register across GetChecked).
// Needs engine/CString.h with FABLE_RETAIL_CSTRING_BUILDERS, _ALLOCCOPY and _DEFAULT_CTOR.
#ifndef FABLE_LIBPK_PKCAUTODELETE_H
#define FABLE_LIBPK_PKCAUTODELETE_H
#include "engine/CString.h"
template <class T> class PKCAutoDelete {
public:
    explicit PKCAutoDelete(T* object) : Object(object) { }
    ~PKCAutoDelete() { if (Object) { delete Object; Object = 0; } }
    T* GetChecked();
    T* Release();
    T* operator->() const { return Object; }                    // unchecked: 0x00C2F7D0 / 0x00C2FA20 / 0x00C2FC70 read the pointer in place
    bool IsNull() const { return Object == 0; }
private:
    T* Object;                                                  // +0x00
};
template <class T> T* PKCAutoDelete<T>::GetChecked()
{
    if (Object == 0) {
        {
            CString s;
            s << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDelete.h" << "(" << 32L << ") : " << "Should have checked first..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    return Object;
}
template <class T> T* PKCAutoDelete<T>::Release()
{
    if (Object == 0) {
        {
            CString s;
            s << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDelete.h" << "(" << 42L << ") : " << "Shouls have checked first..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    T* object = Object;
    Object = 0;
    return object;
}
#endif
