#include <cstdio>
// Behaviour of CAIStateGroup_MinionReactToNoise::Initialise (0x0091CC90): clear FoundNoiseMaker / InvestigatingNoise, seed FrameOfLastInteraction = -120,
// then forward all five arguments to the base Initialise (a model; the base records them).
struct Brain {}; struct Creature {}; struct Str {};
struct Base { int got; long pri; int sp; Base() : got(0), pri(0), sp(0) {} virtual ~Base() {}
    virtual void Initialise(Brain&, Creature&, long p, int s, const Str&) { got = 1; pri = p; sp = s; } };
struct Noise : Base { bool Investigating; bool Found; long FrameOfLast;
    virtual void Initialise(Brain& b, Creature& c, long p, int s, const Str& n) { Found = false; Investigating = false; FrameOfLast = -120; Base::Initialise(b, c, p, s, n); } };
int main()
{
    Noise s; s.Investigating = true; s.Found = true; s.FrameOfLast = 0; Brain b; Creature c; Str n;
    Base* p = &s; p->Initialise(b, c, 7, 3, n);
    if (s.Investigating || s.Found || s.FrameOfLast != -120 || !s.got || s.pri != 7 || s.sp != 3) { std::printf("BAD\n"); return 1; }
    std::printf("REACTINIT_OK\n"); return 0;
}
