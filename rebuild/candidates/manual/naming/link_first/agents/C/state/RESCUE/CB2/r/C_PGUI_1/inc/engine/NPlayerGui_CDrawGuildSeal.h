#ifndef FABLE_NPLAYERGUI_CDRAWGUILDSEAL_H
#define FABLE_NPLAYERGUI_CDRAWGUILDSEAL_H
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/C2DVector.h"
#include "fable_string.h"
#include "stlport/fable_deque.h"
namespace NPlayerGui {
// Both original TPI class records; native constructor00651904 confirms field offsets.
class CDrawGuildSeal:public CDrawBase {
public:
 CDrawGuildSeal(CPlayerGui&,std::vector<CDrawBase*>&);
#ifndef FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_IMPLICIT_DTOR
 ~CDrawGuildSeal();
#endif // HP23 opt-in: retail 0x00444ED0 is the implicit destructor (no vptr store); rows 0x00444ED0 / 0x00445390 define the macro
 void Draw(const CEnginePrimitivePrepareInfo&);
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT   // kit C_PGUI_1, row 0x0043A080: public in Ego_r.pdb and FableWin.pdb; declaration only
 void Update();                                                         // 0x0065196C
#endif
 void SetEnabled(bool);
 bool IsEnabled()const;
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_HP16_DECLS
 // HP16 opt-in (2026-11-29, row 0x00437800 CPlayerGui::AddGuildSealMessage; RHP15-6): Ego_r.pdb / FableWin.pdb
 // ?AddMessage@CDrawGuildSeal@NPlayerGui@@QAEXABVCCharString@@J_N@Z (public, non-virtual; retail 0x0064E0DA). Declaration only.
 void AddMessage(const CCharString&,long,bool);
#endif
#ifdef FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
 void ClearMessages();
 void DisplayNextMessage();
 void SetLevelUpGraphic(long graphic) { LevelUpGraphic = graphic; }
#endif
private:
 bool Enabled,ReadyToLevelUp;
 unsigned char FlashAlpha;
 long FlashCycles;
 CFadeInFadeOutBase FadeInOut;
 float ReminderTime;
 std::vector<C2DVector> LevelUpPositions;
 long LevelUpGraphic,CurrentMessageEndFrame,NextMessageDelayEndFrame;
 std::queue<std::pair<CCharString,long> > Messages;
};
}
FABLE_STATIC_ASSERT_AT(29, sizeof(NPlayerGui::CDrawGuildSeal)==144);
#endif
#endif
