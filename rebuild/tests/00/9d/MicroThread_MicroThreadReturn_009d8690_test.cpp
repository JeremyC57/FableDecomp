// Behaviour test for 0x009D8690 MicroThread::MicroThreadReturn: marks the active thread dead, then keeps sleeping (the stub sleep
// escapes the endless loop with longjmp after three calls).
#include <cstdio>
#include <setjmp.h>
namespace MicroThread
{
    class MicroThreadInfo
    {
    public:
        virtual void MarkAsDead() { Dead = true; }
        virtual ~MicroThreadInfo() {}
        bool Dead;
    };
    class MicroThreadDetails : public MicroThreadInfo { };
    static MicroThreadDetails* PActiveScript;
    static jmp_buf Escape;
    static int Sleeps;
    void __fastcall MicroThreadSleep()
    {
        if (++Sleeps == 3)
            longjmp(Escape, 1);
    }
    void __fastcall MicroThreadReturn()
    {
        PActiveScript->MarkAsDead();
        for (;;)
            MicroThreadSleep();
    }
}
int main()
{
    using namespace MicroThread;
    MicroThreadDetails t;
    t.Dead = false;
    PActiveScript = &t;
    if (setjmp(Escape) == 0)
    {
        MicroThreadReturn();
        std::printf("009d8690_TEST FAIL\n");
        return 1;
    }
    if (!t.Dead || Sleeps != 3) { std::printf("009d8690_TEST FAIL\n"); return 1; }
    std::printf("009d8690_TEST PASS\n");
    return 0;
}