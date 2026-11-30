// CPlayer::InitialiseIfUninitialised()
// Leaf: ?InitialiseIfUninitialised@CPlayer@@QAEXXZ
// (Ego_r.pdb / FableWin.pdb ?InitialiseIfUninitialised@CPlayer@@QAEXXZ: the engine/CPlayer.h FABLE_RETAIL_PLAYER_INITIALISEIFUNINITIALISED
// declaration; the tail-called SetupInitialPlayerMode is the FABLE_RETAIL_PLAYER_SWITCHCHARACTERS one. NF551 moved the body off the
// CPlayer_Methods carrier onto the header class; InitialPlayerModeSet is the header's retail +0x216 member.)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00488A80, oracle length 45 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov al,[esi+216h] ; test al,al ; jne R ; mov eax,[esi+14h] ; mov ecx,[eax+28h] ; call <loading query> ; test al,al ; jne R ; mov byte ptr [esi+216h],1 ; mov ecx,esi ; pop esi ; jmp CPlayer::SetupInitialPlayerMode ; R: pop esi ; ret
// engine/CPlayer.h: +0x14 Component (CMainGameComponent*), InitialPlayerModeSet (PDB +0x21E, the header member at retail +0x216).
// The std::list PlayerModes (+0x210) is 8 bytes smaller in retail, so the flag is at +0x216,
// as the header asserts. Once the component's loader (+0x28 of the component)
// reports that nothing is still loading (0x004349E0, __fastcall, bool; its manifest label is a
// propagated name), the player marks itself initialised and sets up its initial mode
// (0x004887C0, manifest: CPlayer::SetupInitialPlayerMode, tail call).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INITIALISEIFUNINITIALISED
#define FABLE_RETAIL_PLAYER_SWITCHCHARACTERS
#include "engine/CPlayer.h"

struct CLoaderCalls {
    bool IsLoading();               // 0x004349E0
};

struct CMainGameComponentCalls {
    unsigned char _pad_0x00[0x28];
    CLoaderCalls* Loader;           // +0x28 (name inferred)
};

void CPlayer::InitialiseIfUninitialised()
{
    if (!InitialPlayerModeSet) {
        if (!reinterpret_cast<CMainGameComponentCalls*>(this->Component)->Loader->IsLoading()) {
            InitialPlayerModeSet = true;
            SetupInitialPlayerMode();
        }
    }
}