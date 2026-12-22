# PUSHBACK_IPTR (split from CONVERSATION: pushback_iptr groups 0078839a 007898a3 0078f4d0 007949f0 007cc2b0 007cdd10 007f8890 0080ca20 008f5060 008f5220 008f5490)
## Name
- 004ad520 vector<CIntelligentPointer<CThing> >::push_back: see CONVERSATION. Home not edited, no copy in any of the eleven.
## Ruling (A through the coordinator, 2026-12-22): settled
- Never an empty `class CBaseObject { };`. The SR10 recipes all have it (0080ca20 one with a single virtual), so none is taken as it is.
- FORM A first: engine/CThing.h. FORM B where A cannot match: the row's own CThing derives from the real base of engine/CBaseObject.h (opt-in FABLE_RETAIL_BASE_OBJECT if the row needs the polymorphic form). If neither matches, the row stays out, with what differs written here.
- Why a base is needed: engine/CIntelligentPointer.h converts T* with static_cast (read), so T must be complete and derived.
## The two forms
- drafts/A_0078839a.cpp and A_007898a3.cpp: form A, written out. Same function and form as landed 00810970 (read); only difference: size mode and the out-of-line pointer constructor 004a96f0.
- drafts/B_<addr>.cpp for the other nine: form B, written out. It is the SR10 recipe (RELOCATION_MATCH) with the include and the first pad at +0x08; the real base is 8 bytes, so no offset moves. Expected equal (inferred; nothing was compiled). Landed rows with this form: 008c5490 008cbb90 008334f0 (flat base), 00838ec0 (polymorphic) (read).
- Form A for the nine: rows.tsv has, per row, the opt-ins, the members to use and what stands in the way. engine/CThing.h has every CThing member they use (GetPos, HasTC, GetTC / PeekTC, PeekTCDriver, GetPhysicsTC, GetTCGraphicAppearance, GetTypeFlags, GetPBaseDef, AddTC, IsDead); engine/ThingAlive.h has IS_THING_ALIVE (read).
- Header additions form A needs:
  1. engine/CTCDPhysicalObstruction.h: typed ThingsToIgnoreObstruction and the inline body of SetThingToIgnoreObstruction, for 0078f4d0 007949f0 008f5060 008f5220 008f5490.
  2. engine/CTCDExplosion.h: Create(long, const C3DVector&, const C3DVector&) 0080c500, for 008f5060 008f5220.
  3. engine/CCreatureAction_DragonRoar.h: PerformAction, for 008f5490.
  4. engine/CTCParticleAttacher.h: AttachParticles, for 007f8890.
  5. engine/CTCMultiArrow.h: PDef typed, for 007cc2b0.
- Suggestion: form A for 007cdd10 (no header addition; landed twin 007ce7a0) and for 0078f4d0 007949f0 (addition 1). For the other six try A once; then B, and note in the README what differed.
- A driver left uninitialised when the bit is absent (0078f4d0 007949f0 007cc2b0, second driver of 008f5060 and 008f5220) stays so in both forms.
## Settled
- 007cc2b0 and 007cdd10 have two differing copies each at HEAD (compare.tsv). Form B leaves them; form A changes them, so compare again.
- All rows are claimed by B. CONVERSATION may land before or after.
## Tables and tests
The old reloc_bindings lines of 004ad520 stand in the tables of both CONVERSATION and PUSHBACK_IPTR. A line marked KEEP is still used by the other kit: whichever kit lands second deletes it. If a row stays out, keep the line it uses.
Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile the two A drafts and the nine B drafts; form A first where the ruling asks for it)
