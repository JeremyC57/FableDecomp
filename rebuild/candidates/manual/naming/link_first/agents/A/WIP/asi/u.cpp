#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CBaseClass { public: CBaseClass(); virtual ~CBaseClass(); };
class CBase2 { public: CBase2(); virtual ~CBase2(); private: CBase2(const CBase2&); };
class Bank;
class Info : public CBaseClass { public:
#if A_IN
    Info(const Bank* b, long i, float t) : I(i), B(b), T(t) { }
#else
    Info(const Bank* b, long i, float t);
#endif
    long I; const Bank* B; float T; };
class Emitter : public CBaseClass { public:
#if B_IN == 1
    Emitter() { }
#elif B_IN == 0
    Emitter();
#endif
#if D_VIRT
    virtual ~Emitter() { }
#endif
    virtual void MovePos(int) = 0; virtual void SetPos(int) = 0; virtual bool Up() const = 0; virtual void Get(const Bank&, long, std::vector<Info>&) const = 0; virtual void Play(const Bank*, long, float) = 0; };
class LH : public Emitter { public:
    class Snd : public CBase2 { public:
#if C_IN
        Snd(const Bank* b, long i, float t, long h, bool l) : I(i), B(b), T(t), H(h), L(l) { }
#else
        Snd(const Bank* b, long i, float t, long h, bool l);
#endif
        long I; const Bank* B; float T; long H; bool L; };
    LH(int); LH(); virtual ~LH(); virtual void MovePos(int); virtual void SetPos(int); virtual bool Up() const; virtual void Get(const Bank&, long, std::vector<Info>&) const; virtual void Play(const Bank*, long, float);
    std::list<Snd*> L; int P; };
#if !A_IN
Info::Info(const Bank* b, long i, float t) : I(i), B(b), T(t) { }
#endif
#if !C_IN
LH::Snd::Snd(const Bank* b, long i, float t, long h, bool l) : I(i), B(b), T(t), H(h), L(l) { }
#endif
#if B_IN == 0
Emitter::Emitter() { }
#endif
#if F
LH::LH(int p) : P(p) { }
LH::LH() : P(0) { }
LH::~LH() { P = 1; }
#endif
void LH::MovePos(int d) { SetPos(P + d); }
bool LH::Up() const { return P != 0; }
void LH::SetPos(int p) { P = p; }
void LH::Play(const Bank* b, long i, float t) { L.push_back(new Snd(b, i, t, 3, true)); }
#if !F
LH::~LH() { P = 1; }
LH::LH(int p) : P(p) { }
LH::LH() : P(0) { }
#endif
void LH::Get(const Bank& b, long i, std::vector<Info>& v) const { for (std::list<Snd*>::const_iterator it = L.begin(); it != L.end(); ++it) if ((*it)->I == i && (*it)->B == &b) v.push_back(Info((*it)->B, (*it)->I, (*it)->T)); }
