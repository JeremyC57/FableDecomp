// Behaviour test for 0x00A62110 CShaderDataBank::Close: the bank's own CloseShaders first, then the base bank's Close (qualified, direct).
#include <cstdio>
static int g_seq = 0;
class CBankFileStub { public: virtual ~CBankFileStub() {} virtual void Close() { g_seq = g_seq * 10 + 2; } };
class CShaderDataBank : public CBankFileStub {
public:
    virtual void Close() { CloseShaders(); CBankFileStub::Close(); }
private:
    void CloseShaders() { g_seq = g_seq * 10 + 1; }
};
int main()
{
    CShaderDataBank o;
    CBankFileStub* b = &o;
    b->Close();
    if (g_seq != 12) { std::printf("00a62110_TEST FAIL\n"); return 1; }
    std::printf("00a62110_TEST PASS\n");
    return 0;
}
