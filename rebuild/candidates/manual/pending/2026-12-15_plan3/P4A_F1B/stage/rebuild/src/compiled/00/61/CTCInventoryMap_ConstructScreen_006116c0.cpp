// CTCInventoryMap::ConstructScreen(NUISystem::CComponent*) -- slot 77 of the map screen: builds the map list under the given parent
//   component with the two trailing options cleared and returns it
// Leaf: ?ConstructScreen@CTCInventoryMap@@UAEPAVCComponent@NUISystem@@PAV23@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006116C0, 17 bytes (+15 int3). rtti-vtables: CTCInventoryMap primary
// vtable 0x01257A9C slot 77 (the only reference).
// Callee: CTCInventoryMap::BuildMapTeleportUI-labelled builder @ 0x0060C900 (`ret 0Ch`: three dword arguments, a 0x298-byte
//         frame; label from the manifest, treated as a hint).
//
// Shape: `mov eax,[esp+4] ; push 0 ; push 0 ; push eax ; call ; ret 4` -- a void forwarder that cannot tail-jump
// (the callee pops three slots, the caller one); the argument is loaded before the constant pushes. The method's real
// name is unknown (catalog label kept); the two trailing arguments are modelled as bools. Local model.
// Name fix (agentNF36 2026-11-16): the callee is ?ConstructMapList@CTCInventoryMap@@QAEPAVCComponent@NUISystem@@PAV23@_NPA_N@Z (Ego_r.pdb +
// FableWin.pdb). P4A_F1B: this row takes its own Ego_r + FableWin spelling, virtual ConstructScreen(CComponent*) returning the
//   component (RTTI slot 77); eax is the callee's result, returned straight through.
namespace NUISystem { class CComponent; }
class CTCInventoryMap { public:
    NUISystem::CComponent* ConstructMapList(NUISystem::CComponent* parent, bool pc, bool* built);   // 0x0060C900
    virtual NUISystem::CComponent* ConstructScreen(NUISystem::CComponent* parent);
};

NUISystem::CComponent* CTCInventoryMap::ConstructScreen(NUISystem::CComponent* parent)
{
    return ConstructMapList(parent, false, 0);
}