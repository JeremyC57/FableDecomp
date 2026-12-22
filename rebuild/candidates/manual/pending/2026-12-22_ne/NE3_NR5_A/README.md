# NE3_NR5_A: the persist rows of CSoundDef take their template instances, and four single rows

27 rows, 32 tracker moves: 2 split_fixable -> agree_pdb, 1 standin -> agree_pdb, 4 split_unknown -> agree_std, 3 agree_unverified -> agree_pdb, 6 split_unknown -> agree_descriptive, 12 split_unknown -> agree_pdb, 1 agree_std -> agree_pdb, 1 standin -> agree_descriptive, 1 standin -> agree_std, 1 agree_unverified -> agree_descriptive (7 descriptive lines added, 1 placement line).

**Problem.** The five vectors of CSoundDef are saved and loaded through CPersistContext::TransferVector, GFSerialiseVectorBinaryOut / BinaryIn and CPersistTraits. The landed rows modelled each instance with row-local
element structs and vectors, so one function had two or three names in the tracker (split_unknown). The four single rows had a generated wrapper name or a stand-in.

**Names.** From the reviewed research list NR5 (link_first/agents/NR/NR5).
- 0x0046A9CE CSoundDef::Transfer names the member and so the element type of every instance below it: vector<CSoundBankEntry>, <CAtmosBankEntry>, <CMusicEntry>, <CMusicSetEntry>, <CReverbEnvironmentEntry>.
- GFSerialiseVectorBinaryOut / BinaryIn (10 rows) and CPersistTraits<T>::TransferBinaryOut / BinaryIn (5 rows): the PDBs list these instances, except 0x0046B0D6.
- TransferVector<T>(vector<T>&) (5 rows) is descriptive: the PDBs list only the two-argument form (const char*, vector&); retail takes the vector alone and pushes its own empty key, as in the landed 0x00466A47.
- 0x0046B0D6 is descriptive: the PDBs keep only the other overload of this instance, the one that returns the value.
- 0x004453E0 and 0x00453210 stand in FableWin.pdb (one PDB). 0x00788DA3 is descriptive and 0x0084A950 a placement guess (its bytes are shared by every instance of the operator).
- 0x0046BF72 vector<CReverbEnvironmentEntry>::resize(unsigned int) had a vector model without the allocator argument; its caller 0x0046BE89 binds the full name now, so its own model gets the parameter.
- Four rows outside the kit move, because the kit respells their last wrong caller; their own names were right already (so do the callees 0x0046BBA2 and 0x0046BBDB of 0x0046BB59): 0x00445270 (caller 0x004453E0), 0x004516E7 (0x00453210), 0x0046ACA8 (0x0046AB33), 0x0080DF20 (0x00788DA3 had its name).
- 0x0046BB59 vector<CMusicSetEntry>::resize(n, const T&) leaves its row-local CRetailVector_elem12 for the shared STLport body (form of the landed 0x0046ACCE).
- Not in this kit: the resize bodies 0x0046B144 and 0x0046BF98 (claimed by another lane) keep their wrong row-local names. The rows here bind the vector<T>::resize names, so both stay split.

**CDefString.** 0x0046B03A, 0x0046B422 and 0x0046B4AB also correct their copy of ??0CDefString@@QAE@XZ: the size pragma now stands after the includes, so the copy is retail's 9 bytes 8B C1 C7 00 FF FF FF FF C3
instead of the 6-byte size form. The home 0x0042D9D0 follows in TH1's CDefString kit. Their own functions are unchanged.

**Edit.** engine/CSoundDef.h gets one guarded opt-in, FABLE_RETAIL_CSOUNDDEF_ENTRY_CTORS (the default constructors of the entry classes); no layout change. Checked on every landed row that reaches the header
through includes: 20 rows compiled with the old and the new header, all 20 objects identical in every defined symbol.

