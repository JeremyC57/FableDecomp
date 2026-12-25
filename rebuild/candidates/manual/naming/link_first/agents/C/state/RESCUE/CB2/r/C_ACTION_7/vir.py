from virt import virt
def vl(c,skip=()): return ''.join('    virtual %s;%s\n'%(v[1],'' if v[3]!='F' else '   // FableWin.pdb only') for v in sorted(virt(c),key=lambda v:v[1]) if not any(' %s('%s in ' '+v[1] for s in skip))
VIR={X+n:vl(X+n) for n in NEW}
U_=lambda n:(X+n).upper()
BRANCH={X+'IceTrollIcicleAssaultOutOf':'ICICLE_ASSAULT_PASS30',X+'TrollGroundPound':'%s_CTOR %s_PERFORMACTION VT_%s'%((U_('TrollGroundPound'),)*3),X+'TrollWhackGroundBase':U_('TrollWhackGroundBase')+'_CLASS '+U_('TrollWhackGroundBase')+'_CONSTRUCTORS',
X+'CastPhysicalShieldSpell':'CCREATUREACTION_CASTPHYSICALSHIELD CCREATUREACTION_CASTPHYSICALSHIELD_OVERRIDES %s_RTTI_DECLS %s_CONSTRUCTORS'%((U_('CastPhysicalShieldSpell'),)*2),
X+'WhisperSommersaultForward':'VT_'+U_('WhisperSommersaultForward'),X+'WhisperSommersaultBackward':'VT_'+U_('WhisperSommersaultBackward')}
FORCE={}
def vt(n,decl):
    c=X+n; h=K.have(c); m=re.search(r'^class %s ?: ?public \w+ ?\{.*\n(public:\n)?'%c,h,re.M); U=c.upper()
    K.write(c,h[:m.end()]+'#ifdef %sVT_%s\n    // Opt-in %s, off by default: %s; the class table then has retail\'s whole list. Declarations only.\n%s#endif\n'%(R,U,D,'the virtual functions of the PDB class records',decl)+h[m.end():]); K.done[c]=1
vt('TrollGroundPound','    virtual CCreatureActionBase* Clone() const;\n')
for n in ('WhisperSommersaultForward','WhisperSommersaultBackward'): vt(n,vl(X+n))
K.edit(X+'TrollWhackGroundBase',['CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& creature);   // 0x00907F50','CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x00907FB0'])
K.edit(X+'CastPhysicalShieldSpell',['CCreatureAction_CastPhysicalShieldSpell(CThingCreatureBase& creature);   // 0x008BB670'])
SC='ScorpionChargeInto'; vt(SC,vl(X+SC,('IsBlockable','Initialise')))
FORCE={X+SC:'{U} {U}_INITIALISE {U}_RTTI_DECLS VT_{U}'}
