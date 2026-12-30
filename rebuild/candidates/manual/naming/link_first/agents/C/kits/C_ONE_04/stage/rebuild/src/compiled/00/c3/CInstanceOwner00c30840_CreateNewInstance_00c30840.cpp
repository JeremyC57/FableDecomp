// CLoadLog::AddError() -- a new message marked as an error, added to the log's list; the log is no longer valid. The caller streams the text into the string.
// Leaf: ?AddError@CLoadLog@@QAEAAVCString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C30840, length 92 bytes.
// The error twin of CLoadLog::AddMessage 0x00C307E0. Callees: operator new 0x00BFEA1A, virtual slot 9 (Add) of the list at +0x00.
// Globals: _afxPchNil 0x0139C900, g_nextMessageSerial 0x0143BB44 (both inside the expanded constructor of the message).
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE
#include "libpk/CLoadLog.h"

CString& CLoadLog::AddError()
{
    CLoadMessage* message = new CLoadMessage(true);
    m_messages.Add(message);
    Valid = false;
    return message->Text;
}
