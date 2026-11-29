// CTCHighlightItem::OnSetInLimbo(bool) -- calls the member method @ 0x0077CCA0 when the flag argument is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CDD0, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov al, byte ptr [esp + 4] ; test al, al ; je 0x77cddd ; call 0x77cca0 ; ret 4
// Tiny-body shape `UpdateIf` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCHighlightItem stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

struct CTCHighlightItem : public CTCBase  {
    protected: void DoStopRunning(); public:                         // 0x0077CCA0; NF296: PDB name, was Update
    void OnSetInLimbo(bool enable);
};

void CTCHighlightItem::OnSetInLimbo(bool enable)
{
    if (enable)
        DoStopRunning();
}