// Test for 0x00686800 CTCBase::CTCBase(CThing&): links the source object; the base constructor runs once, ParentThing is the referenced thing,
// both flags are cleared and the object's vtable is CTCBase's: a virtual call reaches the class's own function, the virtual destructor the base destructor.
#include <stdio.h>
#include <string.h>
#include <new>
static int g_base, g_dtor, g_remove;
class CThing { public: int dummy; };
class CCharString; class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
namespace NTCMessages { class CMessageBase; }
class CBaseClassNonCopyable { protected: CBaseClassNonCopyable(); virtual ~CBaseClassNonCopyable(); };
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_base; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_dtor; }
class CTCBase : public CBaseClassNonCopyable {
public:
    CTCBase(CThing& parent_thing);
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext&, bool);
public:
    virtual void OnRemove();
    virtual void ConstructFromParams(const CTCParamsBase&);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void RenderUpdate(float);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
    virtual void Copy(const CTCBase&);
    virtual void OnDie();
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
    virtual bool Validate(CCharString&) const;
    virtual bool IsFreeForDeletion() const;
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual int GetInterfaceType() const;   // pure in the row (slot is __purecall); the test does not call it
    virtual int GetClassTypeName() const;   // pure in the row (slot is __purecall); the test does not call it
    virtual bool IsComponentSerialisable() const;
    virtual bool IsDriver() const;
    virtual bool IsCopyable() const;
    virtual void GlobalUpdate(bool);
    virtual void HandleMessage(const NTCMessages::CMessageBase&);
    CThing* ParentThing;
    bool    ToBeRemoved;
    bool    IsInGlobalUpdateTCs;
};
// The virtual functions that the class table in the row's object refers to.
void CTCBase::OnSerialise(CPersistContext&, bool) { }
void CTCBase::OnRemove() { ++g_remove; }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { }
void CTCBase::OnCreate() { }
void CTCBase::InitialActivate() { }
void CTCBase::OnInitialActivate() { }
void CTCBase::RenderUpdate(float) { }
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::FrameUpdate() { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { }
void CTCBase::Copy(const CTCBase&) { }
void CTCBase::OnDie() { }
void CTCBase::OnKill() { }
void CTCBase::OnLevelUnload() { }
void CTCBase::OnSetInLimbo(bool) { }
bool CTCBase::Validate(CCharString&) const { return false; }
bool CTCBase::IsFreeForDeletion() const { return false; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsCopyable() const { return false; }
void CTCBase::GlobalUpdate(bool) { }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { }
static unsigned char g_raw[sizeof(CTCBase)];
int main()
{
    CThing owner;
    memset(g_raw, 0x5a, sizeof(g_raw));
    CTCBase* b = new (g_raw) CTCBase(owner);
    bool ok = b == (CTCBase*)g_raw && b->ParentThing == &owner && !b->ToBeRemoved && !b->IsInGlobalUpdateTCs
           && g_base == 1;
    b->OnRemove();                                 // virtual: slot 2 of the CTCBase vtable
    ok = ok && g_remove == 1 && g_dtor == 0;
    b->~CTCBase();                                 // virtual: slot 0, the row's own destructor, which calls the base destructor
    ok = ok && g_dtor == 1;
    if (!ok) { puts("00686800_TEST FAIL"); return 1; }
    puts("00686800_TEST PASS");
    return 0;
}
