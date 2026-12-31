// CTCInGameMenu::GetFileNameList(std::vector<CWideString>& names) -- copy the list of save file names
// Leaf: ?GetFileNameList@CTCInGameMenu@@QAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047E186, thiscall, `ret 4`.
// Name: all three PDB name sets. It assigns the vector at +0x28 (FileNames) through vector<CWideString>::operator= 0x00433DF0; its caller 0x0062CE60 takes the
//   object by the interface 198 (TCI_IN_GAME_MENU).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // vector<CWideString>::operator= is called out of line
#define FABLE_RETAIL_CTCINGAMEMENU_GETFILENAMELIST_ONE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCInGameMenu.h"
void CTCInGameMenu::GetFileNameList(std::vector<CWideString>& names)
{
    names = *(const std::vector<CWideString>*)FileNames;   // +0x28, opaque bytes in this mode of the header
}
