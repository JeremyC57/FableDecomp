// NUISystem::CObserver::SetPreventObserving(bool) -- store the flag that suspends event observation
// Leaf: ?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z
// Retail 0x0041C580: `mov al,[esp+4] ; mov [ecx+10h],al ; ret 4`. CObserver vftable slot 7 (Ego_r + FableWin); the bool is
// CObserver::PreventObservation (+0x10, engine/NUISystem_CComponent.h). PRIORITY def20 (DEF19): was the row-local stand-in
// `T::Set(char)` (?Set@T@@QAEXD@Z) over a padded struct; the catalog name was the stand-in `vfunc_7`.
#include "engine/NUISystem_CComponent.h"
void NUISystem::CObserver::SetPreventObserving(bool prevent) { PreventObservation = prevent; }
