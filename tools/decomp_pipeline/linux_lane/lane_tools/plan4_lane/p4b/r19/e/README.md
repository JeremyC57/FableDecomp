# Kit P4B_R19A (respell_batch.py): C6 `__uninitialized_copy<>()` over std::pair<K, V>: 6 copies onto fable_containers.h (`pair` kind)

Agent B, PLAN5 round 19 (brief work order item 2, the C6 `pair<>` group). Unit C6_unknown_std_mixed (assign/b, group
`__uninitialized_copy<>()`). Generator r19/gen19p.py (kind `pair`); probe r19/d/probe19.py (pairs.tsv); plan / mk / build in r19/e.

## Rows (all byte-equal in the probe; T = the caller's binder, which already carries the std spelling)
| row | T | K / V model | caller (status at r18) |
|---|---|---|---|
| 0x00673D30 | `const pair<EBodyLocation, CWoundMorphs::CEntry>*` | engine/CWoundMorphs.h | 0x00674520 (split_fixable; PDB spelling vector<pair<EBodyLocation,CWoundMorphs::CEntry> >::operator=) |
| 0x00A5AD80 | `const pair<long, CCountedPointer<CContainmentVolume> >*` | engine/CCountedPointer.h, forward-declared pointee | 0x00A5AE00 (agree_pdb) |
| 0x00CBA460 | `const pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >*` | engine/CCountedPointer.h, forward-declared pointee | 0x00CBB020 (agree_pdb) |
| 0x00CB60F0 | `pair<CCharString, CScriptInfo>*` | engine/CScriptInfo.h (its CCharString) | 0x00CB6FD0 (agree_std) |
| 0x00A31FD0 | `pair<unsigned long, C3DHelperPoint>*` | engine/C3DHelperPoint.h, opt-in FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27 | 0x00A33D90 (split_unknown; its own self is vector<pair<unsigned long,C3DHelperPoint> >::_M_insert_overflow) |
| 0x00A6ED80 | `pair<CCharString, C3DHelperPoint>*` | engine/C3DHelperPoint.h (PASS27) + the local CCharString model of landed 0x006D3770 (no engine/CCharString.h) | 0x00A71FC0 (split_unknown; its own self is vector<pair<CCharString,C3DHelperPoint> >::_M_insert_overflow) |
- Body: `#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26`, rebuild_abi.h, the headers, stlport/fable_containers.h, then
  `template Elem* __fastcall std::__uninitialized_copy<[const] Elem*, Elem*>(...)`, Elem = std::pair<K, V>. The HEAD notes stay, marked pre-port.
  Tests unchanged.
- Catalog: CATALOG_EDITS `Module` -> `std` where it was not; ORACLE_EDITS `name` lines; DECISIONS.tsv basis `std`.
- RESIDUAL_OK: the two old spellings' text hits are other rows (the R18B "Was the generated stand-in" comments; the unqualified
  std::__uninitialized_copy text that every fable_containers row carries); the census shows no other binder at these addresses.

## Tracker moves: EXPECTED_MOVES.tsv
6 split_unknown -> agree_std: 0x00673D30, 0x00A31FD0, 0x00A5AD80, 0x00A6ED80, 0x00CB60F0, 0x00CBA460.

## LEFT (no T3 line)
- 0x00673CF0 (pair<EExpressionType, CExpressionSet::CEntry>, byte-equal): gate 6b: the landed caller 0x00674400 defines its own copy
  (56 bytes v retail 53), comdat_cmp DIFFERENT. Needs the caller TU fixed first.
- 0x006E1F80 / 0x00B0F670 (pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long,unsigned long> >, byte-equal): the
  header model emits the class vftable (C's B7 data record 0x0125FEE4, shared rows B,C); objeq / leafeq need that vftable mapping. Left
  for a kit agreed with agent C.
- 0x00BEDB60 (pair<long, CCompositeSurfaceInfo>, byte-equal with FABLE_RETAIL_PASS22_STATIC_MESH_RENDER): gate step 5 stops on the
  unbooked no-home copy ??_GCCompositeSurfaceInfo@@UAEPAXI@Z that the leaf reaches; it also made no tracker move.
- 0x009B2620 (pair<unsigned long, unsigned long>, byte-equal): one body bound under two std spellings (const by 0x009B54E0, non-const
  by 0x009B6460): an identical-code fold, so no single name.
- Compile / header gaps (header rounds): 0x004B8210 (CRuntimeQuestPersistence::CPersistInfo not in a header), 0x005E16F0
  (CAnimComponentBase.h static assert under this include set), 0x006FBAE0 (NAnimationEvents::CEvent), 0x009E6270 (CSymbolMap::CSymbolInfo),
  0x00720270 (CTCHeroMorph::CTextureLayer), 0x0081A1B0 (CTextureMorphEntry), 0x00B8EED0 (CSubtitledMessage::CCameraTag), 0x0071F180
  (CSkeletalMorphs::CEntry); 0x00673C60 / 0x00673CA0 / 0x0086ABF0 (engine/CRandomAppearanceMorph.h: cl over 150 s); NEQ:
  0x006A31D0 (CIntelligentPointer<CThing> copy 58 v 78), 0x006EFEC0 (pair<C3DVector,bool>, 56 v 56, different bytes).

## Gate
Gated at 2754b8e4b9 (`$S/gate_slot.sh bash gate19.sh P4B_R19A OUT`): `KIT_P4B_R19A_GATES_PASS` (547 s; log `logs/gate.log`).
- Step 4: 6 / 6 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf); LEAFEQ 6.
- Step 5: pk_all EQ 9, NOADDR 19, NEQ 0 (`logs/NOHOME_gained.txt`).
- Step 6b: 6 new selves; 7 identical pick-any copies in landed callers, 0 T3 debt.
- Step 8: moves 6 = EXPECTED_MOVES 6. No T3 lines.
- Earlier rounds the same day stopped on 0x00673CF0 (6b) and 0x00BEDB60 (step 5); both were taken out (LEFT).

## Landing
- **Queue subject:** `land: C6 __uninitialized_copy over std::pair<K,V>: 6 stand-in copies become fable_containers.h instantiations under their std names, 6 tracker moves (PLAN5 kit P4B_R19A)`
- **Body:** `The generated _Uninit_copy / FableCopy stand-ins whose callers bind std::__uninitialized_copy over pair<EBodyLocation,CWoundMorphs::CEntry>, pair<long,CCountedPointer<CContainmentVolume> >, pair<unsigned __int64,CCountedPointer<CActiveEntityScriptBase> >, pair<CCharString,CScriptInfo>, pair<unsigned long,C3DHelperPoint> and pair<CCharString,C3DHelperPoint> become explicit instantiations of stlport/fable_containers.h (UNINIT_COPY_FALSE_FASTCALL_PASS26) over the shared headers, byte-equal, Module std.`
