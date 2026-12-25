import re as _re
TH=['FABLE_RETAIL_CENGINEGRAPHIC_CTOR','FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL','FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS','FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES','FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL']
for _r in ('00459102','00454d9e','00454df4','00454f32'): X[_r]=TH
X['00455da3'].append('FABLE_RETAIL_CCOMBATTYPEDEF_TRANSFER'); X['004550ac'].append('FABLE_RETAIL_CINVENTORYDEF_TRANSFER'); X['004578de'].append('FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_TRANSFER'); X['00457a83']=['FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_TRANSFER','FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_CTOR_DECL']
X['00456964']=['FABLE_RETAIL_CEXPRESSIONDEF_DEFINDEX','FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR','FABLE_RETAIL_CEXPRESSIONDEF_CTOR_DECL']
X['004560e1']=['FABLE_RETAIL_CHEROSTATSDEF_VECTORS']
X['004550ac'].append('FABLE_RETAIL_CENGINEGRAPHIC_CTOR')
_o=open
def open(p,*a):
    q=L+'in/C_DEFX/hdr/'+p[len(H):] if p.startswith(H) else p
    return _o(q if os.path.exists(q) else p,*a)

C.update({'004581f8':'CSpecialAbilitiesUnholyPowerDef','00459a6f':'CBrainDef','00454f7c':'CThingPhysicalSwitchDef','00670f70':'CThingCreatureDef','00479574':'COpinionDeedReactionDef'})
for _r in ('00454f7c','00670f70'): X[_r]=TH
X['00670f70']=TH+['FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24','FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS']
X['00471f60']=['BODY::COpinionDeedReactionDef(const COpinionDeedReactionDef& other)\n    : CParentDefClassBase(other),\n      Attitudes(other.Attitudes),\n      Animation(other.Animation),\n      DialogueTag(other.DialogueTag)']
X['004560e1'].append('INC:CAppearanceModifierScalingDef')

X['00458413']=['FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES','FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS']
X['00459a6f']=['FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26','NOT:FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY','FABLE_RETAIL_FLIGHT_PASS29','INC:CBrainUpdateZone']
for _r in ('00479574','00471f60'): X.setdefault(_r,[]).append('FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR')
X['00471f60'].append('FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY')

X['004581f8']=['NOT:FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_DTOR_DECL_ONLY']
_b=_o(L+'in/C_DEFTAB_1/src/00670f70.cpp').read(); _b=_b[_b.index('CThingCreatureDef::CThingCreatureDef()\n    :')+len('CThingCreatureDef'):].rstrip()
for _a,_c in (('Sex(0)','Sex((ESex)0)'),('CreatureType(0)','CreatureType((ECreatureType)0)'),('CreatureInteractionType(0)','CreatureInteractionType((ECreatureInteractionType)0)'),('Property(0)','Property((EThingCreatureProperty)0)'),('ControlledMovementType(0)','ControlledMovementType((EControlledMovementType)0)')): _b=_b.replace(_a,_c)
X['00670f70'].append('BODY'+_b)

C.update({'004570d3':'CSpecialAbilitiesBattleChargeDef','00459537':'CThingGroupDef','00f29d00':'CCutsceneDef'})

X['00f29d00']=['FABLE_RETAIL_DEF_CLASS_BASE_CTORS','FABLE_RETAIL_CPARENTDEFCLASSBASE','FABLE_PDCB_TYPED_MEMBERS']
del C['00459537']
X['00f29d00'].append('FABLE_RETAIL_CVECTORMAP_CTOR')
X['00f29d00'].append('NOT:FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE')
