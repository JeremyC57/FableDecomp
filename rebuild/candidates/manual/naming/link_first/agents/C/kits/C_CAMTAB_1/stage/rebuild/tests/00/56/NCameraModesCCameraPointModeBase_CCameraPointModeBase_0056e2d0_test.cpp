#include <cstdio>
// NCameraModes::CCameraPointModeBase::~CCameraPointModeBase(): own vtable, then the pointer member, then the base
static int g_seq, g_member, g_base;
static void* g_member_at = 0;
class CBaseObjectPointer;
class __declspec(novtable) CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer();
private:
    CBaseObjectPointer* PData;
};
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_member = ++g_seq; g_member_at = this; }
class C3DVector { public: float X, Y, Z; };
class CEnginePrimitivePrepareInfo;
template <class T> class CCountedPointer { public: T* PInfo; T* PData; };
namespace NCameraModes {
class CSubComponentBase;
// The class table of the row names every virtual function of the class. The test needs none of them, so they are empty here.
class __declspec(novtable) CBase {
public:
    virtual ~CBase();
    virtual void OnCameraInsideObservedThing();
    virtual void PreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) const;
    virtual bool IsShortenOnOcclusion() const;
    virtual bool IsRaiseUpOnHeroNearby() const;
    virtual bool IsStretchAroundHero() const;
    virtual bool IsAvoidLandscape() const;
    virtual bool IsFOVChange() const;
    virtual bool IsTrackMeleeOpponents() const;
    virtual bool IsTrackMeleeOpponentsAutoFOVChange() const;
    virtual bool IsFinished() const;
    virtual bool IsStringAndCage() const;
    virtual float GetObservedThingCurrentMeshHeight() const;
    virtual void Recentre();
    virtual void UpdateSubComponents();
    virtual float GetDefaultRollAngle() const;
    virtual float GetDefaultObservedPositionZOffset() const;
protected:
    virtual void OnReset();
private:
    unsigned char _pad_0x04[0xa0];
};
CBase::~CBase() { g_base = ++g_seq; }
void CBase::OnCameraInsideObservedThing() {}
void CBase::PreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) const {}
bool CBase::IsShortenOnOcclusion() const { return false; }
bool CBase::IsRaiseUpOnHeroNearby() const { return false; }
bool CBase::IsStretchAroundHero() const { return false; }
bool CBase::IsAvoidLandscape() const { return false; }
bool CBase::IsFOVChange() const { return false; }
bool CBase::IsTrackMeleeOpponents() const { return false; }
bool CBase::IsTrackMeleeOpponentsAutoFOVChange() const { return false; }
bool CBase::IsFinished() const { return false; }
bool CBase::IsStringAndCage() const { return false; }
float CBase::GetObservedThingCurrentMeshHeight() const { return 0.0f; }
void CBase::Recentre() {}
void CBase::UpdateSubComponents() {}
float CBase::GetDefaultRollAngle() const { return 0.0f; }
float CBase::GetDefaultObservedPositionZOffset() const { return 0.0f; }
void CBase::OnReset() {}
class CCameraPointModeBase : public CBase {
public:
    static void Destroy(CCameraPointModeBase* p) { p->CCameraPointModeBase::~CCameraPointModeBase(); }
    virtual void OnInit();
    virtual void OnDie();
    virtual void Update();
    virtual bool IsUseRightStickLookAround() const;
    virtual float GetDefaultFOV() const;
    virtual void OnInitLeaf();
    virtual void OnDieLeaf();
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode();
    virtual bool IsTrackObservedThing() const;
    virtual C3DVector GetLookDirection() const;
protected:
    virtual ~CCameraPointModeBase();
    CBaseIntelligentPointer PCameraPoint;
};
void CCameraPointModeBase::OnInit() {}
void CCameraPointModeBase::OnDie() {}
void CCameraPointModeBase::Update() {}
bool CCameraPointModeBase::IsUseRightStickLookAround() const { return false; }
float CCameraPointModeBase::GetDefaultFOV() const { return 0.0f; }
void CCameraPointModeBase::OnInitLeaf() {}
void CCameraPointModeBase::OnDieLeaf() {}
CCountedPointer<CSubComponentBase> CCameraPointModeBase::GetPhysicsMode() { return CCountedPointer<CSubComponentBase>(); }
bool CCameraPointModeBase::IsTrackObservedThing() const { return false; }
C3DVector CCameraPointModeBase::GetLookDirection() const { return C3DVector(); }
}
int main(){
    void* buf[0x40] = {0};
    NCameraModes::CCameraPointModeBase::Destroy((NCameraModes::CCameraPointModeBase*)buf);
    bool ok = buf[0] != 0 && g_member == 1 && g_base == 2 && g_member_at == (void*)((char*)buf + 0xa4);
    if(ok) printf("DTOR_CHAIN_OK\n");
    else   printf("DTOR_CHAIN_FAIL m=%d b=%d\n", g_member, g_base);
    return ok?0:1;
}
