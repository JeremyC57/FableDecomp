// Leaf: ?GlobalUpdate@CTCBoastUI@@UAEX_N@Z
// Port (NFB13 run cam2, acctB_b12b14 / F-NFB12-1): the callees bind their selves' PDB spellings, the body unchanged: the CSnapToPoint ctor
//   0x0056E330 ??0CSnapToPoint@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVCThing@@@Z (its self; was a
//   pointer / non-const stand-in) and the definition lookup 0x0056D0C0 as FableWin.pdb's template
//   ??$GetDef@VCCameraModeDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z (one PDB set).
//   CDefPointer<const CCameraModeDef> is the PDB's const instance now, so its pick-any ~CDefPointer COMDAT shares a name with the camera
//   TU-mates': ReleaseTemporary is written `if (--count == 0) Destroy()` so the copy is the 8-instruction form of 0x0069A1A0 / 0x00698D10
//   (symeq, run cam2 evidence); the inline expansion in GlobalUpdate is unchanged.
// CTCBoastUI::GlobalUpdate(bool) -- per-frame update of the boast UI: a quitting UI deletes its menu components,
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountInfo (= CCPPointerInfo) members Count->RefCount are the header CCPPointerInfo's (same offsets).
// Naming wave 18: the global stand-in g_pEngine (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// closes the front end, clears the global boast list and drops the player's boast mode; a requested activation
// either snaps the camera to the "BoastingCamera" point (when active and not already in a null camera mode) or opens
// the UI when allowed
// Retail 0x0056BE00, 0x23E bytes, `ret 4`. Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (__fastcall; virtual
// slots +0x18, +0x74, +0x94), CTCBase::GetPlayerManager 0x00686D40, CPlayerManager::GetMainPlayer 0x00449970,
// CPlayer::RemoveMode 0x00634190, CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / dtor 0x0099EAE0,
// CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing> 0x0056D050, CGameDefinitionManager::Get
// 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, GetDef<CCameraModeDef> 0x0056D0C0, operator
// new 0x00BFEA1A, NCameraModes::CSnapToPoint ctor 0x0056E330, CCountedPointer<CBase>(T*) 0x0056C880 and dtor 0x0056C8D0,
// CGameCameraManager::PushCameraMode 0x006987A0, memmove 0x00BFEAE6, free 0x00BFEA14, CTCBoastUI::Activate 0x0056AD40.
// Layout: retail CTCBoastUI with the 12-byte STLport map/vector (Active +0x18, Components +0x1c, Quitting +0x28,
// AllowedToOpen +0x29, ActivationRequested +0x2a), as the landed 0x0056AC10 / 0x0056A880 model it.
// Name fix (agentNF5 2026-11-10): CPlayer::RemoveMode 0x00634190 takes EPlayerMode (?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z, Ego_r.pdb / FableWin.pdb), was long.
// The stand-in body of GetPFirstThing<CThingFilter_HasScriptName, CThing> is gone: the shared engine/CThingSearchTools.h body (its home 0x0056D050) is kept visible and out of line,
//   so this object's copy is the retail one; where the notes above speak of a stand-in for it they describe the earlier text. The ~CCountedPointer<NCameraModes::CBase> stand-in is gone too (home 0x0056C8D0).
enum EPlayerMode;                                  // MS forward enum (CPlayer::RemoveMode 0x00634190 takes it)
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int n);   // 0x00BFEAE6
extern "C" void __cdecl free(void* p);                                        // 0x00BFEA14
void* operator new(unsigned int size);                                        // 0x00BFEA1A

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#include "engine/CCameraModeDef.h"
class CDefinitionManager {
public:
    long GetDefGlobalIndexFromName(const CCharString& name) const;                   // 0x009AD410
    template <class T> bool GetDef(long globalIndex, CDefPointer<const T>* out) const;   // 0x0056D0C0 (FableWin.pdb template spelling)
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();   // 0x0044C6B0
};

class CGameCameraManager;
// Caller edit (LF6_CPCALL_2): the StandInSink stand-in body of CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*) retires. The
//   shared header's own body, kept visible but out of line (VISIBLE_CALLED_CTOR), gives the same leaf, and this TU's pick-any copy is now
//   comdat_cmp IDENTICAL to the home 0x0056C880 (78 bytes; the stand-in copy was 29), as is the DeleteData copy it adds (row 0x0056C0F0).
#include "engine/CCountedPointer.h"
namespace NCameraModes {
    class CBase { public:
        virtual ~CBase();
        virtual void v01();
        virtual long GetModeType();                    // slot 2
    };
    struct CSnapToPoint : CBase {
        CSnapToPoint(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def, const CThing& point);   // 0x0056E330
        unsigned char _body[0xD0 - 4];
    };
}
class CGameCameraManager {
public:
    unsigned char _pad00[0x98];
    NCameraModes::CBase* CurrentMode;                  // +0x98
    void PushCameraMode(CCountedPointer<NCameraModes::CBase> mode);   // 0x006987A0
};
class CWorld { public:
    unsigned char _pad00[0x20];
    CThingSearchTools* PThingSearchTools;              // +0x20
    unsigned char _pad24[0x34 - 0x24];
    CGameCameraManager* CameraManager;                 // +0x34
    CThingSearchTools& GetThingSearchTools() { return *PThingSearchTools; }
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad00[0x24];
    CWorld* World;                                     // +0x24
};

