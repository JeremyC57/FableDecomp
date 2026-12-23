#ifndef FABLE_LIBPK_CSUBEVENTNAME_H
#define FABLE_LIBPK_CSUBEVENTNAME_H
// CSubEventName -- the name of a bank event that may end in "_SUB" and one more character (a sub-event): a CString with two methods, 4 bytes.
// The class name and both method names are descriptive: libpk has no PDB, and no string of Fable.exe gives them. "SubEvent" is Lionhead's word
// (LHA::CLoadBankOptions::AllowSubEventDecoding, LHA::CEventTriggers::GetSubEventCount; Ego_r.pdb and FableWin.pdb).
// Why it is a class of its own: the unwinding code of its two users (0x01213C2C, 0x01213C3E) destroys it through 0x00C2EBA0, a jump to ~CString, while the
// users call ~CString 0x00C0BA40 directly, so its destructor is inline; unwinding code of a plain CString jumps to 0x00C0BA40 (0x01214E30).
// That it derives from CString is not proven: a class with one CString member gives the same bytes.
// The includer selects CString's members first: FABLE_RETAIL_CSTRING_BUILDERS (copy constructor, destructor).
#include "engine/CString.h"
class CSubEventName : public CString {
public:
    CSubEventName(const CString& name) : CString(name) { }   // 0x00C2E0A0
    ~CSubEventName() { }                                     // 0x00C2EBA0
    bool IsSubEvent() const;                                 // 0x00C2ECD0
    void RemoveSuffix();                                     // 0x00C2ED20
};
#endif // FABLE_LIBPK_CSUBEVENTNAME_H
