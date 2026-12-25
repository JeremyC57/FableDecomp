"""tests of C_SCRIPTSLOTS_1: the seven rows whose text changes run their own function from the row's object"""
import re,os
L='SDIR/lanes/CB3/'; W='SDIR/wt_gen/rebuild/include/engine/'
t=open(L+'phys/mktests.py').read(); i=t.index('def stubs('); exec(t[i:t.index('H=lambda',i)])
def w(r,x): open(L+'script1/tests/'+r+'.cpp','w').write(x)
def main(r,b,p=None): return 'int main()\n{\n'+b+f'    std::printf(g_failed ? "{r}_TEST FAIL\\n" : "{p or r+"_TEST PASS"}\\n");\n    return g_failed;\n}}\n'
INC='#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n#include <new>\n'
CH='''static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
'''
H=lambda r,s: f'// Behaviour test for 0x{r.upper()} {s}\n'
# ---- CArcheryCompetitionSignpost ----
SIG='''class CPersistContext; class CScriptDataBase; class CScriptBase; class CGameScriptInterfaceBase;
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
%s}
typedef NScript::CPersonalScript_GlobalThingsScript Script;
static unsigned char g_parent[0x60]; static long g_thing[3] = { 11, 22, 33 }; static int g_data = 0, g_game = 0;
static int g_new = 0, g_freed = 0; static unsigned int g_size = 0; static void* g_lastFreed = 0; static unsigned char g_memory[0x40]; static bool g_noMemory = false;
void* operator new(unsigned int size) { ++g_new; g_size = size; if (g_noMemory) return 0; std::memset(g_memory, 0xcc, sizeof(g_memory)); return g_memory; }
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
static CEntityScriptBase* Make() { *(void**)(g_parent + 0x40) = &g_game; return Script::CArcheryCompetitionSignpost::Alloc(*(Script*)g_parent, (CScriptDataBase*)&g_data, *(const CScriptThing*)g_thing).Data; }
typedef void* (__fastcall* Slot)(void* self, int, ...);
static void* Call(void* object, int slot, int argument) { return (*(void* (__fastcall***)(void*, int, int))object)[slot](object, 0, argument); }
static void* Call(void* object, int slot) { return (*(void* (__fastcall***)(void*, int))object)[slot](object, 0); }
'''
OP='void CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::OnPersist(CPersistContext&) { ++g_persists; }\n'
SIG=SIG.replace('typedef void* (__fastcall* Slot)(void* self, int, ...);\n','')
w('00cdeb40',H('00cdeb40','CArcheryCompetitionSignpost::Alloc: runs the row\'s own function: every member, and every slot of the class table in the row\'s object.')+INC+CH+SIG%OP+main('00cdeb40','''    CEntityScriptBase* made = Make(); void** words = (void**)g_memory;
    CHECK((void*)made == g_memory && g_new == 1 && g_size == 0x1c && g_pointers == 1);
    CHECK(words[1] == &g_game && g_copies == 1 && g_copyFrom == g_thing && g_copyTo == words + 2 && !std::memcmp(words + 2, g_thing, 12));
    CHECK(words[5] == g_parent && words[6] == &g_data && words[7] == (void*)0xcccccccc);
    Call(made, 1); CHECK(g_mains == 1); Call(made, 2); CHECK(g_inits == 1); CHECK(Call(made, 3) == g_parent); Call(made, 4, 0); CHECK(g_persists == 1);
    Call(made, 5); CHECK(g_failCalls == 1); Call(made, 6); CHECK(g_interrupts == 1);
    g_noMemory = true; CHECK(Make() == 0 && g_pointers == 2 && g_copies == 1);          // no memory: a null pointer, no constructor
'''))
w('00cdec30',H('00cdec30','CArcheryCompetitionSignpost::OnPersist: runs the row\'s own function through slot 4 of the class table: it does nothing.')+INC+CH+SIG%''+main('00cdec30','''    CEntityScriptBase* made = Make(); unsigned char before[sizeof(g_memory)]; std::memcpy(before, g_memory, sizeof(before));
    Call(made, 4, 0); Call(made, 4, (int)g_parent);
    CHECK(!std::memcmp(before, g_memory, sizeof(before)) && g_mains + g_inits + g_failCalls + g_interrupts + g_bases + g_freed == 0);
''','PASS_00cdec30'))
w('00cded90',H('00cded90','CArcheryCompetitionSignpost::`scalar deleting destructor\': runs the row\'s own function: ~CEntityScriptBase, then operator delete when bit 0 of the flags is set.')+INC+CH+SIG%OP+main('00cded90','''    void* made = Make();
    CHECK(Call(made, 0, 0) == made && g_bases == 1 && g_lastBase == made && g_freed == 0);
    made = Make(); CHECK(Call(made, 0, 1) == made && g_bases == 2 && g_freed == 1 && g_lastFreed == made);
    made = Make(); CHECK(Call(made, 0, 2) == made && g_bases == 3 && g_freed == 1);
''','CLandscapeBackgroundPatch_00cded90_TEST PASS'))
# ---- rows over the game interface ----
import subprocess
def cls(hdr,name,sw):
    """lines of the class after gcc's preprocessor (joined to one declaration a line)"""
    src=''.join(f'#define {x}\n' for x in sw)+f'#include "engine/CCountedPointer.h"\n#include "engine/{hdr}"\n'
    o=subprocess.run(['cpp','-P','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',L+'d1/stubinc_equiv','-I',W+'..','-'],input=src,capture_output=True,text=True).stdout
    b=o[re.search(r'class '+name+r' : [^;{]*\{',o).start():]; b=b[b.index('{')+1:b.index('\n};')]; b=re.sub(r'\{[^{}]*\}',';',re.sub(r'\{[^{}]*\}',';',b)); return [' '.join(x.split())+';' for x in re.sub(r'(public|protected|private):',';',b).split(';') if x.strip()]
