// Leaf: ?AllowPriorityOverlap@CAIStateGroup_MinionSitAtHome@@UAE_NXZ
// Size mode: 0x008FF36C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CAIStateGroup_MinionSitAtHome { public: virtual bool AllowPriorityOverlap(); };
bool CAIStateGroup_MinionSitAtHome::AllowPriorityOverlap()
{
    return true;
}
// Flatten route (flatten_pilot v4, NF324): CAIStateGroup_MinionSitAtHome_AllowPriorityOverlap -> CAIStateGroup_MinionSitAtHome::AllowPriorityOverlap, the RTTI-placed PDB member; class model: the row's local class model.
