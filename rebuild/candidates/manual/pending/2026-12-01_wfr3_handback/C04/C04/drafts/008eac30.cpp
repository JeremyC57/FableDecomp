// NCreatureMode::CModeHoverBase::AnimUpdate(CAnimateThing&) -- the hover mode's per-frame animation update: refreshes the hover animation
// Leaf: ?AnimUpdate@CModeHoverBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EAC30, 8 bytes: `call 0x008EA9F0 ; ret 4` (this passes through in ecx; the
//   argument is not used).
// wfr3 C04 (u23, 2026-12-01): was the generated stand-in ?vfunc_2@CClass_008eac30@@QAEXJ@Z calling ?Method@CClass_008eac30@@QAEXXZ.
//   Identity: Ego_r.pdb ?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ (0x00910F30) is the landed 0x008EA9F0 self, and the
//   next function in Ego_r.pdb (0x00911190) and FableWin.pdb (0x02AD11B0) is ?AnimUpdate@CModeHoverBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z,
//   a virtual taking one reference: retail's `ret 4` thiscall forwarder that ignores its argument, under the catalog's
//   CModeHoverBase_AnimUpdate label. Rename inside the row-local model (R522-7): CModeHoverBase has no engine header; the
//   declared virtual adds no member the body reads (no vftable is emitted: no constructor here), DEBT line (R520-2 (i)).
class CAnimateThing;

namespace NCreatureMode {

class CModeHoverBase {
    void UpdateHoverAnim();                // 0x008EA9F0 (private in both PDBs)
public:
    virtual void AnimUpdate(CAnimateThing& animate_thing);
};

void CModeHoverBase::AnimUpdate(CAnimateThing&)
{
    UpdateHoverAnim();
}

} // namespace NCreatureMode
