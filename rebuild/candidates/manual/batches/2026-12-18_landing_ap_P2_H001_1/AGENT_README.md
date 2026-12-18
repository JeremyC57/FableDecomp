# Kit P2_H001_1: header ports of four split records (CThingGameObject::SetAsGivingHeroStatChangesOnBeingHit, CVirtualKeyboard::GetProfileName, CThingManager::GetPThingWithUID, CBulletTimeManager::GetBulletTimeSlowdownMultiplier), 8 rows, 4 tracker moves

Producer P2 (PLAN6, lane C units), queue units batch:P2:H:001 (order 65) and batch:P2:R2:001 (order 66), owner directive 2026-12-18
"header ports, tool first, then hand ports" (EXTRA_RULES). Built at f37567a930 with `respell_batch.py prep` / `build --headers`.

**Tool first.** `hport.py plan` / `run` on both units ported nothing unattended: unit 65 is mostly self-signature records that triage
hands back as `touches_several_rows`, unit 66 mostly STL-template binders (`target_template`), rows reserved for other producers, and
four other shapes. The rows here are the tool's own primitives run per record: `autoport.py` on the two selves, `brebind.py` on the
binders. Three binder rows of 0x0051ED80 were ported with brebind once its scalar-argument list also took `__int64` / `unsigned __int64`.
The repo copy refuses a `__int64 -> unsigned __int64` argument as `by_value_class_parameter`. That is a tool fix candidate, reported to the coordinator.
Then hand edits: the opt-ins were reduced to one macro per member, the 0x007308F0 port uses the header's existing opt-in, and the cosmetic
casts were simplified. Every row is proven by the build (objeq_rename, with lmap's `$L` renames), and the tracker check matches.

**0x008389C0 CThingGameObject::SetAsGivingHeroStatChangesOnBeingHit(bool)** (self + binder 0x0088EB30).
- Self: the free stand-in `?CThingGameObject_SetAsGivingHeroStatChangesOnBeingHit@@YIXPAVCThingGameObject@@H_N@Z` becomes the PDB member,
  same body on the header's `GiveHeroStatChangesOnBeingHitOverrideSet[0]`.
- Binder 0x0088EB30 CGameScriptInterface::EntitySetAsKillable: includes engine/CThingGameObject.h under the landed-includer prelude, drops its local
  CCharString / CCharStringData models (the header chain's), and calls `CThingGameObject::SetAsGivingHeroStatChangesOnBeingHit` in place of the
  `CThing_Retail` stand-in.
- Opt-in FABLE_RETAIL_CTHINGGAMEOBJECT_HPORT_008389C0 (add-only, off by default, declaration only): the one member declaration, in both
  layout branches of the header (the retail branch for the binder, the generated branch for the self row).

**0x00851890 CVirtualKeyboard::GetProfileName() const** (self + binder 0x00851920).
- Self: `CVirtualKeyboard_Methods::GetProfileName()` (QAE) becomes the PDB `CVirtualKeyboard::GetProfileName() const`.
- Binder 0x00851920 Confirm calls it through the header class.
- Opt-in FABLE_RETAIL_CVIRTUALKEYBOARD_HPORT_00851890 (add-only, off by default): a `class CWideString;` forward declaration and the member
  declaration.

**0x0051ED80 CThingManager::GetPThingWithUID(unsigned __int64)** (binders 0x006295C0, 0x008D0200, 0x00438FF0).
- Each binder includes engine/CThingManager.h under the landed-includer prelude.
- Each calls `CThingManager::GetPThingWithUID((unsigned __int64)uid)` in place of the local `GetThingWithUID(__int64)` stand-ins. 0x006295C0 drops
  its local CThingManager model, and 0x008D0200 drops its local CCharString model.
- The header already declares the member (no header edit).
- 0x00438FF0 (landed after the shared census cache was built) got its HEAD census entry first.

**0x004C5FA0 CBulletTimeManager::GetBulletTimeSlowdownMultiplier() const** (binder 0x007308F0).
- 0x007308F0 CTCDoor::UpdateAnimation includes engine/CBulletTimeManager.h with the existing FABLE_RETAIL_CBULLETTIMEMANAGER_SLOWDOWNMULTIPLIER.
- It calls the PDB member in place of the local `CBulletTime::GetTimeScale` stand-in, whose declaration goes.
- The local CBulletTime layout model (the inline active test) stays.

**Header census.** 2671 includers of the 26 headers the kit's rows touch. 4 differ, all kit rows (0x006295C0, 0x007308F0, 0x0088EB30,
0x008D0200: their new includes). Both opt-ins are add-only and off by default. The behaviour tests are self-contained models and do not
link the row objects, so none changes.

**Addresses taken.** 008389c0 (self, binder 0088eb30), 00851890 (self, binder 00851920), 0051ed80 (binders 006295c0, 008d0200, 00438ff0),
004c5fa0 (binder 007308f0) (lane C / P2).

**Moves (4).** 008389c0, 00851890, 0051ed80 and 004c5fa0: split_fixable -> agree_pdb.

**Left in the units (measured, not staged).**
- 0x00A3B0F0 CVideoSys::WaitForState: self and binders 0x00A3B1C0 / 0x00A3B1F0 port. Binder 0x00A3B330 IsFinished, though, defines its own
  strong stand-in `unsigned char CVideoSys::Stop()` so that retail's same-TU inlining of Stop 0x00A3B1F0 happens. Dropping the local model
  would mean a second strong definition of 0x00A3B1F0's self, and deleting the copy changes the leaf. This is a ruling question, not taken.
- 0x006A4DF0 IsInRange: the self ports. Binder 0x008445A0 keeps a local CThing dead-bit model, which is a hand port onto CThingPhysical.h / ThingAlive.h.
- 0x00449910 GetPlayer const: 3 of 5 binders port by hand (0x006A9D10, 0x0082D1D0, 0x0083C690). 0x00449D20 IsMultiplayerGameActive and 0x0044A2A0
  DrawGetEnvironmentInfo are CPlayerManager self rows on local layouts (the Players vector), which needs a self port first.
- 0x00687D50 IsGameActionEventInQueue: the self ports. The binders call a protected member from other classes, and 0x006A40B0 is `_JR_Helper@8`.
- Selves whose bodies need retyping onto the header: 005da7f0, 006cba80, 0071ac70, 00773c00, 007fc820, 00868590, 009fc380, 00a24a80, 00adf460,
  0048da30 (leaf differs).
- Unit 66: 7 STL-template binder targets, 4 vector operator= targets, 11 records whose binder rows are reserved for other producers.

## Landing
- Queue subject: `land: P2_H001_1, CThingGameObject::SetAsGivingHeroStatChangesOnBeingHit, CVirtualKeyboard::GetProfileName, CThingManager::GetPThingWithUID and CBulletTimeManager::GetBulletTimeSlowdownMultiplier lose their stand-in spellings through header ports, 8 rows, 4 tracker moves (PLAN6 kit P2_H001_1)`
- Body: `Two self rows take their PDB member spellings on engine/CThingGameObject.h and engine/CVirtualKeyboard.h (one add-only opt-in each, FABLE_RETAIL_<CLASS>_HPORT_<ADDR>). Their binders and the last stand-in binders of GetPThingWithUID and GetBulletTimeSlowdownMultiplier call the PDB members through the shared headers. Tool first (hport plan/run ported none unattended), then autoport and brebind per record plus hand cleanup. Built at f37567a930: 4 moves to agree_pdb.`
