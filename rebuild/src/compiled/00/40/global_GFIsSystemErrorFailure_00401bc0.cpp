// GFIsSystemErrorFailure(ESystemCode code) -- true for the system start-up errors that are fatal (display, window, drive, mouse, input, render, debug, system manager)
// Leaf: ?GFIsSystemErrorFailure@@YI_NW4ESystemCode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401BC0, 50 bytes incl. its switch tables: `lea eax,[ecx-2] ; cmp eax,0Dh ; ja false ;
//   movzx eax,byte ptr [eax+401BE4h] ; jmp [eax*4+401BDCh]`, true `mov al,1 ; ret`, false `xor al,al ; ret`; the two-entry jump table
//   0x00401BDC (true 0x00401BD6, false 0x00401BD9) and the 14-entry index table 0x00401BE4 for codes 2..15: 0 1 0 0 1 1 1 1 0 1 0 0 0 0.
// Jump table checked by hand (vland grades this row RELOC_UNCHECKED: the tables sit in the same block): retail +0x1C/+0x20 = 0x00401BD6 / 0x00401BD9
//   = ours ($L929 +0x16 / $L926 +0x19); the movzx and jmp operands 0x00401BE4 / 0x00401BDC = ours ($L948 +0x24 / $L949 +0x1C); the 14 index bytes
//   at +0x24 are identical (objdump of the graded object against the retail bytes).
// Identity: Ego_r.pdb + FableWin.pdb ?GFIsSystemErrorFailure@@YI_NW4ESystemCode@@@Z; the landed GFMain 0x00402510 calls it (reloc_bindings.tsv).
// Cases: index 0 (true) = SYS_ERROR_INIT_DISPLAY_MANAGER 2, _WINDOW 4, _DRIVE_MANAGER 5, _MOUSE 10, _INPUT_MANAGER 12, _RENDER_MANAGER 13,
//   _DEBUG_MANAGER 14, _SYSTEM_MANAGER 15 (engine/CSystemManager.h, the PDB enum); every other code is not a failure.
// Declaration: as GFMain 0x00402510 declares it (no shared header declares it).
#define FABLE_RETAIL_CSYSTEMMANAGER
#include "fable_compiler.h"
#include "engine/CSystemManager.h"

bool __fastcall GFIsSystemErrorFailure(ESystemCode code)
{
    switch (code) {
    case SYS_ERROR_INIT_DISPLAY_MANAGER:
    case SYS_ERROR_INIT_WINDOW:
    case SYS_ERROR_INIT_DRIVE_MANAGER:
    case SYS_ERROR_INIT_MOUSE:
    case SYS_ERROR_INIT_INPUT_MANAGER:
    case SYS_ERROR_INIT_RENDER_MANAGER:
    case SYS_ERROR_INIT_DEBUG_MANAGER:
    case SYS_ERROR_INIT_SYSTEM_MANAGER:
        return true;
    }
    return false;
}