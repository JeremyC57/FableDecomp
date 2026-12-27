// CFrontEndManager::Update(float dt) -- per-frame front-end update: unpause the file installer two seconds after a pause, pop the virtual-keyboard screen once it finishes, act on a finished profile-name entry (load an existing profile, create a new one, or go to the profile screen), update every screen component, and retire finished fade / message / load-game components
// Leaf: ?Update@CFrontEndManager@NUISystem@@QAEXM@Z
// Flags: /O2 /Oy /W3 /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00599E3F, 1017 bytes, ebp frame, `ret 4`.
// NF76 port (2026-11-17): self is Ego_r.pdb 0x0060680C ?Update@CFrontEndManager@NUISystem@@QAEXM@Z (queue q10441; the landed self was the
//   namespace-less ?Update@CFrontEndManager@@QAEXM@Z on a local model). On engine/CFrontEndManager.h's full-layout branch with the
//   opt-ins CFRONTENDMANAGER_UPDATE and _VIRTUALKEYBOARD (LaunchVirtualKeyboard,
//   GotoNextScreen, CreateNewProfile), STLP_STACK_TOP_POP (stack top/pop over the out-of-line deque back 0x0059B039 / pop_back 0x0059AEE5),
//   CTBASESINGLETON_ISALLOCATED / _GET_DECL (CTBaseSingleton<CFileInstaller>), CVIRTUALKEYBOARD_INLINE_STATE (IsDone / WasCanceled),
//   CNEWFRONTENDGAMECOMPONENT_STARTGAME (StartGame inline, LoadGame). The made-up EnableInput is the header's
//   ?CloseVirtualKeyboard@CFrontEndManager@NUISystem@@QAEX_N@Z 0x00594FA9 (queue q10440); the component virtuals are the header's
//   ChangedState (slot 49), GetColour (slot 14), ChangeState (slot 48), Update (slot 1), CObserver::ObserveAllEvents; the UI manager's
//   AddObserver / GetMiscThingsDef / PlaySoundW (CManager vtable 0x01230134 slots 2 / 42 / 40) with CUIMiscThingsDef SoundForward / SoundBack.
//   Locals as Ego_d.pdb names them (fTime, cur_time, time_elapsed, time_for_installation, iter, previousProfile, strProfile,
//   profile_names, it, profileCreated).
// Unit: compiled from the source of 0x00596CCE (ui_frontend_manager.obj), which holds this function (Option S).
#include "../src/compiled/00/59/NUISystemCFrontEndManager_RefreshAvailableProfiles_00596cce.cpp"
