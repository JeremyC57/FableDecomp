// Behaviour test for 0x00C2ECD0 CSubEventName::IsSubEvent -- names longer than five characters whose last five start with "_SUB"; the row's own source is compiled in
#include "../src/compiled/00/c2/global_IsSubAnimationName_00c2ecd0.cpp"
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
static int Check(const char* text) { double raw = 0; CString* s = reinterpret_cast<CString*>(&raw); s->m_pchData = (char*)text; return reinterpret_cast<CSubEventName*>(s)->IsSubEvent(); }
int main()
{
    if (Check("WALK_SUB1") != 1 || Check("A_SUB2") != 1 || Check("A_SUBx") != 1) { std::printf("00c2ecd0_TEST FAIL\n"); return 1; }
    if (Check("_SUB1") != 0 || Check("WALK_SUB") != 0 || Check("WALKING") != 0 || Check("") != 0 || Check("_SUB1WALK") != 0) { std::printf("00c2ecd0_TEST FAIL\n"); return 1; }
    if (g_copies || g_ends || sizeof(CSubEventName) != 4) { std::printf("00c2ecd0_TEST FAIL\n"); return 1; }
    std::printf("00c2ecd0_TEST PASS\n");
    return 0;
}
