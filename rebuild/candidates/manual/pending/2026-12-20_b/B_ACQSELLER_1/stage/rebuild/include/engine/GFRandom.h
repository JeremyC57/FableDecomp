#ifndef FABLE_ENGINE_GFRANDOM_H
#define FABLE_ENGINE_GFRANDOM_H
#include "rebuild_abi.h"
#include "fable_compiler.h"
// Ego_r.pdb ?GFROR13@@YIJK@Z (out of line, retail 0x00497890: rotate right by 13) and ?GFRandom@@YIKKPAK@Z (Ego_r 0x004183C0; inline
// in the retail rows that use it: the seed stepped by *0x24A1 + 0x24DF, rotated, then the remainder by the range, 0 for a zero range --
// the body the landed 0x005472A0 GFRandomNoRepeat and 0x007FEDE0 expand). Created the same day by chunk 1014 (0x00929FC0 draft) and
// Codex pass 18; this is Codex's statement order, the spelling that matched 0x008E7F80.
long FABLE_FASTCALL GFROR13(unsigned long value);                    // 0x00497890
#ifdef FABLE_RETAIL_GFRANDOM_OUTOFLINE
// NF76 per-TU opt-in (row 0x006D53C0 CTCFollowed::FrameUpdate): the same function called out of line, as that TU does (`mov edx,ebx ;
// mov ecx,eax ; call 0x004CDAE0` at 0x006D5638; Ego_r.pdb ?GFRandom@@YIKKPAK@Z, the spelling landed 0x0057B9D7 binds). Declaration only.
unsigned long FABLE_FASTCALL GFRandom(unsigned long range, unsigned long* seed);    // 0x004CDAE0
#else
inline unsigned long FABLE_FASTCALL GFRandom(unsigned long range, unsigned long* seed)
{
    *seed *= 0x24a1;
    *seed += 0x24df;
    *seed = GFROR13(*seed);
#if defined(FABLE_RETAIL_GFRANDOM_RESULT_LOCAL)
    // Opt-in (row 0x009C9280 NGameText::CDataBank::GetTextEntryFromGroup): the same body with the remainder in a zero-initialised
    // result; inlined there, VC7.1 then clears edx before the range test and divides into it (`xor edx,edx ; test ebp,ebp ;
    // mov [seed],eax ; je ; div ebp`, 0x009C94AD..0x009C94B9) instead of a separate `xor reg,reg` arm for the zero range.
    unsigned long result = 0;
    if (range)
        result = *seed % range;
    return result;
#elif defined(FABLE_RETAIL_GFRANDOM_RESULT_ARMS)
    // Opt-in (B3 link-first, row 0x0091A9B0 CAIStateGroup_WorkBase<CAIStateGroupBase>::AcquireSeller): the remainder assigned to a
    // result in two arms; inlined there, VC7.1 then moves it into the caller's index register in its own arm (`xor edx,edx ; div ebx ;
    // mov ecx,edx ; jmp` / `xor ecx,ecx`, 0x0091AAD0..0x0091AAD8) instead of keeping the index in edx.
    unsigned long result;
    if (range)
        result = *seed % range;
    else
        result = 0;
    return result;
#else
    if (range)
        return *seed % range;
    return 0;
#endif
}
#endif
#endif
