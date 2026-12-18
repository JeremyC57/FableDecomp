// Behaviour test for 0x00A635C0 CFontDataBank::Close: the bank's own CloseFonts first, then the base bank's Close (qualified, direct).
#include <cstdio>
static int g_seq = 0;
class CBankFileStub { public: virtual ~CBankFileStub() {} virtual void Close() { g_seq = g_seq * 10 + 2; } };
class CFontDataBank : public CBankFileStub {
public:
    virtual void Close() { CloseFonts(); CBankFileStub::Close(); }
private:
    void CloseFonts() { g_seq = g_seq * 10 + 1; }
};
int main()
{
    CFontDataBank o;
    CBankFileStub* b = &o;
    b->Close();
    if (g_seq != 12) { std::printf("00a635c0_TEST FAIL\n"); return 1; }
    std::printf("00a635c0_TEST PASS\n");
    return 0;
}