**Tests.** Unchanged; all 27 pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x004453E0 | proven | `?reset@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@QAEXPAVCMultiStatBar@NPlayerGui@@@Z` | FableWin.pdb has the name; in FableWin reset(T*) of each CCountedPointer is the wrapper that only calls Reset(T*), here 0x00445270. |
| 0x00453210 | proven | `??0?$CArray@M@@QAE@IABM@Z` | FableWin.pdb has the name (definition_manager.obj, the same two arguments, the same single call); the row stands in that compiland in retail too. |
| 0x0046A9CE | caller | `?Transfer@CSoundDef@@UAEXAAVCPersistContext@@@Z` | caller; CSoundDef::Transfer keeps its name and binds the five TransferVector instances |
| 0x0046AA63 | descriptive | `??$TransferVector@VCSoundBankEntry@@@CPersistContext@@QAEXAAV?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@@Z` | called by CSoundDef::Transfer 0x0046A9CE on its vector<CSoundBankEntry>. Ego_r.pdb and FableWin.pdb |
| 0x0046AA91 | proven | `??$GFSerialiseVectorBinaryOut@VCSoundBankEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CSoundBankEntry> 0x0046AA63. |
| 0x0046AB33 | proven | `??$GFSerialiseVectorBinaryIn@VCSoundBankEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CSoundBankEntry> 0x0046AA63. |
| 0x0046ABD6 | proven | `?TransferBinaryIn@?$CPersistTraits@VCSoundBankEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCSoundBankEntry@@@Z` | Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryIn<CSoundBankEntry> 0x0046AB33. |
| 0x0046AFC6 | descriptive | `??$TransferVector@VCAtmosBankEntry@@@CPersistContext@@QAEXAAV?$vector@VCAtmosBankEntry@@V?$allocator@VCAtmosBankEntry@@@std@@@std@@@Z` | called by CSoundDef::Transfer 0x0046A9CE on its vector<CAtmosBankEntry>. Ego_r.pdb and FableWin.pdb |
| 0x0046AFF4 | proven | `??$GFSerialiseVectorBinaryOut@VCAtmosBankEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCAtmosBankEntry@@V?$allocator@VCAtmosBankEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CAtmosBankEntry> 0x0046AFC6. |
| 0x0046B03A | proven | `??$GFSerialiseVectorBinaryIn@VCAtmosBankEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCAtmosBankEntry@@V?$allocator@VCAtmosBankEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CAtmosBankEntry> 0x0046AFC6. |
| 0x0046B0D6 | descriptive | `?TransferBinaryIn@?$CPersistTraits@VCAtmosBankEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCAtmosBankEntry@@@Z` | the PDBs keep only the value-returning overload of this instance; the void form is the one all |
| 0x0046B3F4 | descriptive | `??$TransferVector@VCMusicEntry@@@CPersistContext@@QAEXAAV?$vector@VCMusicEntry@@V?$allocator@VCMusicEntry@@@std@@@std@@@Z` | called by CSoundDef::Transfer 0x0046A9CE on its vector<CMusicEntry>. Ego_r.pdb and FableWin.pdb |
| 0x0046B422 | proven | `??$GFSerialiseVectorBinaryOut@VCMusicEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCMusicEntry@@V?$allocator@VCMusicEntry@@@std@@@std@@@Z` | Ego_r.pdb + FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CMusicEntry> 0x0046B3F4. |
| 0x0046B46E | proven | `?TransferBinaryOut@?$CPersistTraits@VCMusicEntry@@@@QAEXAAVCDataOutputStream@@ABVCMusicEntry@@@Z` | Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryOut<CMusicEntry> 0x0046B422. The earlier text took both arguments as pointers. |
| 0x0046B4AB | proven | `??$GFSerialiseVectorBinaryIn@VCMusicEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCMusicEntry@@V?$allocator@VCMusicEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CMusicEntry> 0x0046B3F4. |
| 0x0046B545 | proven | `?TransferBinaryIn@?$CPersistTraits@VCMusicEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCMusicEntry@@@Z` | Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryIn<CMusicEntry> 0x0046B4AB. The earlier text took both arguments as pointers. |
| 0x0046B92A | descriptive | `??$TransferVector@VCMusicSetEntry@@@CPersistContext@@QAEXAAV?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@@Z` | called by CSoundDef::Transfer 0x0046A9CE on its vector<CMusicSetEntry>. Ego_r.pdb and FableWin.pdb |
| 0x0046B958 | proven | `??$GFSerialiseVectorBinaryOut@VCMusicSetEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CMusicSetEntry> 0x0046B92A. |
| 0x0046B9B0 | proven | `??$GFSerialiseVectorBinaryIn@VCMusicSetEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CMusicSetEntry> 0x0046B92A. |
| 0x0046BB59 | proven | `?resize@?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@QAEXIABVCMusicSetEntry@@@Z` | STLport 4.6 vector<T>::resize(n, const T&), form of the landed 0x0046ACCE. Its caller GFSerialiseVectorBinaryIn<CMusicSetEntry> 0x0046B9B0 binds it. |
| 0x0046BE1F | descriptive | `??$TransferVector@VCReverbEnvironmentEntry@@@CPersistContext@@QAEXAAV?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@@Z` | called by CSoundDef::Transfer 0x0046A9CE on its vector<CReverbEnvironmentEntry>. Ego_r.pdb and FableWin.pdb |
| 0x0046BE4D | proven | `??$GFSerialiseVectorBinaryOut@VCReverbEnvironmentEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the save arm of CPersistContext::TransferVector<CReverbEnvironmentEntry> 0x0046BE1F. |
| 0x0046BE89 | proven | `??$GFSerialiseVectorBinaryIn@VCReverbEnvironmentEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@@Z` | Ego_r.pdb / FableWin.pdb name this instance; the load arm of CPersistContext::TransferVector<CReverbEnvironmentEntry> 0x0046BE1F. |
| 0x0046BF1C | proven | `?TransferBinaryIn@?$CPersistTraits@VCReverbEnvironmentEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCReverbEnvironmentEntry@@@Z` | Ego_r.pdb + FableWin.pdb; only caller GFSerialiseVectorBinaryIn<CReverbEnvironmentEntry> 0x0046BE89. |
| 0x0046BF72 | proven | `?resize@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@QAEXI@Z` | the catalog label "$E1" is a stray; the only caller is GFSerialiseVectorBinaryIn<CReverbEnvironmentEntry> |
| 0x00788DA3 | descriptive | `??0?$pair@V?$CIntelligentPointer@VCThing@@@@M@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABM@Z` | one PDB module (FableWin.pdb tc_trap.obj) has this instance; its only caller is the unlanded make_pair 0x00788EF5 |
| 0x0084A950 | placed | `??$?8VCThingCreatureBase@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z` | placed (rebuild/oracles/placement_guesses.tsv): FableWin.pdb creature_action.obj has this instance only, and the row stands in the creature_action run. Form of the landed 0x005CBDFA. |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 27 rows, none new.

**Definers.** The 27 new selves were compared with every landed object that defines one of them (gate step 3d's definer census over all landed objects, before the build): one landed copy, identical to the kit's.

## Landing
- Queue subject: `land: the persist rows of CSoundDef take their template instances, and four single rows their names, 32 tracker moves (kit NE3_NR5_A)`
- Body: `TransferVector, GFSerialiseVectorBinaryOut / BinaryIn and CPersistTraits instances of the five CSoundDef vectors on the shared header; three rows also emit retail's CDefString constructor copy.`
