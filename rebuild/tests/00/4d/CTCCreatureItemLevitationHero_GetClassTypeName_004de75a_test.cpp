// Behaviour test for 0x004DE75A CTCCreatureItemLevitationHero::GetClassTypeName, linked with the row's object, which also holds the inline CTCCreatureItemLevitationHero::StatGetClassTypeName.
// The test supplies the string constructor 0x0099EBF0 and asserts that it runs once, on the caller's own hidden return slot, with the class name and length -1, and that
// the row hands back that slot. The object under test is raw storage: the row reads nothing of it.
#include <stdio.h>
#include <string.h>

static int g_calls = 0;
static const void* g_slot = 0;
static const char* g_text = 0;
static long g_length = 0;

class CCharString
{
public:
    void* PStringData;
    CCharString(const char* text, long length);
};
CCharString::CCharString(const char* text, long length) { PStringData = this; g_slot = this; g_text = text; g_length = length; ++g_calls; }

class CTCCreatureItemLevitationHero
{
public:
    virtual CCharString GetClassTypeName() const;           // definition linked from the row object
};

int main(void)
{
    static unsigned long storage[4];
    const CTCCreatureItemLevitationHero& tc = *(const CTCCreatureItemLevitationHero*)storage;
    CCharString r = tc.CTCCreatureItemLevitationHero::GetClassTypeName();
    if (g_calls != 1 || g_text == 0 || strcmp(g_text, "CTCCreatureItemLevitationHero") != 0 || g_length != -1 || g_slot != (const void*)&r || r.PStringData != (void*)&r) {
        printf("FAIL_004de75a calls=%d text=%s\n", g_calls, g_text ? g_text : "(null)");
        return 1;
    }
    printf("PASS_004de75a\n");
    return 0;
}
