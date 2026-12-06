// CPlayer::InitModeDigging(EPlayerMode mode, CProcessedInput* input) -- attaches the Digging input process to the player interface
// Leaf: ?InitModeDigging@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00633790, 20 bytes: `mov eax,ecx ; mov ecx,[eax+1ACh] ; mov eax,[eax+0Ch] ; mov edx,[ecx] ; push eax ; call [edx+4] ; ret 8` (AddToInterface, slot 1).
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeDigging@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private); the landed PlayerModeInfo initialiser 0x0121AF20 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv). Member: engine/CPlayer.h InputProcessDigging (+0x1AC, boost::scoped_ptr<CInputProcessDigging>).
// Shape: the landed CPlayer::InitModeQuestCompletionUI 0x00633B10's AddToInterface half (virtual slot 1, the result dropped); `ret 8`.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;                     // CInputProcessManager::PreparePrimitivesForEngine's parameter
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessDigging.h"

void CPlayer::InitModeDigging(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessDigging->AddToInterface(*PlayerInterface);
}