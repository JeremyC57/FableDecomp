B="the PDB builds use another STL, so no PDB lists STLport's inner members; "
A="the PDBs list no instance of this template; "
C='one-source:caller-binding'
D={
'00451182':(C,B+"called by the tree constructor 0x00451998 of map<EOpinionDeedType,bool> 0x00453465"),
'00528610':(C,B+"the tree of CThingManager's NPCNameMap; called by map<unsigned __int64, pair<CCharString,CWideString> >::operator[] 0x0052B8B0"),
'0065571a':(C,A+"front end of __uninitialized_fill_n 0x00612860, which vector<C2DCoordI>::_M_fill_insert 0x00656A40 calls too; no direct call to this copy in Fable.exe"),
'006baf40':(C,B+"it calls 0x006B9ED0 and 0x006BAD60, the helpers of the sort of pair<unsigned long, CCountedPointer<CFaction> >"),
'008aca50':(C,B+"the vector of CScriptThing (0xc bytes, vtable slot 0 is its destructor); called by reserve 0x008ACD30 of the same vector"),
'00cd2410':(C,B+"called by RunCutsceneMacro 0x00CBFB7D on its map<CCharString, CScriptGameResourceObjectScriptedThingBase>"),
'00cd2d28':(C,"the PDBs list no instance of this template with these arguments; called by RunCutsceneMacro 0x00CBFB7D on a vector<CScreenFilterSThingByPass>"),
}
