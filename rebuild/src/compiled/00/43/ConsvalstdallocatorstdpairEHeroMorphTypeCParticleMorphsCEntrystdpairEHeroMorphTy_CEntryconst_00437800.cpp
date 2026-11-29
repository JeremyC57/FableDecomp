// CPlayerGui::AddGuildSealMessage() -- the guild seal drawer's AddMessage (the forward through PDrawGuildSeal +0x1d0)
// Leaf: ?AddGuildSealMessage@CPlayerGui@@QAEXABVCCharString@@J_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437800, 11 bytes (`mov ecx,[ecx+d] ; jmp`). Names: Ego_r.pdb / FableWin.pdb
//   ?AddGuildSealMessage@CPlayerGui@@QAEXABVCCharString@@J_N@Z (engine/CPlayerGui.h, FABLE_RETAIL_TUTORIAL_GIVE_PASS29) and the callee
//   0x0064E0DA ?AddMessage@CDrawGuildSeal@NPlayerGui@@QAEXABVCCharString@@J_N@Z (engine/NPlayerGui_CDrawGuildSeal.h HP16_DECLS).
// HP16 (2026-11-29, HP14 item 3 sub-shapes, RHP12-3): was the flat stand-in T::Run / Sub::Run_0064e0da; the class from engine/CPlayerGui.h
//   (_MEMBERS: PDrawGuildSeal +0x1d0) and the drawer's _PASS23 class with its prerequisites.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_TUTORIAL_GIVE_PASS29
#define FABLE_RETAIL_STLP_QUEUE                       // the drawer's std::queue<pair<CCharString,long> > Messages (as the landed 0x0064A639)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_HP16_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
class CEnginePrimitivePrepareInfo;   // the drawer's Draw parameter type (engine/CPlayerGui.h forward-declares it only under HP13_DECLS)
#include "engine/NPlayerGui_CDrawGuildSeal.h"

void CPlayerGui::AddGuildSealMessage(const CCharString& message, long number, bool flag)
{
    PDrawGuildSeal->AddMessage(message, number, flag);
}
