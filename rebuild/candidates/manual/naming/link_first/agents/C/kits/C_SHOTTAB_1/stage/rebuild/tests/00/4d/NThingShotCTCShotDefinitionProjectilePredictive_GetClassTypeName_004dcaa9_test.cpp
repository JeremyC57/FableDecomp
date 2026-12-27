// Behaviour test for 0x004DCAA9 NThingShot::CTCShotDefinitionProjectilePredictive::GetClassTypeName: links the row's object, which holds StatGetClassTypeName too, and supplies the constructor
// CCharString(const char*, long). It is called once, with the class name and the default length -1, straight on the caller's hidden return slot.
#include <stdio.h>
#include <string.h>

static int g_calls = 0;
static long g_length = 0;
static const void* g_slot = 0;

class CCharString
{
public:
    const char* m_text;
    CCharString(const char* text, long length);             // user constructor: returned through a hidden slot, as in the row
};

namespace NThingShot {
class CTCShotDefinitionProjectilePredictive
{
public:
    virtual CCharString GetClassTypeName() const;           // definition linked from the row object
};
}

CCharString::CCharString(const char* text, long length)
{
    ++g_calls;
    g_length = length;
    g_slot = this;
    m_text = text;
}

int main(void)
{
    NThingShot::CTCShotDefinitionProjectilePredictive tc;
    const NThingShot::CTCShotDefinitionProjectilePredictive& ref = tc;
    CCharString r = ref.GetClassTypeName();
    if (g_calls != 1 || g_length != -1 || r.m_text == 0 || strcmp(r.m_text, "CTCShotDefinitionProjectilePredictive") != 0 || g_slot != (const void*)&r) {
        printf("FAIL_004dcaa9 calls=%d text=%s\n", g_calls, r.m_text ? r.m_text : "(null)");
        return 1;
    }
    printf("PASS_004dcaa9\n");
    return 0;
}
