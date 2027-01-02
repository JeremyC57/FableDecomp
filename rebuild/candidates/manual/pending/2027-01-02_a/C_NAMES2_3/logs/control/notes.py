T='; new test on the object'; M='best-evidence:header-template-instance'; A='no PDB has STLport; '; U='thin row of 0x0092B2B0; element CThingGameObject* in place of a made-up type'+T
CALLERS=[]
MODEL={'0092b2b0':'unit of the seven functions of std::list<CThingGameObject*> on the shared header; element type of FableWin.pdb'+T,
**{a:U for a in('0092b230','0092b240','0092b250','0092b260','0092b270','0092b290')},
'00ad01f0':'_S_minimum of the tree map<unsigned long, float>, not of the node base 0x0041C7E0'+T,
'0041c7e0':'body from the shared header; strong to pick-any (MAY line of main)'+T}
P='list<CThingGameObject*> of ai_state_group_apprentice_hero.obj; the seven functions stand together behind CAIStateGroup_ApprenticeHero::Update 0x0092B110, in the order in which VC7.1 writes the helpers of size() 0x0092B2B0 (FableWin.pdb): '
BASIS={'0092b230':(M,A+P+'constructor of the const_iterator'),'0092b240':(M,A+P+'operator++ of the const_iterator'),'0092b250':(M,A+P+'begin() const'),'0092b260':(M,A+P+'end() const'),
'0092b270':(M,A+P+'__distance; 0x0092B290 has the same bytes, the two are told apart by order'),'0092b290':(M,A+P+'distance; 0x0092B270 has the same bytes, the two are told apart by order'),
'00ad01f0':(M,A+'one of three such functions in lib_3d_quadric_optimiser_internals.obj (0x00ACF450, 0x00AD01F0, 0x00AD0250), paired by order only with the three trees copied there: 0x00AD3A10, 0x00AD4210, 0x00AD5920')}
HOMES={}
CAND=r'_S_minimum|CThingGameObject\s*\*?\s*>|TGameObjectList|FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX|FABLE_RETAIL_STLP_VSYNC_LIST'
RELABEL={'0092b2b0': ('std::list<CThingGameObject*>', 'size'), '0092b230': ('std::_List_iterator<CThingGameObject*,std::_Const_traits<CThingGameObject*> >', '_List_iterator'), '0092b240': ('std::_List_iterator<CThingGameObject*,std::_Const_traits<CThingGameObject*> >', 'operator++'), '0092b250': ('std::list<CThingGameObject*>', 'begin'), '0092b260': ('std::list<CThingGameObject*>', 'end'), '0092b270': ('std', '__distance<std::_List_iterator<CThingGameObject*,std::_Const_traits<CThingGameObject*> > >'), '0092b290': ('std', 'distance<std::_List_iterator<CThingGameObject*,std::_Const_traits<CThingGameObject*> > >'), '00ad01f0': ('std::_Rb_tree<unsigned long,std::pair<const unsigned long,float> >', '_S_minimum')}
IDENT={'00662820':('?IsAnimCombinationAnim@CThingCreatureBase@@QBE_NJ@Z','text and test as they are; its old line in self_symbols.tsv is replaced'),
'009c7ef0':('?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z','text and test as they are; its old line in self_symbols.tsv is replaced')}