namespace NUISystem {
class CManager {
public:
    static CManager* __fastcall GetInstance(); // 0x0041E5F2
#define VF(n) virtual void v##n();
    VF(00) VF(01) VF(02) VF(03) VF(04) VF(05)
    virtual void Close();                              // +0x18
    VF(07) VF(08) VF(09) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15) VF(16) VF(17) VF(18) VF(19) VF(20) VF(21) VF(22)
    VF(23) VF(24) VF(25) VF(26) VF(27) VF(28)
    virtual void ClearMenus();                         // +0x74
    VF(30) VF(31) VF(32) VF(33) VF(34) VF(35) VF(36)
    virtual void ResetInput();                         // +0x94
};
}

struct SListNode { SListNode* Next; SListNode* Prev; };
extern SListNode* g_BoastList;                         // 0x013B8A98 (STLport list head node)

struct CComponent { virtual ~CComponent(); };
class CPlayer { public: void RemoveMode(EPlayerMode mode); };        // 0x00634190
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
   // 0x00449970

struct CComponentVector {
    CComponent** _M_start;
    CComponent** _M_finish;
    CComponent** _M_end_of_storage;
    unsigned long size() const { return _M_finish - _M_start; }
    CComponent*& operator[](unsigned long n) { return _M_start[n]; }
    CComponent** begin() { return _M_start; }
    CComponent** end() { return _M_finish; }
    static CComponent** copy(CComponent** first, CComponent** last, CComponent** result)
    {
        if (first == last)
            return result;
        unsigned int n = (char*)last - (char*)first;
        return (CComponent**)((char*)memmove(result, first, n) + n);
    }
    CComponent** erase(CComponent** first, CComponent** last)
    {
        CComponent** i = copy(last, end(), first);
        _M_finish = i;
        return first;
    }
    void clear() { erase(begin(), end()); }
};

// P4A_R11B2: GlobalUpdate is the virtual override of CTCBase slot 26 (vftable 0x0124DCFC; Ego_r + FableWin
// ?GlobalUpdate@CTCBoastUI@@UAEX_N@Z, anchor 0x006869A0 ?GlobalUpdate@CTCBase@@UAEX_N@Z); the local CTCBase is polymorphic
// (retail's vptr at +0x00) in place of the old `void* __vftable` word.
class CTCBase
{
public:
    virtual ~CTCBase();
protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40
};

class CTCBoastUI : public CTCBase { public:
    CThing*          ParentThing;                      // +0x04
    unsigned char    _pad08[0x18 - 0x08];              // CTCBase flags, BoastGroups (12-byte map)
    bool             Active;                           // +0x18
    unsigned char    _pad19[3];
    CComponentVector Components;                       // +0x1c
    bool             Quitting;                         // +0x28
    bool             AllowedToOpen;                    // +0x29
    bool             ActivationRequested;              // +0x2a
    bool             ActivateLater;                    // +0x2b
    void Activate();                                   // 0x0056AD40
    virtual void GlobalUpdate(bool);
};

void CTCBoastUI::GlobalUpdate(bool)
{
    if (Quitting) {
        for (unsigned long i = 0; i < Components.size(); ++i)
            delete Components[i];
        Components.clear();
        NUISystem::CManager::GetInstance()->Close();
        NUISystem::CManager::GetInstance()->ClearMenus();
        SListNode* node = g_BoastList->Next;
        while (node != g_BoastList) {
            SListNode* dead = node;
            node = node->Next;
            free(dead);
        }
        g_BoastList->Next = g_BoastList;
        g_BoastList->Prev = g_BoastList;
        NUISystem::CManager::GetInstance()->ResetInput();
        Active = false;
        Quitting = false;
        ActivationRequested = false;
        GetPlayerManager().GetMainPlayer().RemoveMode((EPlayerMode)(0x20));
    }
    if (ActivationRequested) {
        if (Active) {
            CGameCameraManager* camera = CMainGameComponent::Get()->World->CameraManager;
            if (camera->CurrentMode->GetModeType() != 2) {
                CThing* point = 0;
                if (CMainGameComponent::Get()->World->GetThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName("BoastingCamera"), &point)) {
                    CDefPointer<const CCameraModeDef> def;
                    CGameDefinitionManager::Get().GetDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CAMERA_MODE_MODE_NULL"), &def);
                    CCountedPointer<NCameraModes::CBase> mode(new NCameraModes::CSnapToPoint(*camera, def, *point));
                    camera->PushCameraMode(mode);
                }
            }
        } else if (AllowedToOpen) {
            Activate();
        }
    }
}