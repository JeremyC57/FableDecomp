# NF498 item 8: the 43 split_pdb_multi addresses (stream G)

## What was and was not shown
- **The address list.** split_pdb_multi = one retail address that callers (or the self) bind under 2+ names, each of them in a PDB set.
- **No pair was shown byte-identical.** I compiled neither body. The donors (FableWin debug, Ego_r) are not ICF-folded, so every PDB
  name has its own address there, and a donor cannot show a fold directly.
- **What the verdicts rest on:**
  - the donors' per-function code sizes (`ghidra_out/*_obj_functions.tsv`, code_size; no bytes);
  - the structural relation between the names: the same template, base / derived, or a member that forwards to another;
  - the retail RTTI slots (`rtti/rtti-vtables-full.tsv`) for virtual members.
- **"Fold" below means "an /OPT:ICF fold is the plausible cause and the relation is named".** It is not "proven identical". A small debug
  body alone is not taken as a forwarder.

## Result
| Verdict | Addresses | Basis |
|---|---:|---|
| fold:structural | 15 | 12 `CArray<T>` v `std::vector<T>` (the CArray member's debug body is one call into the vector member); 3 one template member over same-size types (long / unsigned long, enum / long), equal debug sizes |
| fold:named_forwarder | 11 | the same class, or derived -> base, with a named forwarding relation (~CCountedPointer -> ReleaseData, ~CCriticalSectionLock -> Release, ~CDataInputStream -> ~CDataStream, ~CLevelScriptBase<T> -> ~CScriptBase, iter_swap -> swap, ...) |
| check | 13 | no structural relation named: unrelated classes, a vector v a class that may wrap one, or two methods of one class with different donor sizes |
| identity_conflict | 2 | 0x0046FECE and 0x004EA2AE: the self `??0CIndexBuffer@@QAE@XZ` is the Leaf of both addresses, so at least one self is wrong |
| wrong_binder | 1 | 0x0052C7E0: retail RTTI places it at CChangingStateComponent's slot 1, while CComponent's own slot 1 is 0x00531EC0. 0x005367F3's base `Update` binding is the NF281 D4 RELOC_CONFLICT |
| alias | 1 | 0x00BFEA30 `__alloca_probe` / `__chkstk`: two labels of one CRT routine |

## One policy line per pattern (proposed; ruling R498-5)
- **P1 CArray<T> v vector<T> (12):**
  - fold. The row's self keeps the `std::vector<T>` member (the body owner); callers keep the spelling their own TU binds.
  - Register the address and names in a fold list, which the tracker reads as done.
  - First, one sample pair compiled under VC7.1 and pk'd equal, to turn "plausible" into proven for the pattern.
- **P2 one template member over same-size types (5):** fold for the 3 with equal debug sizes (0x00448380, 0x00513700, 0x00AF0710).
  The 2 with different sizes (0x0076D7B0, 0x00A55500) are checked first: compile both instances and pk them.
- **P3 / P4 named forwarders (11):** fold, with the self kept on the forwarded-to member. As for P1, one compiled sample per relation
  kind (dtor -> Release, derived dtor -> base dtor) before the list entries count.
- **check (13):**
  - no fold entry until both bodies are compiled and pk'd equal;
  - if NEQ, one binder binds the wrong address (identity research). 0x004382C0, 0x004FCFE0 and 0x00533CC0 have quite different
    donor sizes, so they are the likeliest wrong binders.
- **identity_conflict (2):** the two CIndexBuffer selves are identity research before any fold reading.
- **wrong_binder (1):** a binder fix (NF281 D4), never a fold.
- **alias (1):** done from the libsig proof; no fold entry needed.

If the list is accepted with the sample proofs, 26 addresses close with no code change and the alias closes too. That leaves 16 for
identity or binder work: 13 checks, 2 conflicts and 1 wrong binder.

## Per address
| Address | Pattern | Verdict | Why | Donor sizes | PDB names |
|---|---|---|---|---|---|
| 0x004382C0 | P3 | check | no structural relation named; neither name is shown to forward to the other | ER sizes 35/138; FW sizes 140/182 | ?ForceClearGui@CPlayerGui@@QAEXXZ ; ?PrepareForLoad@CPlayerGui@@QAEXXZ |
| 0x0043E1C0 | P3 | fold:named_forwarder | ~CCountedPointer<T> -> ReleaseData (same class) | FW sizes 19/265 | ??1?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@QAE@XZ ; ?ReleaseData@?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@QAEXXZ |
| 0x00448380 | P2 | fold:structural | one template member over same-size types (equal debug sizes) | FW sizes 44/44 | ??4?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@QAEAAU01@ABU01@@Z ; ??4?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@QAEAAU01@ABU01@@Z |
| 0x0046FECE | P4 | identity_conflict | the self ??0CIndexBuffer@@QAE@XZ is the Leaf of both 0x0046FECE and 0x004EA2AE: one name on two addresses, so at least one self is wrong | FW sizes 20/51 | ??0CAppearanceModifierGraphics@@QAE@XZ ; ??0CIndexBuffer@@QAE@XZ |
| 0x004EA2AE | P4 | identity_conflict | the self ??0CIndexBuffer@@QAE@XZ is the Leaf of both 0x0046FECE and 0x004EA2AE: one name on two addresses, so at least one self is wrong | FW sizes 20/51 | ??0?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ ; ??0CIndexBuffer@@QAE@XZ |
| 0x004FCFE0 | P3 | check | no structural relation named; neither name is shown to forward to the other | ER sizes 21/21; FW sizes 267/384 | ?SetMapAsChanged@CEditWorldMap@@QAEXJ_N@Z ; ?SetMapAsLoading@CWorldMap@@QAEXJ_N@Z |
| 0x00513700 | P2 | fold:structural | one template member over same-size types (equal debug sizes) | FW sizes 28/28 | ??0?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@ABV01@@Z ; ??0?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@ABV01@@Z |
| 0x00515AD0 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/94 | ??0?$CArray@VCMapInfo@@@@QAE@I@Z ; ??0?$vector@VCMapInfo@@V?$allocator@VCMapInfo@@@std@@@std@@QAE@I@Z |
| 0x005295B0 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/374 | ??4?$CArray@E@@QAEAAV0@ABV0@@Z ; ??4?$vector@EV?$allocator@E@std@@@std@@QAEAAV01@ABV01@@Z |
| 0x0052C7E0 | P4 | wrong_binder | RTTI: CComponent vftable 0x0124608C slot 1 is 0x00531EC0; this address is CChangingStateComponent::Update (vftable 0x01245DE4 slot 1); 0x005367F3 binds the base name here (NF281 D4) | ER sizes 128/4968; FW sizes 228/8245 | ?Update@CChangingStateComponent@NUISystem@@UAEXM@Z ; ?Update@CComponent@NUISystem@@UAEXM@Z |
| 0x00533CC0 | P3 | check | no structural relation named; neither name is shown to forward to the other | ER sizes 11/50; FW sizes 31/91 | ?AddChild@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z ; ?AddChildDynamically@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z |
| 0x005C04BF | P3 | fold:named_forwarder | ~CCountedPointer<T> -> ReleaseData (same class) | FW sizes 19/265 | ??1?$CCountedPointer@VCPerItemData@NInventory@@@@QAE@XZ ; ?ReleaseData@?$CCountedPointer@VCPerItemData@NInventory@@@@QAEXXZ |
| 0x00675230 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/247 | ??0?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@ABV0@@Z ; ??0?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@QAE@ABV01@@Z |
| 0x006755A0 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 19/72 | ??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ ; ??1?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@QAE@XZ |
| 0x006B6840 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 247/28 | ??0?$vector@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@@std@@@std@@QAE@ABV01@@Z ; ??0CEnvironmentThemePriorityStack@NEnvironmentInternal@@QAE@ |
| 0x006F0810 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/247 | ??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z ; ??0?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@ABV01@@Z |
| 0x006F15E0 | P3 | fold:named_forwarder | std::iter_swap(a, b) = swap(*a, *b) | FW sizes 27/120 | ??$iter_swap@PAVCProng@CDefendingCombatantInfo@@PAV12@@std@@YIXPAVCProng@CDefendingCombatantInfo@@0@Z ; ??$swap@VCProng@CDefendingCombatantInfo@@@std@@YIXAAVCProng@CDefendingCombatantInfo@@0@Z |
| 0x0076D7B0 | P2 | check | no structural relation named; neither name is shown to forward to the other | ER sizes 136/101; FW sizes 224/212 | ?remove@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@$$CBVCThing@@@@@Z ; ?remove@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$ |
| 0x007C2930 | P3 | fold:named_forwarder | CIntelligentPointer<const CThing> converting ctor v copy ctor (same template) | FW sizes 95/95 | ??$?0VCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThing@@@@@Z ; ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z |
| 0x0082CAC0 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 211/165 | ??0CEditPrimitiveStats@@QAE@ABV0@@Z ; ??0CMinimapData@@QAE@ABV0@@Z |
| 0x008899C0 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 247/28 | ??0?$vector@VCBlendedEnvironmentTheme@NEnvironmentInternal@@V?$allocator@VCBlendedEnvironmentTheme@NEnvironmentInternal@@@std@@@std@@QAE@ABV01@@Z ; ??0CEnvironmentThemeSetDay@NEnvironmentInternal@@QAE@ABV01@@Z |
| 0x00889F00 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 397/28 | ??4?$vector@VCBlendedEnvironmentTheme@NEnvironmentInternal@@V?$allocator@VCBlendedEnvironmentTheme@NEnvironmentInternal@@@std@@@std@@QAEAAV01@ABV01@@Z ; ??4CEnvironmentThemeSetDay@NEnvironmentInternal@@QAEAAV01@ABV01@@Z |
| 0x00930D20 | P3 | fold:named_forwarder | CIntelligentPointer<const CThing> converting ctors (same template, equal debug sizes) | FW sizes 95/95 | ??$?0VCThingPlayerCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z ; ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z |
| 0x00993B10 | P4 | fold:named_forwarder | ~CDataInputStream -> ~CDataStream (derived -> base) | FW sizes 19/28 | ??1CDataInputStream@@UAE@XZ ; ??1CDataStream@@UAE@XZ |
| 0x0099A300 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 19/28/19 | ??1CAFile@@UAE@XZ ; ??1CBaseClassNonCopyable@@MAE@XZ ; ??1CTCParamsPhysicsBase@@UAE@XZ |
| 0x009D5060 | P3 | fold:named_forwarder | CDefString(const CCharString&) -> SetString (same class) | FW sizes 28/32 | ??0CDefString@@QAE@ABVCCharString@@@Z ; ?SetString@CDefString@@QAEXABVCCharString@@@Z |
| 0x009E6530 | P3 | fold:named_forwarder | CCharString::operator< v FastCompare (same class, equal debug sizes) | FW sizes 69/69 | ??MCCharString@@QBE_NABV0@@Z ; ?FastCompare@CCharString@@QBE_NABV1@@Z |
| 0x009F6A70 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 72/19 | ??1?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAE@XZ ; ??1CInputEventPackage@@QAE@XZ |
| 0x009FC150 | P4 | check | no structural relation named; neither name is shown to forward to the other | ER sizes 5/11; FW sizes 19/36 | ?FrameEnd@CPreallocTexturePool@@QAEXXZ ; ?FrameEnd@CResourceList@@QAEXXZ |
| 0x00A01C10 | P4 | fold:named_forwarder | ~CIntelligentPointer<T> -> ~CBaseIntelligentPointer (derived -> base) | FW sizes 19/28 | ??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ ; ??1CBaseIntelligentPointer@@UAE@XZ |
| 0x00A3CDD0 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/247 | ??0?$CArray@VC3DAnimationStateAlpha@@@@QAE@ABV0@@Z ; ??0?$vector@VC3DAnimationStateAlpha@@V?$allocator@VC3DAnimationStateAlpha@@@std@@@std@@QAE@ABV01@@Z |
| 0x00A46790 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/391 | ??4?$CArray@VC3DSkeletalBoneMorph@@@@QAEAAV0@ABV0@@Z ; ??4?$vector@VC3DSkeletalBoneMorph@@V?$allocator@VC3DSkeletalBoneMorph@@@std@@@std@@QAEAAV01@ABV01@@Z |
| 0x00A49C60 | P4 | check | no structural relation named; neither name is shown to forward to the other | FW sizes 247/28 | ??0?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@ABV01@@Z ; ??0CLipSyncFrameData@@QAE@ABV0@@Z |
| 0x00A55500 | P2 | check | no structural relation named; neither name is shown to forward to the other | ER sizes 233/233; FW sizes 329/329 | ?reserve@?$vector@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAEXI@Z ; ?reserve@?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@QAEXI@Z |
| 0x00A5E0A0 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/247 | ??0?$CArray@VCDataElement@CVertexStreamFormat@@@@QAE@ABV0@@Z ; ??0?$vector@VCDataElement@CVertexStreamFormat@@V?$allocator@VCDataElement@CVertexStreamFormat@@@std@@@std@@QAE@ABV01@@Z |
| 0x00A5E2E0 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/383 | ??4?$CArray@U_D3DVERTEXELEMENT9@@@@QAEAAV0@ABV0@@Z ; ??4?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEAAV01@ABV01@@Z |
| 0x00A62960 | P3 | fold:named_forwarder | ~CCriticalSectionLock -> Release (same class) | ER sizes 24/24; FW sizes 19/41 | ??1CCriticalSectionLock@@QAE@XZ ; ?Release@CCriticalSectionLock@@QAEXXZ |
| 0x00A87090 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/247 | ??0?$CArray@G@@QAE@ABV0@@Z ; ??0?$vector@GV?$allocator@G@std@@@std@@QAE@ABV01@@Z |
| 0x00AE5D80 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/247 | ??0?$CArray@VC3DVertexBlend2@@@@QAE@ABV0@@Z ; ??0?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@QAE@ABV01@@Z |
| 0x00AF0710 | P2 | fold:structural | one template member over same-size types (equal debug sizes) | FW sizes 53/57 | ?DeleteData@?$CCountedPointer@VCGuiVarTransferBase@@@@SIXPAX@Z ; ?DeleteData@?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@SIXPAX@Z |
| 0x00BFEA30 | P5 | alias | __alloca_probe and __chkstk are two labels of one CRT routine | - | __alloca_probe ; __chkstk |
| 0x00CBD510 | P4 | fold:named_forwarder | ~CLevelScriptBase<T> -> ~CScriptBase (derived -> base; chain per FABLE_ANNIVERSARY.md) | ER sizes 5/212; FW sizes 19/120 | ??1?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAE@XZ ; ??1CScriptBase@@UAE@XZ |
| 0x00F3B640 | P1 | fold:structural | CArray<T> member forwards to the std::vector<T> member (debug CArray body = one call) | FW sizes 28/382 | ??4?$CArray@G@@QAEAAV0@ABV0@@Z ; ??4?$vector@GV?$allocator@G@std@@@std@@QAEAAV01@ABV01@@Z |
