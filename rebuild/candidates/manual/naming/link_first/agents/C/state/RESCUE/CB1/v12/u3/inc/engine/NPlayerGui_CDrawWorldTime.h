#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWWORLDTIME_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWWORLDTIME_H
// NPlayerGui::CDrawWorldTime, class record of Ego_r.pdb and FableWin.pdb: base CDrawBase (0x28 bytes in retail, 0x2c in the PDBs: the list of handles
// is STLport's 12 bytes, not 16). The destructor and the copy constructor are the compiler's own in both PDBs and are not declared here.
#include "engine/NPlayerGui_CDrawBase.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawWorldTime : public CDrawBase {
public:
    CDrawWorldTime(CPlayerGui&, std::vector<CDrawBase*>&);    // 0x006542F7
    void Draw(const CEnginePrimitivePrepareInfo& info);
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawWorldTime) == 0x28);
#endif
