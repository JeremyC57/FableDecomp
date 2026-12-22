# NE3_SLOT_2: 16 class-table methods, one constructor and five compiler-generated destructors on their real classes

23 rows, 25 tracker moves: 8 standin -> agree_descriptive, 2 split_fixable -> agree_pdb, 14 standin -> agree_pdb, 1 standin -> agree_unverified (4 descriptive lines, 4 placement lines).

**Problem.** Each row carried a stand-in (`?Get@T@@`, `?Hook@T@@`, a C forwarder) or a made-up name. Only the rows themselves and guarded header declarations change.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- Proven, class-table methods (12): the RTTI vftable slot fixes class and method; Ego_r.pdb and FableWin.pdb list it.
- Descriptive (4): CASoundBank / CSoundBankLH slots 9 and 10 (no PDB lists the interface; the return type follows the landed slot 9), and the DirectShow
  CBaseFilter::GetSetupData.
- Destructors (5), compiler-generated: the class records in Ego_r.pdb and FableWin.pdb flag the class destructors compgen=1 (std::pair declares none), no body
  stores a vftable, and each row uses the approved emission harness (owner 2026-12-19). 0x00529F30, 0x00AA7210 and 0x009D3B70 are byte-identical copies: placed.
- Placed (1): CTCInventoryMap::CUIMiniMapMarker constructor 0x005FA530; 0x00613510 is byte-identical, object order picks this copy. The constructor is inline in the
  shared header, so the row emits it as retail did, as a pick-any copy. All seven copies (this row and landed 0x005FE840, 0x00603000, 0x00614000, 0x00614AF0,
  0x00615920, 0x006159A0) are pick-any and identical.
- 0x00AA5A60 C3DMeshFileXTriangleStripChunk::CreateNewInstance is edited because its unit emits its own copy of ~C3DMeshFileXTriangleStripChunk 0x00AA7210 for the class table
  it stores, and that copy called ~CBaseClass where retail calls ~CChunkedFileChunk 0x00AA75C0. The unit's local base now declares that destructor (out of line in
  retail), and the copy is identical. Whole object, old against new (logs/00aa5a60_object.log): 30 symbols identical, its own function among them (83 bytes), and the
  corrected copy. Two 5-byte copies are no longer emitted: ??1CChunkedFileChunk@@UAE@XZ and ??1CBaseClassNonCopyable@@UAE@XZ.
  - Does a landed row count on them as a home? No. nohome_copies.tsv names neither symbol nor 0x00AA5A60. The home of the first is the landed row 0x00AA75C0, which defines
    it out of line; the second is no landed row's spelling (0x0099A300 is protected, @@MAE).
  - What does the unit call instead? One symbol is new among its unresolved ones, ??1CChunkedFileChunk@@UAE@XZ, defined by 0x00AA75C0; ??1CBaseClass@@UAE@XZ is no longer called.

**Edit.** One guarded declaration per class in its shared header, no layout change. All 237 landed rows whose source or test reaches one of the twelve headers preprocess to the same text as at HEAD (equiv_check.py: 0 differ). Three of the headers (CBaseVideoRenderer.h, CTCHeroMorph.h, CTCCameraPointScriptedSpline.h) changed at HEAD since; the declarations were merged into the present text and the users of the three checked again: 99, all the same.
CBaseVideoRenderer.h: under its guard, the forward-declared AMOVIESETUP_FILTER is the SDK's typedef of _AMOVIESETUP_FILTER, which the name of slot 8 contains. 0x0077C860 is inline in CWorldMap.h: the row only emits it.

**placement_guesses.tsv** has no kit table, so the file is staged whole in FILES.tsv: 4 lines appended, nothing else changed. If the file moved before
landing, append the same lines and refresh its FILES.tsv line.

**Tests.** One replaced: the test of 0x00529F30 linked the row under its old name; the others are unchanged.

| check | old test | new test |
|---|---|---|
| block present | free once, with the block; the tail call once | the same, on CEntityScriptInfo, and the tail call is ~CCharString on the object itself |
| no block | no free, the tail call still runs | the same |


