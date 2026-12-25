TITLE='NROWS landed rows take the names of STLport and of the PDBs'
PROBLEM='Rows and their callers had stand-in names for template functions, such as `CForwarder_00592d68`, `SElement24` and `Pair_00cb9fa0`. Callers and homes used different names for one address, so a link left the reference open.'
ITEMS=['**0x00F344C0 is the constructor of `CFeatDef`**, `??0CFeatDef@@QAE@XZ`. The name stands in FableWin.pdb only. It stores the class table 0x012FB778, which is that of `CFeatDef` (RTTI). The name at HEAD was `CVtable_012fb778`. The unit also writes an unused copy of the constructor of `CSubDefClassBase`, as the landed 0x00F336F0 does; `PK_DEBT.tsv` books it. COPYLINE',
'**0x00773C00 `CTCShop::SetStockState`** takes the enumeration `CTCShop::ESTOCK_STATE`, as both PDBs have it, not `long`.',
'**Nine rows of STLport\'s copy helpers** (0x00592D68 to 0x00655E2B) pass their arguments on to one callee. They are the `__false_type` forms of `__copy_ptrs`, `__copy_backward_ptrs` and `__copy_backward_aux`, compiled from stlport/fable_containers.h.',
'**Eight rows are heap and sort functions of two element types**: seven of `pair<unsigned __int64, CPersistInfo>` for `CRuntimeScriptedEntityPersist`, and `sort_heap` 0x009B8CA0 of `pair<unsigned long, CDefClassInfo>` for `CDefinitionManager`. Both types have 24 bytes.',
'**Four `WriteToFile` functions of mesh chunks** (0x00AA4CA0, 0x00AA98B0, 0x00AB9AF0, 0x00ABFF70) use the shared retail class. They name the base function 0x00AA78C0 `CChunkedFileSuperChunk::WriteToFile`.']
DIRECTION='No old name is in a PDB where the new one is not.'
SIGS='Two differ from the PDB and stay, because the PDB builds use another STL: `CVectorMap::LowerBound`, which returns STLport\'s plain pointer (0x00447C80), and `vector<T>::resize(n, const T&)` (0x00486189).'
OPEN='Eight rows keep a wrong name of their own; the kit changes only names that they call. They are the thing-search members 0x005C0D9D and 0x00685EE0, 0x009685C0 `InitStateGroup`, the deleting destructor 0x0070B680, and the list destructors 0x00AEB970, 0x00AEC910, 0x00AEC980 and 0x00AEC9D0.'
SUBJECT='NROWS heap, sort, copy and mesh-chunk rows take their STLport and PDB names'
BODY='Heap, sort and copy helpers had stand-in names, and callers used other names than the homes. They take the STLport 4.6 names with their element types. One constructor is that of CFeatDef, and four mesh-chunk functions use the shared retail classes. No shared header changes.'

ITEMS.append('**0x0042D201 `map<EUsedKeys, long>::operator[]`** has the allocator argument in its name now, as in both PDBs (Ego_r.pdb 0x0043A83F, FableWin.pdb 0x01B128E5). Its three landed callers 0x0041DF10, 0x0041E10D and 0x0041E16E called a `CKeyMap::operator[]`; they use the map of stlport/fable_map.h.')
