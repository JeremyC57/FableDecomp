# NE3_BODY_1: 10 bodies on their real classes (vector erase, one destructor, Resize, ClearParentHandle)

10 rows, 13 tracker moves: 6 split_unknown -> agree_std, 6 standin -> agree_pdb, 1 split_unknown -> agree_descriptive (0 descriptive lines, 0 placement lines).

**Problem.** The rows carried a propagated label (`CTCInventoryItem::OnDie`), a row-local class or a stand-in vector. No other row is changed.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- vector<T>::erase (4): explicit instantiations of stlport/fable_containers.h, form of the landed 0x00515C20; their callers already bind these names.
- Destructor 0x00A5E650: compgen=1 in both PDBs, no vftable store, the approved emission harness (owner 2026-12-19).
- CPersistContext_TransferableVector<T>::Resize (2) and CPersistContext_TransferableVectorOfSubComponents<CFeatDef>::Resize (0x00F349B0, which shared their
  stand-in name): slot 1 of each instance's RTTI table. Their erase callees 0x006C7FE0 and 0x007B48E0 are in the PB1_TINST kits with
  the same spellings this kit binds.
- NParticleEngine::CParticle / CDecal::ClearParentHandle (2): the two member vectors sit at the Ego_r.pdb offsets of each class.
- Two callees outside the kit move too, 0x006C8610 and 0x00F34580: their own names were right, and the kit respells their last wrong caller.

**Edit.** Five shared headers get one guarded opt-in each, no layout change: CCrimeWaitingForBribe.h (default constructor, FableWin.pdb), CFeatDef.h (the
destructor left implicit; compgen=1 in both PDBs), CVertexStreamFormat.h (declares the destructor for the test of 0x00A5E650), CParticle.h and CDecal.h (below).

**Pick-any homes.** 0x00AF70D0 and 0x00AF7170 are the inline ClearParentHandle bodies of the shared headers, emitted by an address helper (GOTCHAS nf86 / nf88), because the landed
0x00AF5090 and 0x00AF5430 emit the same functions as pick-any copies. comdat_cmp: IDENTICAL for both pairs. A nested opt-in spells the inner clear() as its
erase, so the rows add no speed-form copy of vector<long>::clear (home 0x00485D1A is the size form). All 12 + 11 landed users of the two headers compile to the same objects.
The first version of this kit defined both strongly and was taken back before landing.

**Tests.** One replaced: the test of 0x00A5E650 linked the row under its old class CTCInventoryItem. The new one makes the same checks on CVertexStreamFormat.
The others are unchanged.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x006B5AA0 | proven | `?erase@?$vector@U?$pair@JM@std@@V?$allocator@U?$pair@JM@std@@@2@@std@@QAEPAU?$pair@JM@2@PAU32@0@Z` | the landed vector<pair<long,float>>::resize that calls it fixes the element type and binds erase |
| 0x006C9DE0 | proven | `?Resize@?$CPersistContext_TransferableVector@U?$pair@JPAVCOpinionDeed@@@std@@@@EAEXJ@Z` | RTTI class table 0x0125e9dc slot 1; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007B5310 | proven | `?Resize@?$CPersistContext_TransferableVector@VCCrimeWaitingForBribe@@@@EAEXJ@Z` | RTTI class table 0x0126d7f8 slot 1; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x00A39550 | proven | `?erase@?$vector@U?$pair@KJ@std@@V?$allocator@U?$pair@KJ@std@@@2@@std@@QAEPAU?$pair@KJ@2@PAU32@0@Z` | the landed vector<pair<unsigned long,long>>::resize that calls it fixes the element type and binds erase |
| 0x00A5E650 | proven | `??1CVertexStreamFormat@@UAE@XZ` | destroys DataElements at +4 and tail-calls ~CBaseClass (Ego_r.pdb layout) |
| 0x00AB3FB0 | proven | `?erase@?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEPAU_D3DVERTEXELEMENT9@@PAU3@0@Z` | the landed vector<_D3DVERTEXELEMENT9>::resize that calls it fixes the element type and binds erase |
| 0x00AE6430 | proven | `?erase@?$vector@VC3DQuad2@@V?$allocator@VC3DQuad2@@@std@@@std@@QAEPAVC3DQuad2@@PAV3@0@Z` | the landed vector<C3DQuad2>::resize that calls it fixes the element type and binds erase |
| 0x00AF70D0 | proven | `?ClearParentHandle@CParticle@NParticleEngine@@QAEXJ@Z` | uses PrimIDList at +0x84 and ParentHandleList at +0x90, matching the Ego_r.pdb layout of CParticle |
| 0x00AF7170 | proven | `?ClearParentHandle@CDecal@NParticleEngine@@QAEXJ@Z` | uses PrimIDList at +0x5c and ParentHandleList at +0x68, matching the Ego_r.pdb layout of CDecal |
| 0x00F349B0 | proven | `?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCFeatDef@@@@EAEXJ@Z` | RTTI class table 0x01301c54 slot 1; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 10 rows, none new.

**Definers.** The ten new selves were compared with every landed object that defines one of them (gate step 3d's definer census, before the build): two landed copies (00af5430, 00af5090), both identical to the kit's.

**Move prediction corrected after the build.** One, checked by hand; the build's own tracker records (base.json, after.json) then agree with the list.
- 0x006C7FE0 -> agree_descriptive (not predicted): self_symbols.tsv and descriptive_names.tsv hold its vector `erase` name at HEAD (basis one-source); the last made-up binding, `COpinionDeedRecordVector::erase` in 0x006C9DE0, goes with this kit.

**Residual names.** `CRetailVector_pod8::erase` stays in the text of eight other landed rows (own definitions or comments). Checked by compiling all 28 rows that
name it: none binds the old spelling (logs/residual_pod8_erase.txt; one hand-written RESIDUAL_OK.tsv line).

## Landing
- Queue subject: `land: Ten vector, destructor, Resize and particle bodies take their real classes and names, 12 tracker moves (kit NE3_BODY_1)`
- Body: `Four vector erase instances, a compiler-generated destructor, three Resize overrides and two ClearParentHandle bodies move from stand-in models to the shared headers.`

**One more expected move, added before landing (2026-12-22).** 007b48e0 split_unknown -> agree_descriptive: its home has the right name since PB1_TINST landed, so this kit removes the last old spelling.
