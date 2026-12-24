import re
_S=lambda r:open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_R2PLAIN_5/src/'+r+'.cpp').read()
def _l(r,k):
    x=[l for l in _S(r).split('\n') if k in l]; return x[0] if x else k
_T='std::pair<EHeroMorphType, CTextureMorphEntry>'
C=[('00819b10',_l('00819b10','// _global::_Push_heap('),'// std::__push_heap of '+_T+' -- heap sift-up of hero texture-morph entries by morph type'),
('00819b10','landed _Adjust_heap','landed __adjust_heap'),
('006baa40','CMember_006ba420 member at','CCharString member at') if 0 else ('006baa40','zzz','zzz'),
('007ece60','// CTCCarriedActionUseBase::vfunc_32(CThingCreatureBase* user)','// CTCCarriedActionUseBase::OnActionUseInHand(CThing& user)'),
('00669df0',' (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins)',''),
('005156d0','// CRetailVector_char_005156d0::clear() -- erase(begin(), end()) on a byte vector with','// std::vector<unsigned long>::clear() -- erase(begin(), end()) with'),
('005156d0','// The manifest label (CComponent::SetParentColour) is propagated; the caller is','// The caller is'),
('005156d0',' Named by what it does.',''),
('005bac98','// RBTree_FindNode @ 0x005bac98\n','// std::_Rb_tree::_M_lower_bound of map<long, CEnginePrimitiveHandle> @ 0x005BAC98\n'),
('007770c0',_l('007770c0','// _global::UninitCopy_KeyCameraRecord36_007770c0('),'// std::__uninitialized_copy of CTCShop::GoodsPlace -- copies [first, last) of 0x24-byte records into raw storage, returns the advanced result'),
('007770c0','catalog `_Move<CTCCameraPointScriptedSpline::CKeyCamera*>` is propagated -- the body is','the body is'),
('007770c0',' and CKeyCamera is 0x38 bytes in Ego_r.pdb',''),
('00812840',_l('00812840','// SGroupMemberPair_00812840::'),'// std::pair<const unsigned __int64, CGroupMemberData> copy constructor: copies the 64-bit key and the member data'),
('00812840',"// instantiated for the map value_type (the catalog's argument is `pair<unsigned __int64,CGroupMemberData>`). The key\n",'// Instantiated for the map value_type. The key\n'),
('0083b120',_l('0083b120','// std::_Rb_tree<CUnprovenKey'),'// std::_Rb_tree::find of map<EDamageAttribute, CHeroStatIncreaseData> -- STLport 4.6 find(const key&) const: lower-bound walk from the root, end() unless the found key is not greater; iterator returned through the hidden pointer'),
('0083b120',"// Types: unproven -- no retail evidence names this instantiation's key/value, so they are the per-instantiation\n//   placeholders CUnprovenKey/Value/KeyOfValue_0083b120 (key signed (jl/jge) or unobserved); every row of the instantiation shares them.\n",''),
('00a3ec30',': this body walks a list of POINTERS at +0x4c and calls a virtual on each, so the class is named by address',': this body walks a list of POINTERS at +0x4c and calls a virtual on each'),
('00a3ebf0',' (the CEngineManager list sits at +4); the class is named by address',' (the CEngineManager list sits at +4)'),
('00a3ecb0',"the sound module is absent from the PDBs, so the\n//   slot keeps the lane's vfunc_N name.","the sound module is absent from the PDBs."),
]
C=[c for c in C if c[1]!='zzz']
for _r,_e,_k in (('0057f906','pair<void* const, float>','map'),('005ba9f9','EClothingSuitPart','set')):
    C+=[(_r,'// Distance(const SIterator&, const SIterator&) -- count the','// std::__distance of _Rb_tree_iterator<'+_e+'> -- counts the'),(_r,'call Successor','call 0x004292C0'),(_r,' The manifest label is\n// propagated; names are descriptive. One of 8 bodies of this shape.','')]
_a=_S('00476f4f'); _i=_a.find('// CArray<std::pair<unsigned_long, ...> >::resize'); _j=_a.find('instead of 8).\n')
if _i>=0: C.append(('00476f4f',_a[_i:_j+len('instead of 8).\n')],'// std::vector<CEnvironmentThemeDef>::resize(n, value): the shape of 0x00475E92, with sizeof(T) == 0xc4 (196) instead of 8.\n'))
