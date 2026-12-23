// CFader::SetTailWaitTime stores the time at +0x40 and nothing else.
#include "../src/compiled/00/c2/CFader_SetMaxRate_00c25e80.cpp"
#include <cstdio>
#include <cstring>
void CFader::SetValue(float, float) { }                 // 0x00C25FF0, only the constructor of the same file calls it
CFader::~CFader() { }                                   // 0x00C25E90, for the locals below
#define CHECK(x) if (!(x)) { std::printf("00c25e80_TEST FAIL: %s\n", #x); return 1; }
int main()
{
    CFader f(1.0f), g(1.0f); std::memset(&f, 0, sizeof(f)); std::memcpy(&g, &f, sizeof(f));
    f.SetTailWaitTime(125.0f);
    CHECK(f.m_tailWaitTime == 125.0f && *reinterpret_cast<float*>(reinterpret_cast<char*>(&f) + 0x40) == 125.0f);
    f.m_tailWaitTime = 0.0f; CHECK(std::memcmp(&f, &g, sizeof(f)) == 0);
    std::printf("00c25e80_TEST PASS\n");
    return 0;
}
