// Behaviour test for CCreatureAction_WaspQueenDie::Clone() const @ 0x008C5E90: a new object, the base copied through its copy
// constructor once, the own member copied, the source untouched; the result carries the derived vftable.
#include <cstdio>
static int g_copies = 0;
class CCreatureActionBase { public: virtual ~CCreatureActionBase() {} virtual CCreatureActionBase* Clone() const = 0; };
class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char body[0x100]; CCombatActionBase() {} CCombatActionBase(const CCombatActionBase& o) { ++g_copies; body[0] = o.body[0]; } };
class CCreatureAction_WaspQueenDie : public CCombatActionBase { public:
    CCreatureAction_WaspQueenDie(long n) : LoopNum(n) {}
    virtual CCreatureActionBase* Clone() const;
    long Loop() const { return LoopNum; }
protected:
    long LoopNum;
};
CCreatureActionBase* CCreatureAction_WaspQueenDie::Clone() const
{
    return new CCreatureAction_WaspQueenDie(*this);
}
int main()
{
    CCreatureAction_WaspQueenDie a(3); a.body[0] = 9;
    CCreatureActionBase* b = a.Clone();
    CCreatureAction_WaspQueenDie* c = static_cast<CCreatureAction_WaspQueenDie*>(b);
    if (!c || c == &a || *(void**)c != *(void**)&a || g_copies != 1 || c->body[0] != 9 || c->Loop() != 3 || a.Loop() != 3) { std::printf("008c5e90_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("008c5e90_TEST PASS\n");
    return 0;
}
