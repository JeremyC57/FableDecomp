// Behaviour test of 0x00C53D50: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
struct _CVECTOR { float x, y, z; };
class CSalSwReverb {
public:
    unsigned char m_raw[0x824];
private:
    void SetReflectionsPan(const _CVECTOR* pvPan);
    friend int main();
};
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
int main()
{
    static CSalSwReverb r;
    memset(r.m_raw, 0, sizeof(r.m_raw));
    _CVECTOR* params = (_CVECTOR*)&r.m_raw[0x224]; _CVECTOR* reverb = (_CVECTOR*)&r.m_raw[0x2dc]; unsigned int* flags = (unsigned int*)&r.m_raw[0x290];
    *flags = 1;
    _CVECTOR v = { 0.0f, 0.0f, 0.0f };
    reverb->x = 7.0f;
    r.SetReflectionsPan(&v);
    CHECK(*flags == 1 && reverb->x == 7.0f);                                    // no change: nothing is written
    for (int axis = 0; axis < 3; ++axis) {
        (&v.x)[axis] = 2.0f + axis;
        *flags = 1;
        r.SetReflectionsPan(&v);
        CHECK(*flags == (1 | 0x800) && memcmp(params, &v, 12) == 0 && memcmp(reverb, &v, 12) == 0);
    }
    for (int i = 0; i < 0x824; ++i) CHECK(r.m_raw[i] == 0 || (i >= 0x224 && i < 0x230) || (i >= 0x2dc && i < 0x2e8) || (i >= 0x290 && i < 0x294));
    if (g_fail) return 1;
    printf("00c53d50_TEST PASS\n");
    return 0;
}
