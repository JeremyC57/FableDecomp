#ifndef FABLE_ENGINE_CGETMAXCOMBOSTAGE_H
#define FABLE_ENGINE_CGETMAXCOMBOSTAGE_H
// CGetMaxComboStage (rows 0x00733910 CTCCombat::GetComboMaxStage and 0x00733950 CTCCombat::HasAppropriateFollowingCombo): the functor of
// tc_combat.cpp for std::for_each over the animations of a creature: the highest stage of one combo chain. FableWin.pdb has the constructor
// (0x024FE210), GetResult (0x024FE240) and operator() (0x0250E500); Ego_r.pdb has the layout (8 bytes: MaxStage +0x00, CurrentID +0x04).
// Fable.exe has the constructor and GetResult expanded; -777 stands for "no stage found" (0x0073392D, 0x00733942).
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CAnimationEntry;

class CGetMaxComboStage {
public:
    CGetMaxComboStage(long combo_id) : MaxStage(-777), CurrentID(combo_id) { }
    long GetResult() const { return MaxStage; }
    void operator()(const std::pair<unsigned long, CAnimationEntry>& entry);
private:
    long MaxStage;                                           // +0x00
    long CurrentID;                                          // +0x04
};
FABLE_STATIC_ASSERT(sizeof(CGetMaxComboStage) == 8);
#endif // FABLE_ENGINE_CGETMAXCOMBOSTAGE_H
