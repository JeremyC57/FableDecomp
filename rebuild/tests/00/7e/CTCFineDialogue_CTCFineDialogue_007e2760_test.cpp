#include <cstdio>
#include <new>
// CTCFineDialogue::~CTCFineDialogue(): stores its vtable, leaves the global TC list, then runs ~CTCBase

static int g_member = 0;
static int g_base = 0;
static int g_order_ok = 0;
static void* g_vt_at_member = 0;

class CCharString { public: void* Data; };
enum ETCInterfaceType { TCI_TEST };
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
namespace NTCMessages { class CMessageBase; }
// The classes with every virtual function: the table that the row's object stores refers to all of them.
class CTCBase {
public:
    CTCBase() { }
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
    void RemoveFromGlobalTCs();
};

class CTCFineDialogue : public CTCBase {
public:
    CTCFineDialogue() { }
    virtual ETCInterfaceType GetInterfaceType() const { return TCI_TEST; }
    virtual CCharString GetClassTypeName() const { return CCharString(); }
    virtual ~CTCFineDialogue();
    virtual bool HasFrameUpdate() const { return false; }
    virtual void GlobalUpdate(bool) { }
};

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
    void* buf[4] = {0, 0, 0, 0};
    CTCFineDialogue* o = new (buf) CTCFineDialogue;
    o->CTCFineDialogue::~CTCFineDialogue();
    if (g_vt_at_member == 0) { printf("BAD vtbl\n"); return 1; }
    if (g_member != 1) { printf("BAD member\n"); return 1; }
    if (g_base != 1 || !g_order_ok) { printf("BAD base\n"); return 1; }
    printf("OK_007e2760\n");
    return 0;
}
