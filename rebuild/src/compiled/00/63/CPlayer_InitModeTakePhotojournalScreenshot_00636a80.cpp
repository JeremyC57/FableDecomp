// CPlayer::InitModeTakePhotojournalScreenshot(EPlayerMode mode, CProcessedInput* input) -- entering the photojournal-capture mode: close the
//   player GUI, open the player character's CTCPhotojournalCapture component, take the main input process off the interface and put the
//   photojournal-capture input process on it
// Leaf: ?InitModeTakePhotojournalScreenshot@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00636A80, 116 bytes, thiscall `ret 8`: CPlayerGui::Close(false) 0x00438400 on the singleton (PClass
//   0x013B8790), GetPItem 0x00A01B50 on PlayerCharacter (+0x34), the expanded GetTC (TC 0x10E: bit 0x4000 of +0x40, LowerBound 0x0040F020,
//   the end-or-greater choice; the out pointer starts null, `xor esi,esi`), OpenPhotojournalCapture 0x0055DDF0, RemoveFromInterface
//   0x00A0D2D0 on InputProcessMain (+0x100), then AddToInterface (slot 1) of InputProcessPhotojournalCapture (+0x200) on PlayerInterface (+0x0C).
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeTakePhotojournalScreenshot@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer
//   mode-table initialiser 0x0121AF20 binds it (reloc_bindings.tsv).
// Callee 0x0055DDF0: Ego_r.pdb ?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ (its 9-byte body: DiscardScreenShot +0x10 = false,
//   `jmp` CreateScreen 0x0055DC00; Ego_r donor order, one PDB); landed under a free stand-in (agent DEF NAME_FIXES.tsv: this row WAITS on
//   that respell); declared by the add-only opt-in
//   FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_OPENPHOTOJOURNALCAPTURE (agent DEF).
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES), engine/CPlayerGui.h (_CLOSE), engine/CThing.h GetTC
//   (FABLE_RETAIL_CTHING_GETTC_EXPANDED), engine/CTCPhotojournalCapture.h, engine/CAInputProcess.h RemoveFromInterface / AddToInterface.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_OPENPHOTOJOURNALCAPTURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CLOSE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPhotojournalCapture.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessMain.h"
#include "engine/CInputProcessPhotojournalCapture.h"

void CPlayer::InitModeTakePhotojournalScreenshot(EPlayerMode mode, CProcessedInput* input)
{
    CPlayerGui::Get().Close(false);
    CTCPhotojournalCapture* capture = 0;
    PlayerCharacter->GetTC(TCI_PHOTOJOURNAL_CAPTURE, &capture);
    capture->OpenPhotojournalCapture();
    InputProcessMain->RemoveFromInterface();
    InputProcessPhotojournalCapture->AddToInterface(*PlayerInterface);
}