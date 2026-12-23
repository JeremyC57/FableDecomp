// Behaviour test for 0x00C2ED20 CSubEventName::RemoveSuffix -- a name longer than five characters loses its last five; the row's own source is compiled in
#include "../src/compiled/00/c2/global_StripSubAnimationSuffix_00c2ed20.cpp"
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
static const char* Cut(char* text) { double raw = 0; CString* s = reinterpret_cast<CString*>(&raw); s->m_pchData = text; reinterpret_cast<CSubEventName*>(s)->RemoveSuffix(); return s->m_pchData; }
int main()
{
    char a[] = "WALK_SUB1", b[] = "_SUB1", c[] = "A_SUB1";
    if (std::strcmp(Cut(a), "WALK") != 0 || a[5] != 'S') { std::printf("00c2ed20_TEST FAIL\n"); return 1; }      // one character is written, nothing else
    if (std::strcmp(Cut(b), "_SUB1") != 0 || std::strcmp(Cut(c), "A") != 0) { std::printf("00c2ed20_TEST FAIL\n"); return 1; }
    std::printf("00c2ed20_TEST PASS\n");
    return 0;
}
