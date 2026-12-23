// Leaf: ?QuitMidGame@CTCTavernGame@@UAEXXZ
// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CEnginePrimitivePrepareInfo; class CInputEvent; class CInputProcessTavernGame; class CPersistContext; class CProcessedInput; class CWideString; enum ETCInterfaceType;
class CTCTavernGame : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessTavernGame *);
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void NewGame();
    virtual void NewRound();
    virtual void EndRound();
    virtual void QuitMidGame();
    virtual void Greeting();
    virtual void Options();
    virtual void Instructions();
    virtual void Betting();
    virtual void ReactionAndPayout();
    virtual bool UpdateValues();
    virtual void Farewell();
    virtual CWideString GetWinPhrase();
    virtual CWideString GetBestScore() = 0;
    virtual CWideString GetCurrentScore() = 0;
    virtual CWideString GetRequiredScore() = 0;
    virtual CWideString GetAdditionalInfo();
    virtual CWideString GetBet();
    virtual CWideString GetPlayersMoney();
    virtual CWideString GetTotalWinnings();
    virtual void DrawBetAndMoney(const CEnginePrimitivePrepareInfo &, float, float, float, float, float, float);
 public:  };
void CTCTavernGame::QuitMidGame()
{}
