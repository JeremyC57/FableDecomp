#ifdef FABLE_RETAIL_CDRAWBETTINGHUD_PASS30
#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWBETTINGHUD_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWBETTINGHUD_H

#include "engine/NPlayerGui_CDrawBase.h"

class CEnginePrimitivePrepareInfo;

namespace NPlayerGui {
class CDrawBettingHUD : public CDrawBase {
public:
#ifdef FABLE_RETAIL_CDRAWBETTINGHUD_CTOR   // opt-in (kit C_UITABLES_3): the constructor, Ego_r.pdb / FableWin.pdb
    CDrawBettingHUD(CPlayerGui&, std::vector<CDrawBase*>&);   // 0x0064E92C
#endif
    void Draw(const CEnginePrimitivePrepareInfo& info);
};
}

#endif
#endif
