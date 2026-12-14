// CVirtualPlayer::Finish() -- stores 3 at +0x10 and 0 at +0x8
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C35450, oracle length 15 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov dword ptr [ecx + 0x10], 3 ; mov dword ptr [ecx + 8], 0 ; ret 
// Tiny-body shape `ResetPair` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c35450 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Finish@CVirtualPlayer@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: CVirtualPlayer slot in the table installed by the sound event constructor.
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::Finish() { Phase = Finished; LoopsRemaining = 0; }
