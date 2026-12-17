// Leaf: ?SetMaxStamina@CTCHeroStats@@QAEXJ@Z
// CTCHeroStats::SetMaxStamina(long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A730, oracle length 35 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov edx,[esp+4] ; lea eax,[ecx+5Ch] ; mov [eax],edx ; mov edx,[ecx+90h] ; inc edx ; cmp [eax],edx ; jge A ; mov [eax],edx ; A: mov eax,[eax] ; cmp [ecx+58h],eax ; jle R ; mov [ecx+58h],eax ; R: ret 4
// Retail CTCHeroStats is 8 bytes smaller than Ego_r.pdb from the money block onward: the map
// and vector before it are each 4 bytes smaller in the shipped build (engine/CTCHeroStats.h:
// Stamina +0x60, MaxStamina +0x64, ExtraMaxStamina +0x98; retail stores hit +0x58/+0x5C/+0x90),
// so the three members are declared at their retail offsets here.
// MaxStamina is set, raised to at least ExtraMaxStamina+1, and Stamina is clamped to it.
//
// Lane feedback: byte-exact only as an inlined clamp helper taking `long&` under
// #pragma optimize("s",on) (the lander sweep applies it). The reference parameter is what stops
// VC7.1 forwarding the fresh store into the compare (retail re-reads MaxStamina through the
// `lea eax,[ecx+5Ch]` pointer), and the size pragma is what makes it address every access through
// that pointer. Writing the clamp inline on the members forwards the store and differs. MATCH["s"].
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CTCHeroStats.h"

static inline void ClampMin(long& value, long minimum)
{
    if (value < minimum)
        value = minimum;
}

void CTCHeroStats::SetMaxStamina(long max_stamina)
{
    // New ceiling, never below the bonus stamina + 1, and the current stamina is cut to fit.
    MaxStamina = max_stamina;
    ClampMin(MaxStamina, ExtraMaxStamina + 1);
    if (Stamina > MaxStamina)
        Stamina = MaxStamina;
}
