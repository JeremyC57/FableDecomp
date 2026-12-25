// Behaviour test for 0x00784CE0 CTCCreatureGroupBoastingCrowd::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the calls that the function makes, in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; class CThingAICreature; enum ETCInterfaceType;
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E
struct CThingGraphic_0x70 {
    unsigned char _pad[0x41];
    unsigned char m_flags;                         // +0x41 (bit 1: already frame-updating)
};
class CThing { public:
    unsigned char       _pad[0x70];
    CThingGraphic_0x70* m_pState;                  // +0x70
    void SetForceFrameUpdate(bool force);          // 0x004C7C60
};
struct SMemberNode {                               // 0x30 bytes: rb links, key (8), CGroupMemberData (20)
    unsigned char m_color;                         // +0x00 (0 = red)
    SMemberNode*  m_pParent;                       // +0x04
    SMemberNode*  m_pLeft;                         // +0x08
    SMemberNode*  m_pRight;                        // +0x0c
    unsigned char m_value[0x20];                   // +0x10
};
struct CMemberTreeBase {
    SMemberNode* m_pHeader;
    FABLE_FORCEINLINE CMemberTreeBase() : m_pHeader(0)
    {
        m_pHeader = (SMemberNode*)malloc(sizeof(SMemberNode));
    }
};
struct CMemberTree : CMemberTreeBase {             // map<unsigned __int64, CGroupMemberData> (12 bytes in retail)
    unsigned long m_nodeCount;
    unsigned char m_compare;                       // empty std::less
    FABLE_FORCEINLINE CMemberTree() : m_nodeCount(0)
    {
        m_pHeader->m_color = 0;
        m_pHeader->m_pParent = 0;
        m_pHeader->m_pLeft = m_pHeader;
        m_pHeader->m_pRight = m_pHeader;
    }
};
class CTCCreatureGroup : public CTCBase {           // virtual functions: FableWin.pdb class record; its constructor 0x004E5C2F stands in place here
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool AddNewMember(const CThingAICreature *);
    virtual bool RemoveMember(const CThingAICreature *);
    virtual bool DeactivateMember(const CThingAICreature *);
    virtual bool ActivateMember(const CThingAICreature *);
    unsigned long MemberCount;                     // +0x0c
    unsigned long ActiveMemberCount;               // +0x10
    bool          ShutdownOnEmpty;                 // +0x14
    CMemberTree   Members;                         // +0x18
    FABLE_FORCEINLINE CTCCreatureGroup(CThing* parent);
    virtual ~CTCCreatureGroup();                   // 0x004E5C71, only declared here
};
FABLE_FORCEINLINE CTCCreatureGroup::CTCCreatureGroup(CThing* parent)
    : CTCBase(*parent), MemberCount(0), ActiveMemberCount(0), ShutdownOnEmpty(true)
{
}
#include "engine/CIntelligentPointer.h"
class CTCCreatureGroupBoastingCrowd : public CTCCreatureGroup {
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCCreatureGroupBoastingCrowd();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
 public:
    CIntelligentPointer<CThing> PHero;             // +0x24
    long CrowdState;                               // +0x2c EBoastingCrowdState
    long CurrentEncouragementState;                // +0x30 EBoastingCrowdState
    bool HeroBoasted;                              // +0x34
    bool HeroMadeGoodBoast;                        // +0x35
    long CurrentOpinionDeedHandle;                 // +0x38
    long HeroOpinionSourcesPushed;                 // +0x3c
    long FrameToClearRemainingOpinionSources;      // +0x40
    long FrameToLeavePostBoastState;               // +0x44
    CTCCreatureGroupBoastingCrowd(CThing& parent);
};
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x400];
static char* g_obj; static char g_log[2048]; static bool g_quiet;
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
// A stand-in of a base with bases of its own notes one line for all of them.
static void Instead(const char* what, const void* where) { g_log[0] = 0; Log(what, where); }
static char g_ran[128]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 126) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
struct Node { Node* next; Node* prev; };                        // a list's own node
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran: B = CTCBase, P = another base, D = the class's own.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { Log("ptr+", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
CTCCreatureGroup::~CTCCreatureGroup() { Log("group-", this); g_quiet = true; }
CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd() { Log("own-", this); g_quiet = true; }
bool CTCCreatureGroup::ActivateMember(CThingAICreature const *) { Ran('P'); return false; }
bool CTCCreatureGroup::AddNewMember(CThingAICreature const *) { Ran('P'); return false; }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
bool CTCCreatureGroup::DeactivateMember(CThingAICreature const *) { Ran('P'); return false; }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCBase::FrameUpdate() { Ran('B'); }
void CTCCreatureGroupBoastingCrowd::FrameUpdate() { Ran('D'); }
CCharString CTCCreatureGroup::GetClassTypeName() const { Ran('P'); return *(const CCharString*)g_blob; }
CCharString CTCCreatureGroupBoastingCrowd::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCCreatureGroup::GetInterfaceType() const { Ran('P'); return (ETCInterfaceType)0; }
ETCInterfaceType CTCCreatureGroupBoastingCrowd::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
bool CTCCreatureGroupBoastingCrowd::HasFrameUpdate() const { Ran('D'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
bool CTCCreatureGroup::RemoveMember(CThingAICreature const *) { Ran('P'); return false; }
void CTCBase::RenderUpdate(float) { Ran('B'); }
void CThing::SetForceFrameUpdate(bool force) { CHECK((void*)this == (void*)g_thing); sprintf(g_log + strlen(g_log), "force%d ", (int)force); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { Log("string-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    void* p = malloc(sizeof(CTCCreatureGroupBoastingCrowd)); memset(p, 0xAB, sizeof(CTCCreatureGroupBoastingCrowd)); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCCreatureGroupBoastingCrowd* component = new (p) CTCCreatureGroupBoastingCrowd(thing);
    g_log[0] = 0; g_quiet = false;
    component->~CTCCreatureGroupBoastingCrowd();                                          // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "own-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    g_quiet = false; g_log[0] = 0; memset(p, 0xAB, sizeof(CTCCreatureGroupBoastingCrowd)); component = new (p) CTCCreatureGroupBoastingCrowd(thing);
    g_log[0] = 0; g_quiet = false;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "own-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("PASS_00784ce0\n");
    return 0;
}
