#ifndef FABLE_ENGINE_CCONSOLEVARIABLE_H
#define FABLE_ENGINE_CCONSOLEVARIABLE_H
// NEW header (wfb1 / wfh4, 2026-12-01; rows 0x00413780 ??_GCConsoleVariable, 0x00413700 GetTypeAsString). CConsoleVariable : CConsoleInputBase -- a
// console variable bound to a typed reference. RTTI .?AVCConsoleVariable@@ : CConsoleInputBase, vtable 0x0122E5C8 (??_7CConsoleVariable@@6B@, Ego_d
// name set): slot 0 the scalar deleting destructor 0x00413780 (FableWin.pdb ??_GCConsoleVariable@@UAEPAXI@Z, one PDB set; the destructor is left
// implicit: retail's body is the inline base destructor alone), 1 ProcessCommandLine 0x009EC430, 2 GetFormattedName 0x009EA490, 3 GetTypeAsString
// 0x00413700, 4 GetHelp 0x009EA3C0 (Ego_r.pdb + FableWin.pdb ?ProcessCommandLine@CConsoleVariable@@EAE_NABVCCharString@@AAVCConsole@@@Z,
// ?GetFormattedName@..EBE?AVCCharString@@XZ, ?GetTypeAsString@..EBE?AVCCharString@@XZ, ?GetHelp@..EAE?AVCCharString@@XZ: private virtual).
// Layout: Ego_r.pdb sizeof 16: CConsoleInputBase (vptr, Name +0x04), Var +0x08 (CGenericVarRef, 8 bytes: Type + a pointer union).
// Needs FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29 (the polymorphic CConsoleInputBase of engine/CConsoleCommandBase.h).
#include "rebuild_abi.h"
#include "engine/CConsoleCommandBase.h"
class CConsoleVariable : public CConsoleInputBase {
private:
    virtual bool ProcessCommandLine(const CCharString&, CConsole&);      // slot 1 0x009EC430
    virtual CCharString GetFormattedName() const;                        // slot 2 0x009EA490
    virtual CCharString GetTypeAsString() const;                         // slot 3 0x00413700
    virtual CCharString GetHelp();                                       // slot 4 0x009EA3C0
    unsigned char Var[0x8];                                              // +0x08 CGenericVarRef
};
FABLE_STATIC_ASSERT(sizeof(CConsoleVariable) == 0x10);
#endif // FABLE_ENGINE_CCONSOLEVARIABLE_H
