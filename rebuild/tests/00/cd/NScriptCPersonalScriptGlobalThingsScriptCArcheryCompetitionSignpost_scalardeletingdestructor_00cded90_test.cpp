// Behaviour test for 0x00CDED90 CArcheryCompetitionSignpost::`scalar deleting destructor': runs the row's own function: ~CEntityScriptBase, then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
class CPersistContext; class CScriptDataBase; class CScriptBase; class CGameScriptInterfaceBase;
class CScriptThing { public: CScriptThing(const CScriptThing&); void* words[3]; };
static int g_copies = 0; static const void* g_copyFrom = 0; static void* g_copyTo = 0;
CScriptThing::CScriptThing(const CScriptThing& other) { ++g_copies; g_copyFrom = &other; g_copyTo = this; std::memcpy(words, other.words, 12); }
static int g_bases = 0; static void* g_lastBase = 0;
class CEntityScriptBase { public:                         // the constructor of the row's own copy stores the class tables
    virtual ~CEntityScriptBase(); virtual void Main() = 0; virtual void Init(); virtual CScriptBase* GetParentScript() const = 0;
    virtual void OnPersist(CPersistContext&); virtual void OnPredicateFail(); virtual void OnInterrupted();
    CGameScriptInterfaceBase* Game; CScriptThing Me;
};
CEntityScriptBase::~CEntityScriptBase() { ++g_bases; g_lastBase = this; }
void CEntityScriptBase::Init() STUB
void CEntityScriptBase::OnPersist(CPersistContext&) STUB
static int g_failCalls = 0, g_interrupts = 0, g_mains = 0, g_inits = 0, g_persists = 0;
void CEntityScriptBase::OnPredicateFail() { ++g_failCalls; }
void CEntityScriptBase::OnInterrupted() { ++g_interrupts; }
template <class T> class CCountedPointer { public: CCountedPointer(T* data); T* Data; void* Info; };
static int g_pointers = 0;
CCountedPointer<CEntityScriptBase>::CCountedPointer(CEntityScriptBase* data) : Data(data), Info(0) { ++g_pointers; }
namespace NScript {
class CPersonalScript_GlobalThingsScript { public:
    class CArcheryCompetitionSignpost : public CEntityScriptBase { public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me);
        virtual CScriptBase* GetParentScript() const;
        void* ParentClass; void* PMasterData;
    private:
        virtual void Main(); virtual void Init(); virtual void OnPersist(CPersistContext& context);
    };
};
CScriptBase* CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::GetParentScript() const { return (CScriptBase*)ParentClass; }
void CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::Main() { ++g_mains; }
void CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::Init() { ++g_inits; }
void CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::OnPersist(CPersistContext&) { ++g_persists; }
}
typedef NScript::CPersonalScript_GlobalThingsScript Script;
static unsigned char g_parent[0x60]; static long g_thing[3] = { 11, 22, 33 }; static int g_data = 0, g_game = 0;
static int g_new = 0, g_freed = 0; static unsigned int g_size = 0; static void* g_lastFreed = 0; static unsigned char g_memory[0x40]; static bool g_noMemory = false;
void* operator new(unsigned int size) { ++g_new; g_size = size; if (g_noMemory) return 0; std::memset(g_memory, 0xcc, sizeof(g_memory)); return g_memory; }
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
static CEntityScriptBase* Make() { *(void**)(g_parent + 0x40) = &g_game; return Script::CArcheryCompetitionSignpost::Alloc(*(Script*)g_parent, (CScriptDataBase*)&g_data, *(const CScriptThing*)g_thing).Data; }
static void* Call(void* object, int slot, int argument) { return (*(void* (__fastcall***)(void*, int, int))object)[slot](object, 0, argument); }
static void* Call(void* object, int slot) { return (*(void* (__fastcall***)(void*, int))object)[slot](object, 0); }
int main()
{
    void* made = Make();
    CHECK(Call(made, 0, 0) == made && g_bases == 1 && g_lastBase == made && g_freed == 0);
    made = Make(); CHECK(Call(made, 0, 1) == made && g_bases == 2 && g_freed == 1 && g_lastFreed == made);
    made = Make(); CHECK(Call(made, 0, 2) == made && g_bases == 3 && g_freed == 1);
    std::printf(g_failed ? "00cded90_TEST FAIL\n" : "CLandscapeBackgroundPatch_00cded90_TEST PASS\n");
    return g_failed;
}
