#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWMOUSECURSOR_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWMOUSECURSOR_H
// NPlayerGui::CDrawMouseCursor, class record of Ego_r.pdb and FableWin.pdb: base CDrawBase (0x28 bytes in retail, 0x2c in the PDBs: the list of handles
// is STLport's 12 bytes, not 16). The destructor and the copy constructor are the compiler's own in both PDBs and are not declared here.
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/C2DVector.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawMouseCursor : public CDrawBase {
public:
    CDrawMouseCursor(CPlayerGui&, std::vector<CDrawBase*>&);    // 0x00658240
    void Draw(const CEnginePrimitivePrepareInfo& info);
    void MoveCursor(const C2DVector& pos);
private:
    C2DVector Pos;                                                       // +0x28
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawMouseCursor) == 0x30);
#endif
