// Behaviour test for 0x00C2E0A0 CSubEventName::CSubEventName -- the string is copied once by CString's copy constructor; the row's own source is compiled in
#include "../src/compiled/00/c2/CSubEventName_CSubEventName_00c2e0a0.cpp"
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
    char text[] = "WALK_SUB1"; double from = 0, to = 0; CString* s = reinterpret_cast<CString*>(&from); s->m_pchData = text;
    CSubEventName* n = new (&to) CSubEventName(*s);
    if ((void*)n != &to || g_copies != 1 || g_copied != s || n->m_pchData != text || g_ends != 0) { std::printf("00c2e0a0_TEST FAIL\n"); return 1; }
    std::printf("00c2e0a0_TEST PASS\n");
    return 0;
}
