# 0x00A0C6F0 CCamera::SetAngleYZ -- MATCHED (b1208 run 19, first grade)
What made it match (symptom -> source form):
- Old drafts (318v315): &RHSet.Forward CSE'd into edi + an x87 product shuffle. The FableWin 0x030F62E0 statement form fixes both:
  both vectors declared first, forward.InitialiseFromAngles(RHSet.GetForward().GetAngleXY(), angle, 1.0f), up.Initialise(
  RHSet.GetUp().GetAngleXY(), angle, 1.0f), RHSet.Init(up, forward) (inline body: existing FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
  opt-in of CRightHandedSet.h, the FableWin callee), RHSet.Normalise(). a2 (the landed sibling's Set) was not reached (fg stops at a match).
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS, no WARN. Overlay: hdr/README.md (1 new add-only declaration opt-in).
Pick-any: ?Init@CRightHandedSet@@QAEXABVC3DVector@@0@Z EQ 0x004BBE10 (bound; leaf does not reference it, inlined). Other COMDATs
(atan2 wrapper, C3DVector ctor / Initialise / GetAngleXY / InitialiseFromAngles, GetForward / GetUp, Normalise) not bound, not referenced.
