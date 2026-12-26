TITLE='two landscape classes have the PDB names behind their class tables, NROWS rows'
SUBJECT='land: two landscape classes have the names of the PDBs behind their class tables, NROWS rows'
BODY='Three virtual functions of CEngineLandscapeRenderer and CLandscapePatchTesselator stood under names that differ from the ones in the class tables 0x012A2B54 and 0x012A2B3C. They have the names of the PDBs and stand on the shared headers now.'
PROBLEM='The class tables 0x012A2B54 (`CEngineLandscapeRenderer`) and 0x012A2B3C (`CLandscapePatchTesselator`) name three functions whose own rows had other names: slot 10 of the first, slots 3 and 4 of the second. So the tables in 0x00B67920 and 0x00B69000 pointed at names without a home.'
ITEMS=['**The three functions.** 0x00B6CA10 `PeekSceneFilterFlags` was a public function that is not virtual, on a local model of the class. 0x00B6C980 `GetSizeOfVertex` was a free function; it returns `sizeof(CTVertexLandscapeBackground)`, 24 bytes. 0x00B6CCF0 `SetBridgeVertexBufferSize` was a member of a made-up derived class and called a made-up buffer class; it calls `vector<CTVertexLandscapeBackground>::resize` now. All three names, with their access, are in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.',
'**The rows with the tables do not change.** 0x00B67920 and 0x00B69000 already name the right functions; after the kit and C_SHADERBASE_1, which holds the deleting destructor 0x00B6CAB0 of slot 0, every slot of both tables has a home. The two kits share no file; they may land in either order.']
OPEN='Nothing of this kit.'
WHAT={}
TESTS='The tests of 0x00B6CA10, 0x00B6C980 and 0x00B6CCF0 change. Each had its own copy of the function or a local model; it calls the row\'s own object now and checks the same values as before.'
COMMENTS='0x00B6CCF0, 0x00B6CA10 and 0x00B6C980 have new head comments.'
