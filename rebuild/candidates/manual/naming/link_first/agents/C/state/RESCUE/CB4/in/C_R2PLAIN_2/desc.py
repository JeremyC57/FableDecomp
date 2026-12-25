B="the PDB builds use another STL, so no PDB lists STLport's inner helpers; "
A="the PDBs list no instance of this template; "
C='one-source:caller-binding'; Y='layout:stlport'
T="STLport's __false_type forwarder of %s, its only callee; the element type is that callee's; unreferenced in Fable.exe"
P="pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> of 24 bytes, "
F="pair<unsigned long, CDefinitionManager::CDefClassInfo> of 24 bytes, "
D={
'00592d68':(Y,B+T%'__copy 0x005926CE'),
'005ba81b':(Y,B+T%'the __copy instance that it calls'),
'005f823b':(Y,B+T%'__copy 0x005F7B76'),
'005f8250':(Y,B+T%'the __copy instance that it calls'),
'005f8310':(Y,B+T%'the __copy instance that it calls, with a const source'),
'005f870c':(Y,B+T%'the __copy_backward instance that it calls'),
'005f8dfd':(Y,B+T%'__copy_backward 0x005F7E23'),
'00655df6':(Y,B+T%'the __copy instance that it calls'),
'00655e2b':(Y,B+T%'the __copy_backward instance that it calls'),
'00cb93e0':(C,B+P+"called only by __adjust_heap 0x00CB9FA0"),
'00cb9fa0':(C,B+P+"called by __pop_heap 0x00CBA750"),
'00cba750':(C,B+P+"called by sort_heap 0x00CBB9D0 and __partial_sort 0x00CBBEB0"),
'00cbb9d0':(C,A+P+"called only by __partial_sort 0x00CBBEB0"),
'00cbbe50':(C,B+P+"called only by __final_insertion_sort 0x00CBC2B0"),
'00cbbeb0':(C,B+P+"makes the heap with 0x00CBA750 and sorts it with sort_heap 0x00CBB9D0"),
'00cbc2b0':(C,B+P+"insertion sort 0x00CBBE50 of the first 16 elements, then the unguarded one"),
'009b8ca0':(C,A+F+"pops the heap with 0x009B8770"),
}
