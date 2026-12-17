// NCreatureAction::CActionEventSound::Dispatch(CCreatureActionBase& action) -- the sound action event's dispatch: in the retail build it only builds and destroys two empty CCharString locals (the playback that used them is compiled out)
// Leaf: ?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00870C50, length 43 bytes (+ int3 padding), `ret 4`. Identity: vtable
// 0x0125C11C (NCreatureAction::CActionEventSound, rtti-vtables.tsv) slot 1 -- the Dispatch(const CActionEventContext&) slot
// of the CActionEvent family (landed CActionEventCameraShake::Dispatch 0x00871250, Explosion 0x008717A0, AddObject
// 0x008718B0, RemoveObject 0x00871A10). The manifest label `_Dest_val<allocator<CMacro>,CMacro>` is propagated and wrong.
// Callees: CCharString::CCharString() @ 0x0099E4B0 (x2), CCharString::~CCharString() @ 0x0099EAE0 (x2).
// Shape: `this` and the context are unused; two locals in an 8-byte frame (`sub esp,8`), the first declared at [esp+4],
// constructed in order and destroyed in reverse.
// P4A_R11B5: the PDB signature (Ego_r + FableWin ?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z; R11b + R11c: vftable
//   0x0125C11C slot 1, common base NCreatureAction::CActionEventBase slot 1 = _purecall, sibling anchor 0x00871A10
//   ?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z); was the stand-in QAEXABUCActionEventContext@2@@Z.
class CCharString {
public:
    void* PStringData;
    CCharString();                                           // 0x0099E4B0
    ~CCharString();                                          // 0x0099EAE0
};

class CCreatureActionBase;

namespace NCreatureAction {

class CActionEventSound {                                    // vtable 0x0125C11C
public:
    virtual void v00();
    virtual void Dispatch(CCreatureActionBase& action);      // slot 1
};

void CActionEventSound::Dispatch(CCreatureActionBase& /*action*/)
{
    CCharString soundName;
    CCharString boneName;
}
}