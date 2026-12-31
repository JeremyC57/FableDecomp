// CWorld::IsDiskSpaceForSaveGame() const
// Leaf: ?IsDiskSpaceForSaveGame@CWorld@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049D4B0, oracle length 47 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push ecx ; push ebx ; lea eax,[esp+4] ; push eax ; call CTBaseSingleton<CUserProfileManager>::Get ; mov ecx,eax ; call CUserProfileManager::GetDirectoryNameFromProfileName ; mov edx,eax ; mov ecx,96000h ; call IsRoomForFile ; lea ecx,[esp+4] ; mov bl,al ; call CWideString::~CWideString ; mov al,bl ; pop ebx ; pop ecx ; ret
// `this` is unused. Asks the profile manager singleton (0x0040D2A0, __fastcall) for the
// profile's save directory (0x004071C0, __fastcall, CWideString through a hidden pointer) and
// checks that 0x96000 (614,400) bytes are free there (IsRoomForFile @ 0x00999AB0, __fastcall:
// size in ecx, directory in edx). The directory string is destroyed after the result is saved.
//
// The directory is an unnamed temporary: a named local re-derives its address.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SAVEGAMESTATE
#define FABLE_RETAIL_CWORLD_SAVEDISKSPACE
#define FABLE_RETAIL_CAFILE_ISROOMFORFILE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_DIRECTORYNAME
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CUserProfileManager.h"
#include "engine/CWorld.h"

#define SAVE_GAME_RESERVED_BYTES 0x96000

bool CWorld::IsDiskSpaceForSaveGame() const
{
    // Is there room for a 600 KiB save in the profile's save directory? The directory string is
    // a temporary that lives until the full expression ends (destroyed after the space check).
    return CAFile::IsRoomForFile(SAVE_GAME_RESERVED_BYTES, CUserProfileManager::Get().GetDirectoryNameFromProfileName());
}