// Leaf: ?GetNumberOfCurrentSpouses@CTCHeroStats@@QBEJXZ
// CTCHeroStats::GetNumberOfCurrentSpouses()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AD1D, oracle length 47 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov edx,[ecx+1D8h] ; mov ecx,[edx] ; xor eax,eax ; cmp ecx,edx ; je R ; push esi ; L: mov esi,[ecx+18h] ; cmp esi,1 ; je I ; cmp esi,3 ; je I ; cmp esi,2 ; je I ; cmp esi,4 ; jne N ; I: inc eax ; N: mov ecx,[ecx] ; cmp ecx,edx ; jne L ; pop esi ; R: ret
// engine/CTCHeroStats.h (PDB): +0x1F0 std::list<CHeroMarriageInfo> Marriages; six std containers
// precede it, each 4 bytes smaller in retail, so the list head is at +0x1D8. Counts the marriages
// whose EMarriageState is one of the "current" states 1..4 (tested in the order 1, 3, 2, 4).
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
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)

long CTCHeroStats::GetNumberOfCurrentSpouses() const
{
    long count = 0;
    for (std::list<CHeroMarriageInfo>::const_iterator it = Marriages.begin(); it != Marriages.end(); ++it) {
        EMarriageState state = it->State;
        if (state == 1 || state == 3 || state == 2 || state == 4)
            ++count;
    }
    return count;
}