| address | verdict | name | evidence |
|---|---|---|---|
| 0x00529CC0 | proven | `??1CACompressor@@UAE@XZ` | destroys OwnWorkspace at +0x10 and tail-calls ~CBaseClass (Ego_r.pdb layout) |
| 0x00529F30 | placed | `??1CEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@QAE@XZ` | FableWin.pdb thing_manager.obj lists this name; 1 copy listed, 1 unplaced |
| 0x0054E550 | proven | `?GetPAcceptButton@CFrontEndScreen@NUISystem@@UBEPAVCComponent@2@XZ` | RTTI class table 0x012497e4 slot 142; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x005FA530 | placed | `??0CUIMiniMapMarker@CTCInventoryMap@@QAE@XZ` | FableWin.pdb tc_inventory_map.obj lists this name; 1 copy listed, 1 unplaced |
| 0x005FC610 | proven | `?OnChangeCategory@CTCInventoryMap@@UAEXXZ` | RTTI class table 0x01257a9c slot 37; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x0061A0C0 | proven | `?GetIsEnabled@CTCInventoryQuests@@UBE_NXZ` | RTTI class table 0x012585b4 slot 75; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x0061A160 | proven | `?ProcessButtonWhiteReleased@CTCInventoryQuests@@UAEXXZ` | slot 67 of the RTTI table 0x012585B4 (CTCInventoryQuests); slot 67 of CTCInventoryBase 0x01253DBC and of the Clothing, Map, Weapons and Abilities tables is the proven ProcessButtonWhiteReleased@CTCInventoryBase |
| 0x007223A0 | proven | `?GetMeshTextureMorphs@CTCHeroMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ` | RTTI class table 0x01265cf4 slot 29; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007284F0 | proven | `?GetMeshTextureMorphs@CTCRandomAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ` | RTTI class table 0x0126653c slot 29; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x0075FBF0 | proven | `?GetCameraPointType@CTCCameraPointScriptedSpline@@UBE?AW4ECameraPointType@@XZ` | RTTI class table 0x0126a0bc slot 28; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x0077C860 | proven | `??RCThingFilterBase@CWorldMap@@UBE_NABVCThing@@@Z` | RTTI class table 0x0126af08 slot 0; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007D7C30 | proven | `?DrawBetAndMoney@CTCTavernGameSpotTheAddition@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z` | RTTI class table 0x0126f814 slot 50; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007DA0A0 | proven | `?UpdateHighlightedCard@CTCTavernGameCardBlackjack@@UAEXXZ` | RTTI class table 0x0126f8f4 slot 61; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007EFF70 | proven | `?OnActionUseInHand@CTCCarriedActionUseFishingRod@@UAEXAAVCThing@@@Z` | RTTI class table 0x01240634 slot 32; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007F02F0 | proven | `?OnActionUseInHand@CTCCarriedActionUseSpade@@UAEXAAVCThing@@@Z` | RTTI class table 0x012406bc slot 32; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x009D3B70 | placed | `??1?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@QAE@XZ` | FableWin.pdb lib_bank_file.obj lists this name; 1 copy listed, 1 unplaced |
| 0x00A0BD20 | descriptive | `?IsSoundEventValid@CASoundBank@@UAEEABVCCharString@@@Z` | slot 9 of the CASoundBank table 0x0129c9ac; the CSoundBankLH override in slot 9 is landed 0x00a0ba40 with this name and signature |
| 0x00A0BD30 | descriptive | `?IsAtmos@CASoundBank@@UAEEXZ` | slot 10 of the CASoundBank table; returns false; CASoundBank.h calls slot 8, the setter, SetAtmos (used by RegisterAtmosSoundBank) |
| 0x00A0BDE0 | descriptive | `?IsAtmos@CSoundBankLH@@UAEEXZ` | slot 10 of the CSoundBankLH table; returns the byte at +0x1c that slot 8 sets; CASoundBank.h calls slot 8, the setter, SetAtmos (used by RegisterAtmosSoundBank) |
| 0x00A3BCD0 | descriptive | `?GetSetupData@CBaseFilter@@UAEPAU_AMOVIESETUP_FILTER@@XZ` | DirectShow base classes (strmbase) amfilter.h: LPAMOVIESETUP_FILTER GetSetupData() returns NULL |
| 0x00AA5A60 | caller | `?CreateNewInstance@C3DMeshFileXTriangleStripChunk@@UBEPAVCChunkedFileChunk@@XZ` | caller, see Names |
| 0x00AA71F0 | proven | `??1C3DMeshFileXVertexDataChunk@@UAE@XZ` | destroys the VertexData CArray at +0x40 (Ego_r.pdb layout) and tail-calls the base |
| 0x00AA7210 | placed | `??1C3DMeshFileXTriangleStripChunk@@UAE@XZ` | StripVertices at +0x10 (Ego_r.pdb layout); FableWin.pdb lists the name once, unplaced |

**Moves that the first prediction missed.** Three moves came out of the build's simulation, and none ends worse: 0x005EA400 and 0x005FC510 (split_fixable to agree_pdb) and 0x00613510 (standin to agree_unverified).

**LEFT.tsv.** Its two lines concern `_Forward`, the old own name of 0x005FC610 and 0x007D7C30: the tool found the word in the text of 0x00A1CB40 (`_ForwardIterator`) and removed nothing. reloc_bindings.tsv has no `_Forward` line, so nothing stays behind.

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 23 rows, none new.

**Definers.** The new selves were compared with every landed object that defines one of them (selfdef.py, gate step 6b's reading): every other copy is identical (0 differ).

**Names still open at the link.** No row: every name a caller takes in this kit is defined by its row.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: 16 class-table methods, five compiler-generated destructors and the map marker constructor take their names on the shared class headers, 25 tracker moves (kit NE3_SLOT_2)`
- Body: `Twelve vtable-slot methods take their PDB names, four sound-bank and DirectShow methods take descriptive names, five compiler-generated destructors land in implicit form (three of them placement guesses), and the map marker constructor is a recorded placement guess; the missing declarations are added to the class headers behind guards.`
