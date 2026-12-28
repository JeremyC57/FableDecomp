TITLE='three STLport functions and CScriptedMapBrush::GetGameArea under their own names, 5 rows'
SUBJECT='std::__copy and std::__uninitialized_fill_n for two element types stand on the shared templates, GetGameArea on its class (5 rows)'
BODY='Three functions that vectors call had descriptive names and local classes, so their callers, which use the shared templates, called a name without a home. They are instances of the templates now, under the names that the callers use. 0x0082E280 was the function M of a made-up class; it is CScriptedMapBrush::GetGameArea. In 0x004FE510 only a comment changes. The four rows get a new test that links the object of the row.'
PROBLEM='The callers 0x0081D9F0, 0x00B97CB0 and 0x00B98170 call `std::__copy` and `std::__uninitialized_fill_n`; the rows at these addresses had other names, so calltgt.py and twoname.py stopped on them in the kit C_FILLINSERT_1.'
FROM=', open work of C_FILLINSERT_1 and C_MAPBRUSH_1'
SLOTLINE=''
WHAT={}
TOP=''
ITEMS=['''**0x00819440**, `std::__copy` for `pair<unsigned long, CSkeletalMorphs::CEntry>`, called by the `resize` of that vector, 0x0081D9F0. The local struct SElement12 is gone.''',
'''**0x00B95FA0**, `std::__uninitialized_fill_n`, and **0x00B967C0**, `std::__copy`, both for `CCountedPointer<CEngineSceneGrid>`. The callers are `_M_insert_overflow` 0x00B97CB0 and `resize` 0x00B98170 of `vector<CCountedPointer<CEngineSceneGrid> >`. The row 0x00B967C0 gave its functions a local CCountedPointer; the shared one has the same bytes.''',
'''**0x0082E280, CScriptedMapBrush::GetGameArea() const**, in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, scripted_map_brush.cpp 65 to 71. It returns the box at +0x38. The callers 0x008203A0 and 0x00820B80 use the name already. The six other rows from 0x0082E250 to 0x0082E3D0 have their PDB names.''',
'''**0x004FE510, CWorldMap::ApplyScriptedMapBrush**: the head comment gave 0x0042B467 as the `find` of the map. It is `_M_find` of the tree; `find` 0x0042BEF2 is expanded.''']
TESTS='0x00819440, 0x00B95FA0, 0x00B967C0 and 0x0082E280 get a new test that links the object of the row. The old test of 0x0082E280 was empty (it printed one line), the other three ran a model. Every range of a small array is copied to every place that `__copy` allows; the counted pointers are checked by their counts, and each object that loses its last pointer must be deleted once together with its counter. 16 controls were run, each with one error in the function, and the tests failed on every one of them. 0x004FE510 keeps its test.'
COMMENTS='The head comments of the four rows are written anew.'
OPEN=''
