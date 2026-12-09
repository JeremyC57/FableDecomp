// CUserProfileManager::ProcessPendingTutorials() -- when tutorials are on, pop the next pending tutorial category and give it unless the profile already had it
// Leaf: ?ProcessPendingTutorials@CUserProfileManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0040BB30, 89 bytes (+7 int3 pad). Callees:
// queue<ETutorialCategory>::pop 0x00410ED0 (FableWin.pdb, one PDB set; manifest Std_Deque_PopFront_ChunkBased),
// CUserProfileManager::IsTutorialCategoryGiven 0x00407330 (manifest label
// CHitParameters::IsDivineWrathStrike is propagated), CUserProfileManager::GiveTutorialForCategory
// 0x0040B790; the global tutorial switch byte 0x01375740.
//
// Retail bytes:  mov al,[NGlobalConsole::GEnableTutorials] ; test al,al ; push esi ; mov esi,ecx ; je X ;
//   mov al,[esi+0xc] ; test al,al ; je A ; mov al,[esi+0xd7] ; jmp B ; A: mov al,[esi+0x17] ;
//   B: test al,al ; je X ; mov eax,[esi+0xa8] ; mov edx,[esi+0x98] ; cmp eax,edx ;
//   lea ecx,[esi+0x98] ; je X ; push edi ; mov edi,[edx] ; call queue::pop ; push edi ;
//   mov ecx,esi ; call IsTutorialCategoryGiven ; test al,al ; jne N ; push 0 ; push edi ;
//   mov ecx,esi ; call GiveTutorialForCategory ; N: pop edi ; X: pop esi ; ret
// Identity: FableWin.pdb `?ProcessPendingTutorials@CUserProfileManager@@QAEXXZ` (manifest name
// Tutorial_CheckDivineWrathStrike is descriptive). Members (Ego_r.pdb names, RETAIL offsets: the
// donor's Dinkumware containers are 16/24 bytes, retail STLport vectors 12 and deques 40):
// UseNewProfileValues +0x0C, TutorialSystemEnabled +0x17, PendingTutorialCategories (a
// std::queue over an STLport deque: _M_start {cur,first,last,node} +0x98, _M_finish +0xA8, map,
// map size) +0x98, TutorialSystemEnabledNewProfile +0xD7. IsTutorialSystemEnabled() is the inline
// "new-profile value or current value" byte choice (same accessor as the landed
// CGameScriptInterface::MsgIsTutorialClickedPast 0x008943C0). queue::empty/front are inline;
// queue::pop is the out-of-line COMDAT 0x00410ED0 (stlport/fable_deque.h FABLE_RETAIL_STLP_QUEUE_POP_DECL_ONLY:
// declared only; deque empty()/front() from FABLE_RETAIL_STLP_STACK_EMPTY / FABLE_RETAIL_FLIGHT_PASS29).
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_QUEUE_POP_DECL_ONLY
#define FABLE_RETAIL_STLP_STACK_EMPTY
#define FABLE_RETAIL_FLIGHT_PASS29
#include "stlport/fable_deque.h"
enum ETutorialCategory { TUTORIAL_CATEGORY_NONE = 0 };

namespace NGlobalConsole { extern bool GEnableTutorials; }   // 0x01375740

class CUserProfileManager {
public:
    virtual void v00();
    unsigned char _pad04[0x08];
    bool UseNewProfileValues;                     // +0x0C
    unsigned char _pad0d[0x0A];
    bool TutorialSystemEnabled;                   // +0x17
    unsigned char _pad18[0x80];
    std::queue<ETutorialCategory> PendingTutorialCategories;   // +0x98
    unsigned char _padc0[0x17];
    bool TutorialSystemEnabledNewProfile;         // +0xD7

    bool IsTutorialSystemEnabled() const { return UseNewProfileValues ? TutorialSystemEnabledNewProfile : TutorialSystemEnabled; }
    bool IsTutorialCategoryGiven(ETutorialCategory category) const;          // 0x00407330
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x0040B790
    void ProcessPendingTutorials();
};

void CUserProfileManager::ProcessPendingTutorials()
{
    if (NGlobalConsole::GEnableTutorials && IsTutorialSystemEnabled() && !PendingTutorialCategories.empty())
    {
        ETutorialCategory category = PendingTutorialCategories.front();
        PendingTutorialCategories.pop();
        if (!IsTutorialCategoryGiven(category))
            GiveTutorialForCategory(category, false);
    }
}