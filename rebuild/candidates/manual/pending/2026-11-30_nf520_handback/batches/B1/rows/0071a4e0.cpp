// NTCScriptedControl::CActionTalkToThing::GetActionName() -- the scripted action's name for logging: "CActionTalkToThing"
// Leaf: ?GetActionName@CActionTalkToThing@NTCScriptedControl@@UBE?AVCCharString@@XZ
// Name fix (NF520, 2026-11-30; HP25 SLOT_NAME_FIXES same_scope, RHP25-5): was the stand-in self
//   ?GetActionName@CActionTalkToThing@NTCScriptedControl@@QAE?AVCCharString@@XZ (non-virtual, non-const). Ego_r.pdb + FableWin.pdb
//   ?GetActionName@CActionTalkToThing@NTCScriptedControl@@UBE?AVCCharString@@XZ; retail vftable 0x012659C8 slot 4 = this address
//   (rtti-vtables-full.tsv, the only vftable holding it); the landed vftable emitter 0x00717D40 binds that spelling at its slot 4. Local
//   model: `virtual ... const`; the unreferenced pointer-sized stand-in field `dummy` at +0 gives way to the vfptr (R488-2: sizeof 4 = 4,
//   no kept field). The body never reads `this`.
// Renamed (fistp pass, 2026-10-24) from NTCScriptedControl::CActionDoCreatureAction::GetActionName @ 00/71/CActionDoCreatureAction_GetActionName_0071a4e0.cpp: vtable slot 4 of NTCScriptedControl::CActionTalkToThing (the slot CActionDoCreatureAction::GetActionName occupies, Ego_r.pdb); the returned literal is the class name "CActionTalkToThing"
// (was: NTCScriptedControl::CActionTalkToThing::GetActionName @ 0071a4e0)
// __fastcall, returns CCharString BY VALUE (hidden return pointer).
// Retail: push esi; esi=[esp+8]=hidden ret buf; push -1; push 0x12659e4;
//         mov ecx,esi; call CCharString(const char*,long); mov eax,esi; pop esi; ret 4.

class CCharString { public:
    char* p;
    CCharString(const char* s, long len);
};

namespace NTCScriptedControl {
class CActionTalkToThing {
public:
    virtual CCharString GetActionName() const;
};
}

CCharString NTCScriptedControl::CActionTalkToThing::GetActionName() const
{
    return CCharString("CActionTalkToThing", -1);
}
