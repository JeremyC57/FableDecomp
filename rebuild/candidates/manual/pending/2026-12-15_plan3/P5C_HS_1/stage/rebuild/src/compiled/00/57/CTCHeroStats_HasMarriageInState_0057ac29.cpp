// Leaf: ?HasMarriageInState@CTCHeroStats@@ABE_NW4EMarriageState@@@Z
// CTCHeroStats::HasMarriageInState(EMarriageState)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AC29, oracle length 34 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov ecx,[ecx+1D8h] ; mov eax,[ecx] ; jmp C ; L: mov edx,[eax+18h] ; cmp edx,[esp+4] ; je T ; mov eax,[eax] ; C: cmp eax,ecx ; jne L ; xor al,al ; ret 4 ; T: mov al,1 ; jmp <ret 4>
// Same retail list as GetNumberOfCurrentSpouses (+0x1D8, PDB +0x1F0). True when any marriage
// record is in the requested EMarriageState.
// Layout note: in the shipped binary a std::vector / CArray / map / set / CVectorMap is 4 bytes
// smaller than in Ego_r.pdb (the editor build carries an extra word per container) and a
// std::list is 8 bytes smaller (retail keeps only the head pointer; the PDB list is 0xC bytes).
// A retail std::vector is {first, last, end} with `first` at +0. Members after such containers
// therefore sit earlier than the generated engine header says: 4 bytes per vector/map/set/CArray
// and 8 bytes per list that precede them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)

bool CTCHeroStats::HasMarriageInState(EMarriageState state) const
{
    for (std::list<CHeroMarriageInfo>::const_iterator it = Marriages.begin(); it != Marriages.end(); ++it) {
        if (it->State == state)
            return true;
    }
    return false;
}