FL=cls('CScriptThing.h','CScriptThing',['FABLE_RETAIL_NSCRIPT'])
TS=lambda skip: '\n'.join(l for l in stubs('CScriptThing',FL).split('\n') if not any('::'+x+'(' in l for x in skip))+'\n'
NS='#define FABLE_RETAIL_NSCRIPT\n#include "engine/C3DVector.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptThing.h"\n'
STR='''class CCharString { public: void* PStringData; CCharString(const char* text, long length = -1); ~CCharString(); };
static int g_strings = 0;
CCharString::CCharString(const char* text, long) : PStringData((void*)text) { ++g_strings; }
CCharString::~CCharString() { --g_strings; }
'''
GAME='''// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
static void ClearSlots() { for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; }
'''
CB='''CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
'''
w('00e0d6a0',H('00e0d6a0','CUndeadRisingZombieAttackerBoss::OnPredicateFail: runs the row\'s own function: one effect at the position of the entity, its handle and both strings destroyed.')+INC+NS+CH+STR+GAME+TS([])+'''static int g_handles = 0, g_effects = 0; static C3DVector g_pos;
CBaseClass::~CBaseClass() { ++g_handles; }
static int g_impl[2]; static void* g_result = 0;
static const C3DVector* __fastcall GetPos(void*, int) { return &g_pos; }
static void* __fastcall CreateEffect(void* self, int, void** result, const CCharString& name, const C3DVector& at, const CCharString& bone, float angle, int a, int b)
{
    ++g_effects; CHECK(self == g_game && !std::strcmp((const char*)name.PStringData, "ZOMBIE_BOSS1_DEATH") && !std::strcmp((const char*)bone.PStringData, ""));
    CHECK(&at == &g_pos && angle == 0.0f && (a & 0xff) == 0 && (b & 0xff) == 0 && g_strings == 2 && g_handles == g_effects - 1);
    result[0] = 0; result[1] = g_impl; result[2] = 0; g_result = result; return result;
}
namespace NScript { class CQ_UndeadRisingScript { public: class CUndeadRisingZombieAttackerBoss { friend struct Access; virtual void OnPredicateFail(); }; };
struct Access { static void Run(void* boss) { ((CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss*)boss)->CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss::OnPredicateFail(); } }; }
'''.replace('friend struct Access; ','friend struct NScript::Access; ').replace('namespace NScript { class CQ_U','namespace NScript { struct Access; class CQ_U')+main('00e0d6a0','''    ClearSlots(); g_slots[100] = (void*)CreateEffect; static void* me[79]; me[6] = (void*)GetPos;
    void* boss[5] = { 0, g_game, me, 0, 0 };
    NScript::Access::Run(boss);
    CHECK(g_effects == 1 && g_strings == 0 && g_handles == 1);
    NScript::Access::Run(boss);
    CHECK(g_effects == 2 || g_failed);
''').replace('g_handles == 0);\n    result','g_handles == g_effects - 1);\n    result').replace('    CHECK(g_effects == 2 || g_failed);','    CHECK(g_effects == 2 && g_strings == 0 && g_handles == 2);'))
RES='''static int g_objects = 0;
CBaseObject::CBaseObject() { ++g_objects; }
CBaseObject::~CBaseObject() { --g_objects; }
void CBaseObject::Validate() const STUB
'''
ENT='''// the entity's own part of the engine
static int g_frame = 0, g_stopAt = 1000, g_predicates = 0; static void* g_entity[8];
bool CEntityScriptBase::IsActiveThreadTerminating() const { CHECK((void*)this == g_entity); return g_frame >= g_stopAt; }
'''
exec(open(L+'script1/mktests2.py').read())
