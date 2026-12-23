# B_TARGETING_1: the player-targeting shuffle, the hit-location sort, the ally filter and the combo sounds call their homes by the right names

Account B link-first kit (B6), plan O2_1 of the open original lists. Built at __BASE__. Gated at __GATED__. Three headers, one of them new.

**Problem.** Twelve names of the original lists were defined nowhere under the spelling their callers bind, and two homes had a self no caller binds. The rows had been written on stand-ins: `SElement8` and `SPair` for the sorted elements, a `struct` predicate where both PDBs have a class, `CTCTargetingAI` for the base class CTCTargetingBase, a two-argument `std::map`, non-template copies of STLport's algorithms, and pointers where the PDBs have references.

**Fix.** Names closed from the lists: 0x006D7640, 0x0076D4F0, 0x007EA960, 0x008028D0, 0x00807320, 0x00807520, 0x00809F30, 0x0080AF70, 0x00815F00, 0x008175D0, 0x00818240, 0x00818B00.
Two further links close: 0x008168B0 (caller 0x007BFE30) and 0x008169B0 (caller 0x00788617).

| Rows | Now |
|---|---|
| 0x00805FE0, 0x00806910, 0x00806990, 0x00807320, 0x00807520, 0x008081B0, 0x00808230, 0x00808950, 0x00809650, 0x00809700, 0x00809F30, 0x0080A240, 0x0080AF70, 0x0080B4F0 | STLport's sort family over `CIntelligentPointer<CThing>` with the file-local class CDoNotUseBinaryPredicate, as templates in std; on engine/CIntelligentPointer.h instead of local pointer classes |
| 0x00817540, 0x00817950, 0x008182E0, 0x008183E0, 0x00818C20 | the same family over the file-local THitLocationIntersectionElement and THitLocationIntersectionElementPred |
| 0x008168B0, 0x008169B0 | the PDB signatures: out references, a `float` last argument and, for the triangle, `const std::vector<C3DVector>&`. Their callers 0x007BFE30 and 0x00788617 bind these names already |
| 0x007F59C0 | `CTCTargetingBase::OnInitialActivate` (was the derived CTCTargetingAI's), on the shared classes |
| 0x007F98E0, 0x008026A0 | names unchanged; call it under that name, on the shared classes |
| 0x008039A0 | `CTCTargetingPlayer::IsTargetedThingInRange(unsigned long) const` (was vfunc_38), on the shared classes |
| 0x00802D10 | name unchanged; calls the file-local 0x008028D0 |
| 0x006A7A40 | `CThingFilter_IsAnAlly::operator()` (was _Cons_val); calls CTCEnemy::AreThingsAllies |
| 0x006D75C0, 0x006D7640, 0x006D7F20, 0x006D80E0 | the combo-sound helpers over the shared `std::map<long, CDefString>`; the local map and its iterator are gone |

Names: Ego_r.pdb and FableWin.pdb for the members and file-local functions; the STLport instances by the landed element types. The class key of CDoNotUseBinaryPredicate is V in both PDBs. A file-local name carries a hash of its file, `?A0x........`, which differs per row; the tables and the gate compare such names without it.

**Headers.**
- engine/NPlayerTargeting.h has a line that is changed, not added: inside the existing `FABLE_RETAIL_TARGET_RANGE_COMPONENT_MAP_PASS30` the declaration of GetTargetingRangeForTargetType moves into the unnamed namespace, where both PDBs have the function and where its own row 0x008028D0 already defines it, and its comment line changes. No line is added. At HEAD one row defines that macro, 0x00802D10, which is in the kit; 0x008039A0 defines it now. No other source, test or header does, so its two users are both in the kit and no other row sees the change (INCPROOF.txt).
- engine/CTCTargetingPlayer.h: `FABLE_RETAIL_CTCTARGETINGPLAYER_ONINITIALACTIVATE` (new, off by default) declares the override of slot 6 that both PDBs have. Without it the header has HEAD's tokens (INCPROOF.txt).
- engine/THitLocationIntersectionElement.h is new: the 32-byte record and its comparator, both file-local, members by Ego_r.pdb. 0x008168B0, 0x008169B0, 0x008183E0 and 0x00818C20 include it instead of a local copy each. Nothing at HEAD includes it.
- Two local classes are left that no shared header has: `CThingFilter_IsAnAlly` in 0x006A7A40 and the empty file-local `CDoNotUseBinaryPredicate` in 0x0080B4F0.

**Home changes.** Strong to pick-any. Homes: 0x00805FE0, 0x00806910, 0x00806990, 0x00807320, 0x00807520, 0x008081B0, 0x0080B4F0, 0x00817540, 0x00817950, 0x008183E0, 0x00818C20. The callees retail shares between files are copies of explicit template instances now. All their names are file-local.

**Copies.** Used differing copies: none at HEAD, none now. Differing copies nothing refers to, HEAD and now: 0x00802D10 five and one, 0x007F98E0 one and none, 0x008039A0 one and none, 0x00806910, 0x00806990 and 0x00807520 one each and none. The one left is PeekTC<const CTCCarrying> 0x0059422B in 0x00802D10 (67 bytes), as at HEAD. No landed object outside the kit defines a name the kit gives (OUTDIFF.txt).

**Test.** New tests on the row's own source: 0x006A7A40, 0x006D75C0, 0x006D7640, 0x007F59C0, 0x007F98E0, 0x008026A0, 0x008039A0, 0x0080B4F0, 0x008168B0, 0x008169B0, 0x008183E0, 0x00818C20. The other rows keep their tests, which check a model of the algorithm. All 31 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Local models.** The kit adds none. These rows keep local classes that have a shared header, as at HEAD (fewer than at HEAD in 0x00806910, 0x00806990, 0x00807520, 0x00808950, 0x00809650, 0x0080A240, 0x008168B0, 0x008169B0): 0x006D7F20 (CHeroExperienceDef, CTCCombat, CTCHeroExperience, CTCHeroOnlineScoreboard, CTCHeroStats); 0x006D80E0 (CComboMultiplierData, CHeroExperienceDef, CMainGameComponent, CTCHeroExperience); 0x00805FE0, 0x00806910, 0x00806990, 0x00807520, 0x00808950, 0x00809650, 0x0080A240 (CMainGameComponent); 0x008168B0, 0x008169B0 (CHitLocationDef, CTCHitLocations); 0x00817540, 0x00817950, 0x008182E0 (THitLocationIntersectionElement).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- 0x008168B0 and 0x008169B0 keep local classes for CTCHitLocations, the hit-location entry and the volume of its def, and 0x006D7F20 and 0x006D80E0 keep local models of CTCHeroExperience and its def, as at HEAD.
- 0x00809650 keeps the empty tag's written-out constructor, a modelling device, as at HEAD.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 31 rows, player targeting, hit locations and combo sounds call their homes by the right names, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_TARGETING_1, twelve names of the original lists): STLport's sort family over CIntelligentPointer<CThing> and over the hit-location records, CTCTargetingBase::OnInitialActivate, CTCTargetingPlayer::IsTargetedThingInRange, the two hit-location searches under their PDB signatures, CThingFilter_IsAnAlly. Local stand-ins give way to the shared classes. Leaves unchanged. engine/NPlayerTargeting.h moves one declaration into the unnamed namespace, seen by two rows of the kit only; add-only opt-in in engine/CTCTargetingPlayer.h; new header engine/THitLocationIntersectionElement.h. Built at __BASE__.`
