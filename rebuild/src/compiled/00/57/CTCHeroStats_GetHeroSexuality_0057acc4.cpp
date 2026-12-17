// Leaf: ?GetHeroSexuality@CTCHeroStats@@QBE?AW4EHeroSexuality@@XZ
// CTCHeroStats::GetHeroSexuality() const -- classifies the hero from scripted sex and current marriages: 0 none, 1 straight, 2 bisexual, 3 gay
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057ACC4, 89 bytes.
//
// Shape: two byte flags seeded from HadScriptedSex (+0x158, al) and HadScriptedGaySex (+0x159, bl); the marriage list
// walk (`jmp` to the bottom test) checks the state against 1, 3, 2, 4 in that order (an `||` chain, not a switch) and
// sets the gay flag for a gay marriage, the straight flag otherwise. The result is two ternaries on the straight flag:
// without the gay flag `straight ? 1 : 0` (`xor ecx,ecx ; test al,al ; setne cl`), with it `straight ? 2 : 3`
// (`neg al ; sbb eax,eax ; add eax,3`); the no-gay case is tested first (`if (!gay)`: `if (gay)` swaps the blocks).
// Layout: retail CTCHeroStats sits 0x14 below the PDB here: HadScriptedSex +0x158 (PDB +0x16C), HadScriptedGaySex +0x159
// (PDB +0x16D), Marriages +0x1D8 (PDB +0x1F0); marriage node: State +0x18, GayMarriage +0x1C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)

EHeroSexuality CTCHeroStats::GetHeroSexuality() const
{
    bool straight = HadScriptedSex;
    bool gay = HadScriptedGaySex;
    for (std::list<CHeroMarriageInfo>::const_iterator it = Marriages.begin(); it != Marriages.end(); ++it) {
        EMarriageState state = it->State;
        if (state == 1 || state == 3 || state == 2 || state == 4) {
            if (it->GayMarriage)
                gay = true;
            else
                straight = true;
        }
    }
    if (!gay)
        return (EHeroSexuality)(straight ? 1 : 0);
    return (EHeroSexuality)(straight ? 2 : 3);
}
