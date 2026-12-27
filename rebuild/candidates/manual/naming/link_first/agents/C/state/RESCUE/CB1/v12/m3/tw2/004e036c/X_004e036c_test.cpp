// Behaviour test for 0x004E036C CTCSingleUserActionPoints::GetClassTypeName, linked with the row's object, which also holds the inline CTCSingleUserActionPoints::StatGetClassTypeName.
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

class CTCSingleUserActionPoints
{
public:
    virtual CCharString GetClassTypeName() const;           // definition linked from the row object
};

int main(void)
{
    static unsigned long storage[4];
    const CTCSingleUserActionPoints& tc = *(const CTCSingleUserActionPoints*)storage;
    CCharString r = tc.CTCSingleUserActionPoints::GetClassTypeName();
    if (g_calls != 1 || g_text == 0 || strcmp(g_text, "CTCSingleUserActionPoints") != 0 || g_length != -1 || g_slot != (const void*)&r || r.PStringData != (void*)&r) {
        printf("FAIL_004e036c calls=%d text=%s\n", g_calls, g_text ? g_text : "(null)");
        return 1;
    }
    printf("PASS_004e036c\n");
    return 0;
}
