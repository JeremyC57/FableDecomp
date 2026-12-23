// Behaviour test for 0x00C2EBA0 CSubEventName::~CSubEventName -- the string's destructor runs once on the same object, and nothing else; the row's own source is compiled in
#include "../src/compiled/00/c2/CCharStringData_Release_00c2eba0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
static int g_copies = 0, g_ends = 0; static const CString* g_copied = 0; static void* g_ended = 0;
CString::CString(const CString& other) : m_pchData(other.m_pchData) { ++g_copies; g_copied = &other; }
CString::~CString() { ++g_ends; g_ended = this; }
const CString& CString::operator=(const CString& other) { m_pchData = other.m_pchData; return *this; }
void CString::SetAt(int nIndex, char ch) { m_pchData[nIndex] = ch; }
int __stdcall CString::SafeStrlen(const char* text) { return text ? (int)std::strlen(text) : 0; }
CEventRecord::CEventRecord(const CEventRecord& other) : m_name(other.m_name), m_pValues(other.m_pValues), m_valueCount(other.m_valueCount) { }
CEventRecord::~CEventRecord() { }
void CBankProcessor::AddEventTrigger(const CEventRecord&, bool) { }
int main()
{
    char text[] = "WALK"; double raw = 0; CString* s = reinterpret_cast<CString*>(&raw); s->m_pchData = text;
    reinterpret_cast<CSubEventName*>(s)->~CSubEventName();
    if (g_ends != 1 || g_ended != &raw || g_copies != 0 || std::strcmp(text, "WALK") != 0) { std::printf("00c2eba0_TEST FAIL\n"); return 1; }
    std::printf("PASS_00c2eba0\n");
    return 0;
}
