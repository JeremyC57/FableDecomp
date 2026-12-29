// CInputEventPackage::~CInputEventPackage() -- destroys the events of a recorded package, front to back, and frees their block
// Leaf: ??1CInputEventPackage@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6A70, 49 bytes, thiscall, plain `ret`.
// Name: FableWin.pdb (lib_input_manager.obj) and Ego_d.pdb. The class writes no destructor, so this is the implicit one: Events (+0x00) is the only member
// with something to destroy. Its one caller in Fable.exe is CInputManager::LoadAllEventPackages 0x009F5D70 (0x009F5DDB), for its local package.
// Callees: CInputEvent::~CInputEvent 0x00A03B30 for each element (0x34 bytes), free 0x00BFEA14 for a block that is not null.
// Flags: none
// Thin row: the file of 0x009F5D70 emits it.
#include "../src/compiled/00/9f/CInputManager_LoadAllEventPackages_009f5d70.cpp"
