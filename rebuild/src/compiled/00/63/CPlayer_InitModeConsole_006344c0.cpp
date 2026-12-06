// CPlayer::InitModeConsole(EPlayerMode mode, CProcessedInput* input) -- entering console mode: activate the console singleton (creating it
//   on first use) and put the console input process on the player interface
// Leaf: ?InitModeConsole@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006344C0, 79 bytes, thiscall `ret 8`: CTBaseSingleton<CConsole>::Get inline (PClass 0x013CAA40 tested;
//   when null, operator new(0x9C) 0x00BFEA1A, CConsole::CConsole 0x009ECD80, CCountedPointer<CConsole>::Reset 0x00413520), the Active byte
//   (+0x78) set to 1 through the re-read PClass, then InputProcessConsole (+0x1F8)->AddToInterface(*PlayerInterface) (CAInputProcess slot 1).
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeConsole@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table initialiser
//   0x0121AF20 binds it (reloc_bindings.tsv). Init partner of the landed UninitModeConsole 0x00634510.
// Callees (bound): ??2@YAPAXI@Z, ??0CConsole@@QAE@XZ, ?Reset@?$CCountedPointer@VCConsole@@@@QAEXPAVCConsole@@@Z; the singleton word
//   ?PClass@?$CTBaseSingleton@VCConsole@@@@0V?$CCountedPointer@VCConsole@@@@A (private static; Ego_d).
// Model: engine/CConsole.h (: CTBaseSingleton<CConsole>, engine/CTBaseSingleton.h's inline Get) with the new opt-in
//   FABLE_RETAIL_CCONSOLE_ACTIVE (FableWin.pdb SetActive, one PDB: inline), engine/CPlayer.h, engine/CGamePlayerInterface.h (: CInputProcessManager),
//   engine/CInputProcessConsole.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLE_ACTIVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CConsole.h"
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessConsole.h"

void CPlayer::InitModeConsole(EPlayerMode mode, CProcessedInput* input)
{
    CConsole::Get().SetActive(true);
    InputProcessConsole->AddToInterface(*PlayerInterface);
}