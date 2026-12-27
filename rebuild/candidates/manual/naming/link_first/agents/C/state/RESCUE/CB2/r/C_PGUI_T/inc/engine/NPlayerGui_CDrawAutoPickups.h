#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWAUTOPICKUPS_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWAUTOPICKUPS_H
#include "engine/NPlayerGui_CDrawBase.h"
namespace NPlayerGui {
class CDrawAutoPickups : public CDrawBase {
public:
    CDrawAutoPickups(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators);   // 0x0064D36D
    void Update();                                                       // 0x00643EB1
};
}
#endif // FABLE_ENGINE_NPLAYERGUI_CDRAWAUTOPICKUPS_H
