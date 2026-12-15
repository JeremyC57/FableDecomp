# Plan 3 kit S2_SPLIT26: twelve split_fixable GetSubDef homes lose their last stand-in spelling, their only binders calling them by PDB name

Staged and gated; nothing landed. N2 round 9, work item 1: the 26 S2_SELFIX2 / S2_SELFIX3 homes that are missing from their CALLER_COPIES.tsv (`split26.txt`), first part.
- 12 landed rows change their sources (1 test as well): 0x0072E7F0, 0x0077D3D0, 0x00785150, 0x007EF700, 0x007F4C80, 0x00813B70, 0x007F53A0, 0x007FDE70, 0x008100A0, 0x00780D20, 0x007F8890 and 0x00750BE0. They are below 0x00840000; the coordinator assigned them to this kit for the GetSubDef family symbol only. The selves are unchanged (S2_SPLIT26S respells them next).
- No shared header changes. No new self. `reloc_bindings.tsv`: 12 `replace` lines (each stand-in spelling becomes the PDB one at the same target and witness).
- 12 tracker moves, split_fixable -> agree_pdb: the homes 0x0072EF60, 0x0077E430, 0x00785010, 0x007EFC50, 0x007F4C90, 0x008148C0, 0x007F5560, 0x007FE5B0, 0x00810C80, 0x007815A0, 0x007F87A0 and 0x007510D0.
- No excl10 / N1 / K02 / K02b / n13 address.
- Gated on origin/FullDecomp d7a0bc1bca (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SPLIT26_GATES_PASS`.

## The device: letters only, no caller copy
None of these binders carries a same-TU stand-in body for its home's symbol. HEAD declared the callee on a row-local stand-in: `Register_<addr>@CRegistry`, `Sub@BObj`, `CDefClassBase_Retail`, `CThingDefClass`, a local CDefPointer or a local def-pointer struct.

The def side now takes the shared headers:
- `engine/CDefClassBase.h` (FABLE_RETAIL_DEF_CLASS_BASE) declares the `GetSubDef` member template with no body, so the call binds the Ego_r / FableWin `??$GetSubDef@V<T>@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBV<T>@@@@@Z`.
- The object emits no copy of it, so there is no pick-any pair and no COPIES_BEFORE_AFTER census to give.
- `engine/CDefPointer.h` supplies the out member (the Ego_r `PDef` of each class, `CDefPointer<const T>`). `engine/CThingBaseDef.h` sits behind the parent thing's +0x70 def pointer.

The rest of each landed model is unchanged. All 12 owners keep HEAD's header warnings (HDR_AS_HEAD).

Identity (two sources each):
- the home's Ego_r / FableWin GetSubDef<T> name set (its landed Leaf);
- the binder's retail call target (RELOCATION_MATCH on the home address);
- the Ego_r layout of the binder's class, whose PDef member at the passed offset has the def type T.

| binder | callee (home) | was | Ego_r PDef of the binder class |
|---|---|---|---|
| 0x0072E7F0 CTCActionUseBuyHouse::OnCreate | GetSubDef<CBuyHouseDef> 0x0072EF60 | `?Sub@BObj@@QAEXPAUField14@@@Z` | +0x14 CDefPointer<CBuyHouseDef const> |
| 0x0077D3D0 CTCHeroCentre::OnCreate | GetSubDef<CHeroCentreDef> 0x0077E430 | `?Register_0077e430@CRegistry@@QAEXPAUSEntry@@@Z` | +0x0C |
| 0x00785150 CTCVolumeContainmentTracker::OnCreate | GetSubDef<CTCVolumeContainmentTrackerDef> 0x00785010 | `?Register_00785010@CRegistry@@...` | +0x1C |
| 0x007EF700 CTCDecapitation::OnCreate | GetSubDef<CDecapitationDef> 0x007EFC50 | `?Register_007efc50@CRegistry@@...` | +0x10 |
| 0x007F4C80 CTCHasName::OnCreate | GetSubDef<CHasNameDef> 0x007F4C90 | `?Register_007f4c90@CRegistry@@...` | +0x0C |
| 0x00813B70 CTCBoastingPodium::OnCreate | GetSubDef<CBoastingPodiumDef> 0x008148C0 | `?Register_008148c0@CRegistry@@...` | +0x2C in Ego_r, retail +0x28 (the CVectorMap at +0x0C is 4 bytes smaller in retail) |
| 0x007F53A0 CTCSoundAtmosphere::OnInitialActivate | GetSubDef<CSoundAtmospheresDef> 0x007F5560 | `?GetSubDef@CThingBaseDef@@QBE_NPAV?$CDefPointer@$$CBVCSoundAtmospheresDef@@@@@Z` (row-local CDefPointer) | +0x10 |
| 0x007FDE70 CTCAISummon::OnInitialActivate | GetSubDef<CSummonDef> 0x007FE5B0 | `?GetSubDef@CDefClassBase_Retail@@QBE_NPAV?$CDefPointer@UCSummonDef_Retail@@@@@Z` | +0x0C PSummonDef |
| 0x008100A0 CTCDExplosiveTrail::OnInitialActivate | GetSubDef<CExplosiveTrailDef> 0x00810C80 | `?GetSubDef@CDefClassBase_Retail@@QBE_NPAV?$CDefPointer@UCExplosiveTrailDef_Retail@@@@@Z` | +0x2C (retail offsets, as HEAD) |
| 0x00780D20 CTCFlammable::OnInitialActivate | GetSubDef<CFlammableDef> 0x007815A0 | `?GetSubDef@CDefClassBase@@QAE_NPAUCFlammableDefPointer@@@Z` | +0x0C |
| 0x007F8890 CTCParticleAttacher::AttachParticles | GetSubDef<CParticleAttacherDef> 0x007F87A0 | `?GetSubDef@CDefClassBase@@QAE_NPAPBVCParticleAttacherDef@@@Z` | +0x0C |
| 0x00750BE0 CTCExplodingObject::CTCExplodingObject | GetSubDef<CExplodingObjectDef> 0x007510D0 | `??$GetSubDef@VCExplodingObjectDef@@@CThingDefClass@@QBE_NPAV?$CDefPointer@$$CBVCExplodingObjectDef@@@@@Z` | +0x24 |

Per-row notes:
- 0x00780D20: the local `operator=(int)` (release plus an unconditional zero store) is the shared inline `Reset(0)` (FABLE_RETAIL_CDEFPOINTER_RESET), and CFlammableDef comes from `engine/CFlammableDef.h` (FireResistance +0x28).
- 0x007F8890: the counted local copy of the base def is a shared CDefPointer. Its local CParticleAttacherDef keeps its two vector words on the shared CSubDefClassBase.
- 0x00750BE0: the bodiless member template moves from the stand-in class CThingDefClass (dropped) onto the row's own CDefClassBase model, in place. Its other stand-ins (GetSubDef<CExplosionDef> 0x00751190, GetDef) are unchanged and stay family (c) work.
- 0x007F53A0's test: its row-local CThingBaseDef stub is now a mangled-name model, the explicit specialization `CDefClassBase::GetSubDef<CSoundAtmospheresDef>` as a recording stub.
- Leaf lines completed on 0x0072E7F0, 0x0077D3D0, 0x00785150, 0x007EF700, 0x007F4C80, 0x00813B70, 0x007FDE70, 0x008100A0, 0x00780D20, 0x007F8890 and 0x00750BE0.

Gained COMDATs (comdats per object, HEAD v kit):
- only the shared CDefPointer inline members: `?Get` / `??C` of CDefPointer<const CThingBaseDef> and, where used, the copy constructor, destructor, Release, Reset and AddRef;
- pk_all reports 0 NEQ gained;
- dropped: the row-local stand-in pointer members.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (12 owners in HDR_AS_HEAD: their landed local class models) |
| residual census | 0 |
| regrade | 12 / 12 RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained |
| vtgate2 | 0x00750BE0, 0x007F8890: as HEAD |
| 6b | 0 clashes, no new self |
| leaf equality | LEAFEQ 12 / 12 |
| owner link (7b, with the 12 homes) | 13 LNK2005 lines on both sides, 0 gained |
| tracker | 12 moves == EXPECTED_MOVES; 0 addresses gain a spelling outside it |

## Held from this kit (`FINDINGS.tsv`)
The other split26 homes:
- 0x0079C4B0 (binder 0x0079C240 CTCSummonableCreature ctor). The letters-only form regrades, but the shared CDefPointer's destructor makes the object's implicit `~CTCSummonableCreature` non-trivial. Its pick-any `??_GCTCSummonableCreature` copy changes from one DIFFERENT shape (40 B, already unequal to the home 0x0079C570's 70 B) to another (30 B plus an out-of-line `??1`, 43 B). That needs a vftable-copy fix of its own.
- 0x007F16B0 (binder 0x007F08B0). The TU takes the visible NOINLINE generic body, so the respell instantiates a GetSubDef<CKrakenTentacleDef> copy. `engine/CKrakenTentacleDef.h` has no inline StatGetTypeName, so it needs a header opt-in (the S2_SIZE2 TYPENAME_INLINE pattern).
- Same-TU stand-in body binders (def-side moves, S2_SUBDEF route, next kit):
  - 0x006A2FA0 (0x006A2540)
  - 0x0071F930 (0x0071DBD0, 0x0071C7C0, 0x0071C9F0, 0x0071DE80: all four in one kit)
  - 0x0073DBE0 (0x0073AF60 FindDef_s7r_0, 0x0073AFC0)
  - 0x00778900 (0x007786F0)
  - 0x00787060 (0x007868A0)
  - 0x007BB920 (0x007BB800)
  - 0x007E1230 (0x007E0E70)
  - 0x007F1EE0 (0x007F1930, 0x007F1B70)
- The three binders whose self class is wrong: 0x004DC83E, 0x007B2A90 and 0x007E8140, homes 0x004DC858, 0x007B44E0 and 0x007E8200. They go in S2_SPLIT26S with their self respells.
- 0x007A61D0 was already agree_pdb at the census.

## Landing
Independent of the other pending kits. S2_SPLIT26S (the selves of six of these rows plus the three above) is built on this kit's text, so it lands after it.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPLIT26 \
      "land: twelve GetSubDef homes lose their last stand-in spelling, their only binders calling them by PDB name through the shared def headers (PLAN3 kit S2_SPLIT26)" \
      "PLAN3 N2 S2_SPLIT26: 12 callee respells, letters only, with no caller copy (LEAFEQ 12 / 12), 12 tracker moves to agree_pdb, 12 table replaces."
