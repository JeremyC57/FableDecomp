// Behaviour test for 0x00CDEB40 CArcheryCompetitionSignpost::Alloc: runs the row's own function: every member, and every slot of the class table in the row's object.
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
    CEntityScriptBase* made = Make(); void** words = (void**)g_memory;
    CHECK((void*)made == g_memory && g_new == 1 && g_size == 0x1c && g_pointers == 1);
    CHECK(words[1] == &g_game && g_copies == 1 && g_copyFrom == g_thing && g_copyTo == words + 2 && !std::memcmp(words + 2, g_thing, 12));
    CHECK(words[5] == g_parent && words[6] == &g_data && words[7] == (void*)0xcccccccc);
    Call(made, 1); CHECK(g_mains == 1); Call(made, 2); CHECK(g_inits == 1); CHECK(Call(made, 3) == g_parent); Call(made, 4, 0); CHECK(g_persists == 1);
    Call(made, 5); CHECK(g_failCalls == 1); Call(made, 6); CHECK(g_interrupts == 1);
    g_noMemory = true; CHECK(Make() == 0 && g_pointers == 2 && g_copies == 1);          // no memory: a null pointer, no constructor
    std::printf(g_failed ? "00cdeb40_TEST FAIL\n" : "00cdeb40_TEST PASS\n");
    return g_failed;
}
