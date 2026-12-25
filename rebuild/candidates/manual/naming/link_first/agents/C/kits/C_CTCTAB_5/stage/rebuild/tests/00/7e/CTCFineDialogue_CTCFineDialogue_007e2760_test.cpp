#include <cstdio>
#include <new>
// CTCFineDialogue: the constructor hands the thing to CTCBase, sets the two flags and enters the global TC list;
// the destructor stores its vtable, leaves the list, then runs ~CTCBase

static int g_member = 0;
static int g_added = 0;
static void* g_thing = 0;
static int g_base = 0;
static int g_order_ok = 0;
static void* g_vt_at_member = 0;

class CCharString { public: void* Data; };
enum ETCInterfaceType { TCI_TEST };
class CThing { public: int Dummy; };
class CTCVillage;
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
namespace NTCMessages { class CMessageBase; }
// The classes with every virtual function: the table that the row's object stores refers to all of them.
class CTCBase {
public:
    CTCBase(CThing& thing);
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext&, bool) { }
public:
    virtual void OnRemove() { }
    virtual void ConstructFromParams(const CTCParamsBase&) { }
    virtual void OnCreate() { }
    virtual void InitialActivate() { }
    virtual void OnInitialActivate() { }
    virtual void RenderUpdate(float) { }
    virtual bool HasFrameUpdate() const { return false; }
    virtual void FrameUpdate() { }
    virtual void BulletTimeFrameUpdate() { }
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { }
    virtual void Copy(const CTCBase&) { }
    virtual void OnDie() { }
    virtual void OnKill() { }
    virtual void OnLevelUnload() { }
    virtual void OnSetInLimbo(bool) { }
    virtual bool Validate(CCharString&) const { return false; }
    virtual bool IsFreeForDeletion() const { return false; }
    virtual bool IsSerialiseCreatable() const { return false; }
    virtual bool IsSerialisableForHeroState() const { return false; }
    virtual ETCInterfaceType GetInterfaceType() const = 0;
    virtual CCharString GetClassTypeName() const = 0;
    virtual bool IsComponentSerialisable() const { return false; }
    virtual bool IsDriver() const { return false; }
    virtual bool IsCopyable() const { return false; }
    virtual void GlobalUpdate(bool) { }
    virtual void HandleMessage(const NTCMessages::CMessageBase&) { }
    void AddToGlobalTCs();
    void RemoveFromGlobalTCs();
private:
    void* Pad[2];
};

class CTCFineDialogue : public CTCBase {
public:
    CTCFineDialogue(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCFineDialogue();
    virtual bool HasFrameUpdate() const;
    virtual void GlobalUpdate(bool);
    long Fine;
    long Money;
    bool GivePlayerChanceToPayFine;
    bool WaitingForConfirmation;
    CTCVillage* Village;
};
// Out of line: only the row's object stores the class table.
ETCInterfaceType CTCFineDialogue::GetInterfaceType() const { return TCI_TEST; }
CCharString CTCFineDialogue::GetClassTypeName() const { return CCharString(); }
bool CTCFineDialogue::HasFrameUpdate() const { return false; }
void CTCFineDialogue::GlobalUpdate(bool) { }

CTCBase::CTCBase(CThing& thing) { g_thing = &thing; }
void CTCBase::AddToGlobalTCs() { g_added++; }
void CTCBase::RemoveFromGlobalTCs()
{
    g_member++;
    g_vt_at_member = *(void**)this;
}

CTCBase::~CTCBase()
{
    g_base++;
    if (g_member == 1) g_order_ok = 1;
}

int main(){
    void* buf[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    CThing thing;
    ((char*)buf)[0x15] = 1;
    CTCFineDialogue* o = new (buf) CTCFineDialogue(thing);
    if (sizeof(CTCFineDialogue) != 0x1c) { printf("BAD size\n"); return 1; }
    if (g_thing != &thing || g_added != 1) { printf("BAD ctor calls\n"); return 1; }
    if (((char*)buf)[0x14] != 1 || ((char*)buf)[0x15] != 0) { printf("BAD flags\n"); return 1; }
    o->CTCFineDialogue::~CTCFineDialogue();
    if (g_vt_at_member == 0) { printf("BAD vtbl\n"); return 1; }
    if (g_member != 1) { printf("BAD member\n"); return 1; }
    if (g_base != 1 || !g_order_ok) { printf("BAD base\n"); return 1; }
    printf("OK_007e2760\n");
    return 0;
}
