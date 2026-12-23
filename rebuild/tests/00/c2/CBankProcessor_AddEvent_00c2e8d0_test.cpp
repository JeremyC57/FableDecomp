// Behaviour test for 0x00C2E8D0 CBankProcessor::AddEvent -- every event gets its trigger, except sub-events when they are decoded (AddSubEvent handles those); the row's own source is compiled in
#include "../src/compiled/00/c2/CBankProcessor_AddEvent_00c2e8d0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
// The string: every object owns its text, and the live ones are counted.
static int g_live = 0;
static char* Copy(const char* text) { ++g_live; return std::strcpy((char*)std::malloc(std::strlen(text) + 1), text); }
CString::CString(const CString& other) : m_pchData(Copy(other.m_pchData)) { }
CString::~CString() { std::free(m_pchData); --g_live; }
const CString& CString::operator=(const CString& other) { std::free(m_pchData); --g_live; m_pchData = Copy(other.m_pchData); return *this; }
void CString::SetAt(int nIndex, char ch) { m_pchData[nIndex] = ch; }
int __stdcall CString::SafeStrlen(const char* text) { return text ? (int)std::strlen(text) : 0; }
CEventRecord::CEventRecord(const CEventRecord& other) : m_name(other.m_name), m_pValues(other.m_pValues), m_valueCount(other.m_valueCount) { }
CEventRecord::~CEventRecord() { }
static char g_names[4][32]; static bool g_sub[4]; static unsigned long* g_values[4]; static unsigned long g_valueCounts[4]; static int g_triggers = 0; static CBankProcessor* g_self = 0;
void CBankProcessor::AddEventTrigger(const CEventRecord& record, bool subEvent)
{ g_self = this; std::strcpy(g_names[g_triggers & 3], record.m_name.m_pchData); g_values[g_triggers & 3] = record.m_pValues; g_valueCounts[g_triggers & 3] = record.m_valueCount; g_sub[g_triggers++ & 3] = subEvent; }
static unsigned long g_numbers[2] = { 5, 6 };
struct SRecord {                                             // storage for one record with the given name
    double raw[2]; char text[32];
    SRecord(const char* name) { std::strcpy(text, name); Get().m_name.m_pchData = text; Get().m_pValues = g_numbers; Get().m_valueCount = 2; }
    CEventRecord& Get() { return *reinterpret_cast<CEventRecord*>(raw); }
};
static double g_store[sizeof(CBankProcessor) / 8 + 1];
int main()
{
    bool ok = true;
    CBankProcessor& p = *reinterpret_cast<CBankProcessor*>(g_store);
    SRecord plain("FOOTSTEP"), sub("FOOTSTEP_SUB1"), shortName("_SUB");
    p.AddEvent(sub.Get());                                 // sub-events are not decoded: registered as it is
    if (g_triggers != 1 || std::strcmp(g_names[0], "FOOTSTEP_SUB1") != 0 || g_sub[0] || g_values[0] != g_numbers || g_valueCounts[0] != 2 || g_self != &p) ok = false;
    p.m_bAllowSubEventDecoding = true;
    p.AddEvent(sub.Get());                                 // now skipped (AddSubEvent handles it)
    p.AddEvent(plain.Get());
    p.AddEvent(shortName.Get());                           // too short to carry the suffix
    if (g_triggers != 3 || std::strcmp(g_names[1], "FOOTSTEP") != 0 || std::strcmp(g_names[2], "_SUB") != 0 || g_sub[1] || g_sub[2]) ok = false;
    if (g_live != 0 || std::strcmp(sub.text, "FOOTSTEP_SUB1") != 0) ok = false;       // every name copy is destroyed, the record is untouched
    if ((char*)&p.m_bAllowSubEventDecoding - (char*)&p != 0x76) ok = false;
    if (!ok) { std::printf("00c2e8d0_TEST FAIL\n"); return 1; }
    std::printf("00c2e8d0_TEST PASS\n");
    return 0;
}
