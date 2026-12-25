#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWSCREENFADE_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWSCREENFADE_H
// NPlayerGui::CDrawScreenFade, class record of Ego_r.pdb and FableWin.pdb: base CDrawBase (0x28 bytes in retail, 0x2c in the PDBs: the list of handles
// is STLport's 12 bytes, not 16). The destructor and the copy constructor are the compiler's own in both PDBs and are not declared here.
#include "engine/NPlayerGui_CDrawBase.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawScreenFade : public CDrawBase {
public:
    CDrawScreenFade(CPlayerGui&, std::vector<CDrawBase*>&);    // 0x0064E8DC
    void Draw(const CEnginePrimitivePrepareInfo& info);
private:
    bool DrawnFullFadeOut;                                               // +0x28
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawScreenFade) == 0x2c);
#endif
