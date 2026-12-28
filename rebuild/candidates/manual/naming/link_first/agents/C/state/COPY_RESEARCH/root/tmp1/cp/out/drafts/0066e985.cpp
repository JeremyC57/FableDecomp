// NHeroInformationScreens::CManager::RemoveAllPlayerModes() -- take every registered screen's player mode off the main player
// Retail: Fable.exe @ 0x0066E985, 100 bytes, `ret`; frame-pointer size TU (`push ebp ; mov ebp,esp`, `leave`).
// The main player comes from CMainGameComponent::Get() (0x013B86A0) -> PPlayerManager (+0x1C) -> GetMainPlayer (0x00449970);
// a local vector<const CBase*> (zeroed in [ebp-10h]) is filled by GetAllRegisteredScreens (0x0066E941, landed); for
// each screen the mode from its virtual slot 1 (+4) is removed with CPlayer::RemoveMode (0x00634190). The vector's
// destructor frees the buffer through the allocator (`if (p) free(p)`, CRT free 0x00BFEA14).
// Layout: retail NHeroInformationScreens::CManager as the landed 0x0066EA85 / 0x0066E941 (12-byte STLport vectors).
// Callers 0x004A48E3, 0x0062B448.
// Leaf: ?RemoveAllPlayerModes@CManager@NHeroInformationScreens@@QBEXXZ
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Shape: retail keeps the local vector's _M_start in ebx across the loop calls into the destructor (`test ebx,ebx ; push ebx`),
// which VC7.1 does only when the filler GetAllRegisteredScreens is the visible body with the visible vector members, none of which stores the vector's address
// (declared only, &screens escapes and the destructor re-reads [ebp-10h], 104v100).
#include "rebuild_abi.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "stlport/fable_containers.h"
class CWorld;
enum EPlayerMode { PLAYER_MODE_NONE };
class CPlayer {
public:
    void RemoveMode(EPlayerMode mode);                   // 0x00634190
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PPlayerManager;                      // +0x1c scoped_ptr<CPlayerManager>
};
namespace NHeroInformationScreens {
class CBase {
public:
    virtual ~CBase();
    virtual EPlayerMode GetPlayerMode() const;           // slot 1 (+0x04)
};
class CManager {
public:
    CWorld*               World;                         // +0x00
    std::vector<const CBase*> Screens;                       // +0x04
    std::vector<const CBase*> InventoryScreens;              // +0x10
    std::vector<long>         ScrollBarIndices;              // +0x1c
    void GetAllRegisteredScreens(std::vector<const CBase*>& screens) const;   // 0x0066E941
    void RemoveAllPlayerModes() const;
};
// The body of the landed row 0x0066E941 with the PDB parameter type (its row still spells the vector as a local CVector class).
inline void CManager::GetAllRegisteredScreens(std::vector<const CBase*>& screens) const
{
    screens.clear();
    const long count = Screens.size();
    for (long i = 0; i < count; ++i)
        if (Screens[i])
            screens.push_back(Screens[i]);
}
void CManager::RemoveAllPlayerModes() const
{
    CPlayer* player = &CMainGameComponent::Get()->PPlayerManager->GetMainPlayer();
    unsigned int i = 0;
    std::vector<const CBase*> screens;
    GetAllRegisteredScreens(screens);
    const unsigned int count = screens.size();
    std::vector<const CBase*>::iterator first = screens.begin();
    for (; i < count; ++i)
        player->RemoveMode(first[i]->GetPlayerMode());
}
}
