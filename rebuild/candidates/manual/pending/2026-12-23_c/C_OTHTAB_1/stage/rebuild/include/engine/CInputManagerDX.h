#ifndef FABLE_ENGINE_CINPUTMANAGERDX_H
#define FABLE_ENGINE_CINPUTMANAGERDX_H
// CInputManagerDX : CInputManager, 0x84 bytes, class table 0x0129D620. Ego_r.pdb and FableWin.pdb: constructor and destructor written and public, one member of
// its own, DInput (protected), at +0x90 in Ego_r.pdb and at +0x80 in Fable.exe (0x00AB6513 reads it there; CInputManager is 0x80 bytes in Fable.exe).
#include "rebuild_abi.h"
#include "engine/CInputManager.h"
struct IDirectInput8W;
class CInputManagerInit;
class CInputManagerDX : public CInputManager {
public:
    CInputManagerDX(const CInputManagerInit& init, bool exclusive);      // 0x00A60050
    virtual ~CInputManagerDX();                                          // slot 0  0x00A601E0
    IDirectInput8W* GetDInput() { return DInput; }                       // ?GetDInput@CInputManagerDX@@QAEPAUIDirectInput8W@@XZ (FableWin.pdb)
protected:
    IDirectInput8W* DInput;                                              // +0x80
};
FABLE_STATIC_ASSERT(sizeof(CInputManagerDX) == 0x84);
#endif // FABLE_ENGINE_CINPUTMANAGERDX_H
