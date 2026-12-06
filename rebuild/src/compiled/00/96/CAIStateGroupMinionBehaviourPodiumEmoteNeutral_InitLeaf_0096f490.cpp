// Leaf: ?InitLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?InitLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@QAEXXZ; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128D16C slot 17 = 0x0096F490.
//   The local pad model had no vptr: it now takes the first 4 pad bytes (pad 0x44 -> 0x40), so `f` stays at +0x44; public virtual.
struct CAIStateGroup_MinionBehaviourPodiumEmoteNeutral { char pad[0x44 - 4]; unsigned long f; virtual void InitLeaf(); };   // the vptr (+0x00) takes 4 bytes of the old pad
void CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::InitLeaf(){ this->f = 0xbf800000; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?InitLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ); evidence: RTTI vtable slot + PDB name set.
