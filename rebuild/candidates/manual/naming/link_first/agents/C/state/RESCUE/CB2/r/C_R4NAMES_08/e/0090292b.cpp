// public: virtual bool __thiscall CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup(void) const
// Leaf: ?IsCombatStateGroup@CAIStateGroup_HoverWanderAroundThing@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090292B.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CAIStateGroup_HoverWanderAroundThing { public: virtual bool IsCombatStateGroup() const; };  // PDB declaration (bodiless)
bool CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup() const
{
    return false;
}
