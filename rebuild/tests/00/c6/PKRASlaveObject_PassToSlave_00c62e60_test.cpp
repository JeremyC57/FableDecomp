// Behaviour test for 0x00C62E60 PKRASlaveCallback::ReplyToUser, with the row's own source: the result goes to slot 1 of the slave that
// comes as `message`, with flags 0; the object 0x0139CA38 answers through its class table; a null slave is reported and then breaks.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/c6/PKRASlaveObject_PassToSlave_00c62e60.cpp"

static char g_nil[1] = { 0 };
char* _afxPchNil = g_nil;
static char g_text[256];
static int g_reports = 0, g_breaks = 0, g_released = 0;
static void __fastcall Report(const char* text) { ++g_reports; if (strcmp(text, ".\\PKRASlaveObject.cpp(28) : Null slave object\n") != 0) g_reports += 100; }
void (__fastcall* g_pfnErrorReport)(const char* text) = Report;
CString& __fastcall CString::operator<<(const char* text)
{
    if (m_pchData == _afxPchNil) { g_text[0] = 0; m_pchData = g_text; }
    strcat(m_pchData, text);
    return *this;
}
CString& __fastcall CString::operator<<(long value) { sprintf(m_pchData + strlen(m_pchData), "%ld", value); return *this; }
CString::~CString() { ++g_released; }
struct NullSlave {};
CDebugBreak::CDebugBreak() { ++g_breaks; throw NullSlave(); }        // retail stops here; the test leaves before the call through the null slave
PKRASlaveObject::PKRASlaveObject(void* owner) : m_pOwner((PKRACMasterObject*)owner) {}
PKRASlaveObject::~PKRASlaveObject() {}
void PKRASlaveObject::OnComplete(bool, long) {}

class CSlave : public PKRASlaveObject {
public:
    CSlave() : PKRASlaveObject(0), m_calls(0), m_success(false), m_flags(7) {}
    virtual void OnComplete(bool success, long flags) { ++m_calls; m_success = success; m_flags = flags; }
    int m_calls; bool m_success; long m_flags;
};

int main()
{
    CSlave slave, other;
    PKRASlaveObject* message = &slave;
    PKRASlaveCallback* callback = &g_RASlaveCallback;
    bool ok = sizeof(PKRASlaveCallback) == 4;
    callback->ReplyToUser(true, message);
    ok = ok && slave.m_calls == 1 && slave.m_success && slave.m_flags == 0;
    callback->ReplyToUser(false, message);
    ok = ok && slave.m_calls == 2 && !slave.m_success && slave.m_flags == 0;
    ok = ok && other.m_calls == 0 && g_reports == 0 && g_breaks == 0 && g_released == 0;
    bool left = false;
    try { callback->ReplyToUser(true, 0); } catch (NullSlave&) { left = true; }
    ok = ok && left && g_reports == 1 && g_breaks == 1 && g_released == 1 && slave.m_calls == 2;
    printf(ok ? "00c62e60_TEST PASS\n" : "00c62e60_TEST FAIL\n");
    return ok ? 0 : 1;
}
