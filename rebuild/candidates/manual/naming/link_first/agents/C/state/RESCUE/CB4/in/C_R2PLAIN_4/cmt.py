import re
_S=lambda r:open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_R2PLAIN_4/src/'+r+'.cpp').read()
def _l(r,k):
    x=[l for l in _S(r).split('\n') if k in l]; return x[0] if x else k
_f='forwarder: destroys'
C=[('0122ae30','// GlobalMethodTailThunk_0122ae30() -- the exit-time destruction','// The exit-time destruction'),
('00901596',"// CAggregate_00901596::~CAggregate_00901596() -- implicit destructor: members at +0x24, +0x1c, +0x14 destroyed out of line, the +0 member by tail call","// CAIStateGroup_StealStealableItem::~CAIStateGroup_StealStealableItem() -- implicit destructor: the CIntelligentPointer members at +0x24, +0x1c, +0x14, then the base by tail call"),
('00901596',_l('00901596','// Retail bytes:'),'// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x24] ; call 0x00A01C10 ; lea ecx,[esi+0x1c] ; call 0x00A01C10 ; lea ecx,[esi+0x14] ; call 0x00A01C10 ; mov ecx,esi ; pop esi ; jmp 0x008FD288'),
('00901596',"// Implicit (compiler-generated) destructor of a non-polymorphic aggregate: members are destroyed\n// in reverse declaration order through their out-of-line destructors and the first member's\n// destructor (@ 0x008FD288) is reached by tail call. Member types are named from the destructor\n// labels when unique, else by the destructor address. The manifest label (`_Dest_val<...>` /\n// `~allocator<CMacro>,CMacro>`) is propagated. One of 13 bodies of this shape.\n","// The members are destroyed in reverse declaration order (0x00A01C10 = ~CIntelligentPointer), then the base class (@ 0x008FD288) by tail call.\n"),
('009f1540','// CCodeSectionManager::ScalarDeletingDestructor(unsigned flags) -- destroy','// CCodeSectionManager scalar deleting destructor -- destroy'),
('00528610','// CNPCNameMapTree::_M_lower_bound(const unsigned __int64& k) const -- STLport _Rb_tree::_M_lower_bound of','// std::_Rb_tree::_M_lower_bound(const unsigned __int64& k) const of'),
('006baf40','// SGI __final_insertion_sort<SElement12*, Compare>(12-byte elements)','// std::__final_insertion_sort of pair<unsigned long, CCountedPointer<CFaction> >'),
('006baf40',' The manifest label (`make_heap`)\n// is propagated; the body is SGI\'s. One of 25 bodies of this shape.',''),
('00b7fce0','the CArray (STLport vector<CTVertexWaterBackground>) resize(size_type,','std::vector<CTVertexWaterBackground>::resize(unsigned int,'),
('008aca50',"// CRetailVector_poly0xc::~CRetailVector_poly0xc() -- destroys the polymorphic 0xc-byte elements through vtable slot 0, frees the buffer","// std::vector<CScriptThing>::_M_clear() -- destroys the 0xc-byte elements through vtable slot 0, frees the buffer"),
('008aca50','// Destructor of a retail std::vector {first, last, end} whose elements are polymorphic: each','// The elements are polymorphic: each'),
('008aca50',' The element type is only known by its size and virtual\n// destructor. One of 19 bodies of this shape.',''),
]
for _r,_c in (('008fd8d7','CAIStateGroup_MeleeCombatNearbyBase'),('008fe094','CAIStateGroup_MinionReactToCrime'),('008fe5dd','CAIStateGroup_EatAtTable')):
    C.append((_r,'// _Dest_val<std::allocator<...>,...> @ 0x'+_r,'// '+_c+'::~'+_c+'() @ 0x'+_r.upper()+' -- implicit'))
_a=_S('00451303'); _i=_a.find('// Name: Construct_'); _j=_a.find('T not determinable.')
if _i>=0: C.append(('00451303',_a[_i:_j+len('T not determinable.')],'// The body is _Rb_tree_base::_Rb_tree_base of a 0x14-byte node: an element of 4 bytes. Called by the tree constructor 0x00451ADD of set<EWeaponClass>.'))
