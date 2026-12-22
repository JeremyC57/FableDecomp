# NE3_BODY_1: 10 bodies on their real classes (vector erase, one destructor, Resize, ClearParentHandle)

10 rows, 12 tracker moves: 6 split_unknown -> agree_std, 6 standin -> agree_pdb (0 descriptive lines, 0 placement lines).

**Problem.** The rows carried a propagated label (`CTCInventoryItem::OnDie`), a row-local class or a stand-in vector. No other row is changed.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- vector<T>::erase (4): explicit instantiations of stlport/fable_containers.h, form of the landed 0x00515C20; their callers already bind these names.
- Destructor 0x00A5E650: compgen=1 in both PDBs, no vftable store, the approved emission harness (owner 2026-12-19).
- CPersistContext_TransferableVector<T>::Resize (2) and CPersistContext_TransferableVectorOfSubComponents<CFeatDef>::Resize (0x00F349B0, which shared their
  stand-in name): slot 1 of each instance's RTTI table. Their erase callees 0x006C7FE0 and 0x007B48E0 are in the PB1_TINST kits with
  the same spellings this kit binds.
- NParticleEngine::CParticle / CDecal::ClearParentHandle (2): the two member vectors sit at the Ego_r.pdb offsets of each class.
- Two callees outside the kit move too, 0x006C8610 and 0x00F34580: their own names were right, and the kit respells their last wrong caller.

**Edit.** Five shared headers get one guarded opt-in each, no layout change: four for the rows, CCrimeWaitingForBribe.h (default constructor, FableWin.pdb), CDecal.h and CParticle.h
(declaration of the out-of-line copy), CFeatDef.h (the destructor left implicit; compgen=1 in both PDBs). A fifth, CVertexStreamFormat.h, declares the destructor for the test of 0x00A5E650.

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

## Landing
- Queue subject: `land: Ten vector, destructor, Resize and particle bodies take their real classes and names, 12 tracker moves (kit NE3_BODY_1)`
- Body: `Four vector erase instances, a compiler-generated destructor, three Resize overrides and two ClearParentHandle bodies move from stand-in models to the shared headers.`
