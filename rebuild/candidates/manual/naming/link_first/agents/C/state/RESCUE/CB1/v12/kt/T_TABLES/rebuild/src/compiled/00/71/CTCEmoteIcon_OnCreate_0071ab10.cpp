// CTCEmoteIcon::OnCreate() -- stores 0 at +0xc and 2 at +0x1c
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071AB10, oracle length 15 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov dword ptr [ecx + 0xc], 0 ; mov dword ptr [ecx + 0x1c], 2 ; ret 
// Tiny-body shape `ResetPair` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCEmoteIcon stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCEmoteIcon : public CTCBase  { public:
    long m_first;                          // +0xc
    unsigned char _pad2[0xc];
    long m_second;                          // +0x1c
    void OnCreate();
};

void CTCEmoteIcon::OnCreate()
{
    m_first = 0;
    m_second = 2;
}