// CCodeSectionManager::SetEnableSectionLoading(bool enable) -- switch code-section loading on or off
// Leaf: ?SetEnableSectionLoading@CCodeSectionManager@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F0140, 10 bytes, thiscall: `mov al,[esp+4] ; mov [ecx+28h],al ; ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?SetEnableSectionLoading@CCodeSectionManager@@QAEX_N@Z (Ego_r 0x00B42310, first of the
//   CCodeSectionManager members ahead of GetSectionsRegisteredCount 0x00B42320, as retail's run 0x009F0140.. ahead of the ctor 0x009F0320);
//   the body stores SectionLoadingEnabled (+0x28, engine/CCodeSectionManager.h, Ego_r layout, sizeof 0x2C). Caller:
//   GConsoleEnableCodeSectionLoading 0x00413880 (kit MC1_GCONSOLE_1).
// Respell (kit MC1_GCONSOLE_1): was the placeholder `?M@C_009f0140@@QAEXE@Z` on a local struct (manifest
//   _global::SetMember_byte0x28_009f0140, earlier CTCPhysicsNavigator::EnableNavigator); no landed object bound the old spelling.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCODESECTIONMANAGER_SETENABLESECTIONLOADING
#include "fable_string.h"
#include "engine/CCodeSectionManager.h"

void CCodeSectionManager::SetEnableSectionLoading(bool enable)
{
    SectionLoadingEnabled = enable;
}
