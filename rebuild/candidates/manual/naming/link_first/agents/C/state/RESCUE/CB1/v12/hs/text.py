# text.py: comments and enumerators of the hero family drafts (idempotent: a row that already has a "// Retail:" line is left alone)
import os,re
D=os.environ['L']+'/v12/hs/src/'
def rd(a): return open(D+a+'.cpp').read()
def wr(a,s): open(D+a+'.cpp','w').write(s)
IF={'00453e6a':('BLOCK_UNARMED_MELEE_ATTACK','WC_UNARMED'),'00453e84':('BLOCK_LIGHT_MELEE_ATTACK','WC_LIGHT'),'00453e9e':('BLOCK_HEAVY_MELEE_ATTACK','WC_HEAVY'),'00453eb8':('BLOCK_PROJECTILE_ATTACK','WC_PROJECTILE')}
for a,(i,w) in IF.items():
    s=rd(a); t=re.sub(r'\(ECombatAbilityInterfaceType\)\d, \(EWeaponClass\)\d','COMBAT_ABILITY_INTERFACE_%s, %s'%(i,w),s)
    if t==s and 'COMBAT_ABILITY_INTERFACE' not in s: print('no enum',a)
    wr(a,t)
R='// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, '
two='// Name: Ego_r.pdb and FableWin.pdb.'; one='// Name: FableWin.pdb (one PDB).'
gen=lambda c,w:'// The class records of Ego_r.pdb and FableWin.pdb mark %s compiler-generated: it is not declared, and %s.'%(c,w)
T={
'0044c45e':("CCombatAbilityData::`scalar deleting destructor'(unsigned int): slot 0 of the class table 0x01232484",'29 bytes, thiscall, `ret 4`, returns this.',
 ["// Name: Ego_d.pdb (Ego_r.pdb and FableWin.pdb have the ??_E form of the same function).","// The compiler writes this function itself: it is a copy in the object of 0x0044C3EE, the constructor that stores the class table, equal to Fable.exe here in bytes","//   and calls. So this row has no code of its own (Option S thin row) and is compiled with that row's flags."]),
'00453687':('CHeroAbilityStatWeight::~CHeroAbilityStatWeight() -- the compiler\'s own destructor: it only destroys the map StatWeights at +0x0','5 bytes, `jmp 0x004517A4` (the tree destructor of map<EHeroTrainableStatType, float>).',
 [one,'// Identity: Ego_r.pdb gives the class one member, map<EHeroTrainableStatType, float> StatWeights, and the target is that map\'s destructor. The constructors of the two','//   stat classes stand between the two destructors (0x0045368C, 0x00453698), so the four functions of the two classes are neighbours.','// Both PDBs mark it compiler-generated: a pick-any function. Nothing calls it in Fable.exe: ~CHeroCombatDef 0x00458B9D has it expanded.','// Unit: the object of ??0CHeroCombatDef 0x00458AA7 emits the function; included below with no code of its own (Option S thin row).']),
'004536a4':('CHeroAbilityStatPackage::~CHeroAbilityStatPackage() -- the compiler\'s own destructor: it only destroys the map StatThresholds at +0x0','5 bytes, `jmp 0x00451763` (the tree destructor of map<EHeroTrainableStatType, long>).',
 [one,'// Identity: Ego_r.pdb gives the class one member, map<EHeroTrainableStatType, long> StatThresholds, and the target is that map\'s destructor; see 0x00453687.','// Both PDBs mark it compiler-generated: a pick-any function. Nothing calls it in Fable.exe: ~CHeroCombatDef 0x00458B9D has it expanded.','// Unit: the object of ??0CHeroCombatDef 0x00458AA7 emits the function; included below with no code of its own (Option S thin row).']),
'00458aa7':('CHeroCombatDef::CHeroCombatDef() -- the base, the class table, five of the ranges, the seven stat weightings, the two vectors and the stat package','212 bytes, thiscall, plain `ret`, returns this.',
 [two+' The class table 0x01234CF4 (RTTI .?AVCHeroCombatDef@@) that it stores proves the class.',
  '// Callees: CParentDefClassBase() 0x00430370, map<EHeroTrainableStatType, float>() 0x0045326D (seven times), map<EHeroTrainableStatType, long>() 0x0045324F. The',
  '//   constructors of CFloatRange, CHeroAbilityStatWeight, CHeroAbilityStatPackage and of the two vectors are expanded.',
  gen('the default constructor','VC7.1 makes the whole body'),
  '// Model: the shared engine/CHeroCombatDef.h; the class table has the 25 slots of Fable.exe.',
  '// This object also gives the copies of 0x00458B81 (deleting destructor), 0x0045368C, 0x00453698, 0x00453687 and 0x004536A4 (the two stat classes).']),
'00458c19':('CMeleeCombatAbilityDef::CMeleeCombatAbilityDef() -- the base, the class table, two flourish names of -1, the empty vector ValidWeaponClasses and the stat package','45 bytes, thiscall, plain `ret`, returns this.',
 [two+' The class table 0x01234D5C (RTTI .?AVCMeleeCombatAbilityDef@@) that it stores proves the class.',
  '// Callees: CParentDefClassBase() 0x00430370 and map<EHeroTrainableStatType, long>() 0x0045324F: the constructor of CHeroAbilityStatPackage around the map is expanded.',
  gen('the default constructor','VC7.1 makes the whole body'),
  '// Model: the shared engine/CMeleeCombatAbilityDef.h; the class table has the 25 slots of Fable.exe.',
  '// CDefString is included above the size setting: VC7.1 compiles an inline function\'s separate copy under the setting where it is defined, and Fable.exe has ??0CDefString',
  '//   0x0042D9D0 with 9 bytes.']),
'0046244c':('CMeleeCombatAbilityDef::Copy(const CDefClassBase*) -- assign the other definition: a jump to the assignment 0x00462451','5 bytes.',
 [two+' Slot 19 of the class table 0x01234D5C.','// The assignment is only declared here, so the body is the one jump that Fable.exe has.']),
'00462451':('CMeleeCombatAbilityDef::operator=(const CMeleeCombatAbilityDef&) -- the memberwise assignment, in the order of the members','117 bytes, thiscall, `ret 4`, returns this.',
 [two+' Its only reference is the jump of Copy 0x0046244C.',
  '// Callees: CParentDefClassBase::operator= 0x00431ED0, vector<EWeaponClass>::operator= 0x004624C6 (ValidWeaponClasses), the tree assignment of',
  '//   map<EHeroTrainableStatType, long> 0x004621E9 (StatsNeeded; the assignment of CHeroAbilityStatPackage around it is expanded).',
  gen('the assignment','VC7.1 makes the whole body'),
  '// Model: the shared engine/CMeleeCombatAbilityDef.h, compiled for size.']),
'00461f7c':('CHeroCombatDef::operator=(const CHeroCombatDef&) -- the memberwise assignment, in the order of the members','621 bytes, thiscall, `ret 4`, returns this.',
 [two+' Its only reference is the jump of Copy 0x00461F77 (slot 19 of the class table 0x01234CF4).',
  '// Callees: CParentDefClassBase::operator= 0x00431ED0, the tree assignments of map<EHeroTrainableStatType, float> 0x0046230E (seven times) and of',
  '//   map<EHeroTrainableStatType, long> 0x004621E9, vector<long>::operator= 0x00454886 and vector<float>::operator= 0x0045EC52. The assignments of the two stat',
  '//   classes around their maps are expanded.',
  gen('the assignment','VC7.1 makes the whole body'),
  '// Model: the shared engine/CHeroCombatDef.h, compiled for size.']),
'00458c87':('CMeleeCombatKnockdownEffects::CMeleeCombatKnockdownEffects() -- the base, then the class table','18 bytes, thiscall, plain `ret`, returns this.',
 [one+' The class table 0x01234DC4 (RTTI .?AVCMeleeCombatKnockdownEffects@@) that it stores proves the class.',
  '// Callee: CParentDefClassBase() 0x00430370.',gen('the default constructor','VC7.1 makes the whole body'),
  '// Model: the shared engine/CMeleeCombatKnockdownEffects.h; the class table has the 25 slots of Fable.exe.']),
'00458c99':('CMeleeCombatKnockdownEffects::GetSizeofClass() -- 0x5C','6 bytes.',[one+' Slot 20 of the class table 0x01234DC4.']),
'00458c9d':('CMeleeCombatKnockdownEffects::Transfer(CPersistContext&) -- eleven members, in the order of the class','134 bytes, thiscall, `ret 4`.',
 [two+' Slot 18 of the class table 0x01234DC4.','// Callees: CPersistContext::Transfer(long&) 0x00431102, Transfer(bool&) 0x0043314A, Transfer(float&) 0x00431061.','// Members: Ego_r.pdb; every offset that Fable.exe transfers is a member of that type.']),
'00458d23':("CMeleeCombatKnockdownEffects::`scalar deleting destructor'(unsigned int): slot 0 of the class table 0x01234DC4",'28 bytes, thiscall, `ret 4`, returns this.',
 ['// Name: Ego_d.pdb (FableWin.pdb has the ??_E form of the same function).','// The compiler writes this function itself: it is a copy in the object of 0x00458C87, equal to Fable.exe here in bytes and calls.','//   So this row has no code of its own (Option S thin row) and is compiled with that row\'s flags.']),
'004625f8':('CMeleeCombatKnockdownEffects::Copy(const CDefClassBase*) -- assign the other definition: a jump to the assignment 0x004625FD','5 bytes.',[two+' Slot 19 of the class table 0x01234DC4.']),
'004625fd':('CMeleeCombatKnockdownEffects::operator=(const CMeleeCombatKnockdownEffects&) -- the memberwise assignment, in the order of the members','87 bytes, thiscall, `ret 4`, returns this.',
 [two+' Its only reference is the jump of Copy 0x004625F8.','// Callee: CParentDefClassBase::operator= 0x00431ED0.',gen('the assignment','VC7.1 makes the whole body')]),
'00462654':('CMeleeCombatKnockdownEffects::Alloc() -- the factory: a new definition of 0x5C bytes','36 bytes, static, plain `ret`.',
 [two,'// Callees: operator new 0x00BFEA1A and CParentDefClassBase() 0x00430370; the constructor of the class (0x00458C87) is expanded.']),
'00459af3':('CPlayerInventoryDef::CPlayerInventoryDef() -- the base, three slot tables of six zeros, six flags of false and the first selected slot 0','96 bytes, thiscall, plain `ret`, returns this.',
 [two+' The class table 0x01235274 (RTTI .?AVCPlayerInventoryDef@@) that it stores proves the class.',
  '// Callees: CParentDefClassBase() 0x00430370; vector<long>(int, int) 0x00453659, STLport\'s constructor from a range, which two int arguments select (three times);',
  '//   vector<bool>(size, value) 0x00451583.',
  '// Shape: the four empty allocators and the `false` share one byte of the frame. VC7.1 does this when it sees that 0x00451583 does not use its allocator, so that',
  '//   constructor is visible in the shared header; the copy in this object is equal to 0x00451583.',
  '// Model: the shared engine/CPlayerInventoryDef.h; the class table has the 25 slots of Fable.exe.']),
'00459b53':('CPlayerInventoryDef::GetSizeofClass() -- 0x70','4 bytes.',[one+' Slot 20 of the class table 0x01235274.']),
'00459b57':("CPlayerInventoryDef::`scalar deleting destructor'(unsigned int): slot 0 of the class table 0x01235274",'28 bytes, thiscall, `ret 4`, returns this.',
 ['// Name: Ego_d.pdb (Ego_r.pdb and FableWin.pdb have the ??_E form of the same function).','// The compiler writes this function itself: it is a copy in the object of 0x00459AF3, equal to Fable.exe here in bytes and calls.','//   So this row has no code of its own (Option S thin row) and is compiled with that row\'s flags.']),
'00459b73':('CPlayerInventoryDef::~CPlayerInventoryDef() -- free the four vectors, the last one first, then the base','67 bytes, thiscall.',
 [two+' Its only caller is the deleting destructor 0x00459B57.','// Callees: free 0x00BFEA14 (four times), ~CParentDefClassBase 0x00430300 (a jump).',gen('the destructor','it stores no class table')]),
'00462e28':('CPlayerInventoryDef::Copy(const CDefClassBase*) -- assign the other definition: a jump to the assignment 0x00462E2D','5 bytes.',[two+' Slot 19 of the class table 0x01235274.']),
'00462e2d':('CPlayerInventoryDef::operator=(const CPlayerInventoryDef&) -- the memberwise assignment, in the order of the members','75 bytes, thiscall, `ret 4`, returns this.',
 [two+' Its only reference is the jump of Copy 0x00462E28.','// Callees: CParentDefClassBase::operator= 0x00431ED0, vector<long>::operator= 0x00454886 (three times), vector<bool>::operator= 0x00462E78.',gen('the assignment','VC7.1 makes the whole body')]),
'00462f7d':('CPlayerInventoryDef::Alloc() -- the factory: a new definition of 0x70 bytes','22 bytes, static, plain `ret`.',[two,'// Callees: operator new 0x00BFEA1A; the constructor 0x00459AF3 (a jump).']),
'00467553':('CPlayerInventoryDef::Transfer(CPersistContext&) -- the three slot tables, the flags and the first selected slot','OBJBYTES bytes, thiscall, `ret 4`.',
 [two+' Slot 18 of the class table 0x01235274.','// Callees: CPersistContext::TransferVector for vector<long> 0x00466A47 (three times) and for vector<bool> 0x00467597, Transfer(long&) 0x00431102.']),
'00737370':('CCombatAbilityMeleeAttackData::CCombatAbilityMeleeAttackData(const CCombatAbilityMeleeAttackData&) -- the memberwise copy','69 bytes, thiscall, `ret 4`, returns this.',
 [one+' It stores the class tables 0x01232484 (CCombatAbilityData) and 0x01232498 (CCombatAbilityMeleeAttackData), RTTI.',
  gen('the copy constructor','VC7.1 makes the whole body'),
  '// Shape: the class table of the base is stored too: the words that are read after it may lie in this object.',
  '// Settings: this function is compiled for speed. The deleting destructors 0x0044C45E and 0x0044FC80 have 29 bytes made for size, and VC7.1 compiles them under the setting',
  '//   where the class is defined, so the size setting covers the header only.',
  '// Model: the shared engine/CCombatAbilityMeleeAttackData.h.']),
}
L453={'00453e80':'0x58','00453e9a':'0x58','00453eb4':'0x58','00453ece':'0x58'}
for a in ('00453e80','00453e9a','00453eb4','00453ece'):
    s=rd(a)
    if '-- 0x' not in s.split('\n')[0]:
        l=s.split('\n'); l[0]+=' -- 0x58'; i=[k for k,x in enumerate(l) if x.startswith('// Retail:')][0]; l[i]=l[i].rstrip('.')+', 4 bytes.'; l.insert(i+1,('// Name: Ego_r.pdb and FableWin.pdb.' if a=='00453e9a' else one)+' Slot 20 of the class table of the class.'); wr(a,'\n'.join(l))
for a,(h,r,x) in T.items():
    s=rd(a)
    if '// Retail:' in s: continue
    l=s.split('\n'); assert l[0].startswith('// Leaf:'),a
    wr(a,'\n'.join(['// '+h,l[0],R%a.upper()+r]+x+l[1:]))
