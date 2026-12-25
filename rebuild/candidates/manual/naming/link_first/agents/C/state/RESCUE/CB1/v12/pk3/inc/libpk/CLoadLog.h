#ifndef FABLE_LIBPK_CLOADLOG_H
#define FABLE_LIBPK_CLOADLOG_H
// The log of a bank's load chain (constructor 0x00C308F0, destructor 0x00C30940). Its list is a member: neither function stores a table of the log.
// Descriptive names (libpk has no PDB or RTTI). libpk/CScriptHost.h has the class with the list as its base; a file includes one of the two.
#include "libpk/CLoadMessageList.h"
class CLoadLog {                                         // 0x34 bytes; its list is a member: neither the constructor nor the destructor stores a table of the log
public:
 CLoadLog();                                              // 0x00C308F0
 ~CLoadLog();                                             // 0x00C30940
 CString& AddError();
#ifdef FABLE_RETAIL_CLOADLOG_MESSAGE_PASS23
 CString& AddMessage(); // NativeC307E0 non-error message; same actual record/list family.
#endif
 bool IsOk()const;
#ifdef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
 void SetSourceName(const char*); // Native direct C308A0 binding.
#endif
 CLoadMessageList m_messages;                             // +0x00
 bool Valid;                                              // +0x30
};
#endif // FABLE_LIBPK_CLOADLOG_H
