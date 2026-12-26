// 008e72d0 NCreatureMode::CModeIntangible::CModeIntangible -- initialize a timed intangible mode
// Leaf: ??0CModeIntangible@NCreatureMode@@QAE@AAVCThing@@MPAVCCreatureActionBase@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Flags:
#include "fable_compiler.h"
#define CCharString CCharStringLayout
#define CCharStringData CCharStringDataLayout
#include "fable_string.h"
#undef CCharStringData
#undef CCharString
#define CModeDragonBase CModeDragonBaseLayout
#include "engine/CModeDragonBase.h"
#undef CModeDragonBase
class CThing;class CCreatureActionBase;class CCPPointerInfo;
#pragma pack(push,1)
template<class T>class CBasicString {protected:T*PData;unsigned long StringLength;
    // Layout: original allocation-length and extension flag bytes are unread.
    unsigned char unobservedStringFlags[5];
public:unsigned long GetLength()const{return StringLength;}const T*PeekData()const{return PData;}
};
class CCharStringData {public:CBasicString<char>Data;protected:long NoRefs;};
#pragma pack(pop)
class CCharString {
protected:
    static const char NullChar;                        // 0x0129AAF4
protected:CCharStringData*PStringData;public:
    CCharString();CCharString(const char*,long=-1);~CCharString();
    const CCharString&operator=(const CCharString&);
    long GetLength()const{return PStringData==0?0:(long)PStringData->Data.GetLength();}
    const char*GetAsCharArray()const{return PStringData==0?&NullChar:PStringData->Data.PeekData();}
};
class CCRC {public:static unsigned long __fastcall Calc(unsigned long,const void*,unsigned long);};
class C3DVector;
class CAnimFilterBase;
class CAnimateThing;
class CAnimationEntry;
enum EMovementType;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#include "engine/CAnimFilterBase.h"
class CAnimFilterOfGroup:public CAnimFilterBase {
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    // slot 2: the implicit destructor, 0x0073E970
private:CCharString Group;unsigned long GroupCRC;
public:
    CAnimFilterOfGroup(const CCharString&group):Group() {
        Group=group;GroupCRC=CCRC::Calc(0,group.GetAsCharArray(),group.GetLength());
    }
};
#pragma pack(push,1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // DeleteData is declared only: its row defines it
#include "engine/CCountedPointer.h"
class CTCCreatureModeManager {
public:class CModeBase {
public:
    virtual ~CModeBase() { }                                                                   // slot 0  0x00739EE0
    virtual unsigned long GetType() const = 0;                                                 // slot 1
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x00739E40
    virtual void FrameUpdate();                                                                // slot 3  0x0073AC50
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00739E50
    virtual void OnActivate();                                                                 // slot 5  0x0073AAC0
    virtual void OnDeactivate();                                                               // slot 6  0x00739E60
    virtual float GetMovementSpeed(const C3DVector &, const C3DVector &, EMovementType) const; // slot 7  0x00739E70
    virtual bool IsIdleMode() const;                                                           // slot 8  0x00739E80
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;                                 // slot 9  0x00739E90
    virtual bool IsHoldWeaponWithBothHands() const;                                            // slot 10  0x0073A9F0
    virtual bool IsRemoveOnDeactivate() const;                                                 // slot 11  0x00739EA0
public:
    CModeBase(CThing&);                                                                        // 0x0073EAC0
protected:
    CThing*ParentThing;CAnimFilterOfGroup WeaponBasedFilter;long FramesBeforeRemovingSelf;bool Active;
};};
// Layout: static-only declaration; no CMainGameComponent instance or full extent claimed.
class CMainGameComponent{protected:static long ConstantFPS;public:static FABLE_FORCEINLINE long __fastcall GetConstantFPS(){return ConstantFPS;}};
namespace NCreatureMode {
class CModeDragonBase:public CTCCreatureModeManager::CModeBase {
public:
    // slot 0: the implicit destructor, 0x00741D60
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00741D50
    virtual void OnActivate();                                                                 // slot 5  0x008E7290
    virtual void OnDeactivate();                                                               // slot 6  0x008E72B0
protected:CAnimFilterOfGroup Filter;CIntelligentPointer<CThing>PTarget;
public:
    CModeDragonBase(CThing&thing,const CCharString&group):CModeBase(thing),Filter(group){}
};
class CModeIntangible:public CModeDragonBase {
public:
    // slot 0: the implicit destructor, 0x00741EB0
    virtual unsigned long GetType() const;                                                     // slot 1  0x00741EA0
    virtual void FrameUpdate();                                                                // slot 3  0x008E7600
    virtual void OnActivate();                                                                 // slot 5  0x008E7390
    virtual void OnDeactivate();                                                               // slot 6  0x008E74F0
private:long Timer,BossPhase;bool WasDamageable;CCountedPointer<CCreatureActionBase>PActionOnDeactivate;
public:
    CModeIntangible(CThing&,float,CCreatureActionBase*);
};
CModeIntangible::CModeIntangible(CThing&thing,float seconds,CCreatureActionBase*action):CModeDragonBase(thing,"") {
    Timer=(long)(seconds*CMainGameComponent::GetConstantFPS());PActionOnDeactivate.Reset(action);
}
}
FABLE_STATIC_ASSERT(sizeof(CCharStringData)==sizeof(CCharStringDataLayout));
FABLE_STATIC_ASSERT(sizeof(CCharString)==sizeof(CCharStringLayout));
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeDragonBase)==sizeof(CModeDragonBaseLayout));
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeIntangible)==68);
