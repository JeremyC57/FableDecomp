#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWAUTOPICKUPS_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWAUTOPICKUPS_H
// NPlayerGui::CDrawAutoPickups (account C, 2026-12-27): derives from CDrawBase and adds no data (class records of Ego_r.pdb and FableWin.pdb), so it has
// the 0x28 bytes of CDrawBase in Fable.exe (the `new` in 0x0043B570). The functions are public
// in both PDBs; the override is slot 0 of the class table 0x0125A58C. Declarations only.
#include "engine/NPlayerGui_CDrawBase.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawAutoPickups : public CDrawBase {
public:
    CDrawAutoPickups(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators);   // 0x0064D36D
    virtual void ClearPrimitivesIfNecessary();                           // 0x0064440B
    void Draw(const CEnginePrimitivePrepareInfo& info);                  // 0x006443AC
    void Update();                                                       // 0x00643EB1
};
}
#endif // FABLE_ENGINE_NPLAYERGUI_CDRAWAUTOPICKUPS_H
