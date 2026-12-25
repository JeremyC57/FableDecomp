def cond(c,sw,old,new,inc=''):
    h=K.have(c); assert h.count(old),(c,old); K.write(c,h.replace(old,'#ifdef %s%s\n%s#else\n%s#endif\n'%(R,sw,new,old),1)); K.done[c]=1
c=X+'JumpOutFromCover'; K.edit(c,['CCreatureAction_JumpOutFromCover(const CCreatureAction_JumpOutFromCover& other);   // 0x0097B620'])
K.copy('0097b620',c,'MOVE_FROM_COVER_PASS30 JUMP_OUT_FROM_COVER_OWNER_PASS30 {U}_CONSTRUCTORS',B,'JumpDirection')
c=X+'InterruptableMidAttackAutoTurn'; U=c.upper(); K.edit(c,['%s(const %s& other);   // 0x0087E690'%(c,c)])
h=K.have(c); o=re.search(r'^    unsigned char PWeapon\[0x8\];.*\n',h,re.M)[0]; K.write(c,h.replace(o,'#ifdef %s%s_TYPED_MEMBERS\n    CIntelligentPointer<const CThing> PWeapon;               // +0x120\n#else\n%s#endif\n'%(R,U,o),1))
K.copy('0087e690',c,'{U}_VIRTUAL_MODEL INTERRUPTABLE_AUTOTURN_PASS30 {U}_TYPED_MEMBERS {U}_CONSTRUCTORS',B,'RequiredFacing PWeapon PerformedStrikeEnd')
c=X+'DragonTakeOffIntoFlying'; U=c.upper(); K.edit(c,['CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points);   // 0x009533E0'],1 if K.have(c).count('class %s : '%c)>1 else 0)
h=K.have(c); i=h.index('    float                Dest_X;'); j=h.index('    unsigned char        MovementPoints[0xc];'); cond(c,U+'_TYPED_MEMBERS',h[i:j]+re.search(r'^    unsigned char        MovementPoints.*\n',h,re.M)[0],'    C3DVector Dest;                                          // +0x114\n    C3DVector StartPos;                                      // +0x120\n    C3DVector PreviousPoint;                                 // +0x12c\n    std::vector<C3DVector> MovementPoints;                  // +0x138\n')
h=K.have(c); o=re.search(r'^    CCreatureActionBase\* PEndAction_Data;.*\n    CCPPointerInfo\*      PEndAction_Info;.*\n',h,re.M)[0]; cond(c,U+'_TYPED_MEMBERS',o,'    CCountedPointer<CCreatureActionBase> PEndAction;         // +0x148\n')
h=K.have(c); k=h.index('#pragma pack(pop)'); o=''.join(l for l in re.findall(r'^FABLE_STATIC_ASSERT.*\n',h[k:h.index('#else',k)],re.M) if re.search(r'_[XYZ]\)|PEndAction_',l)); b=h[k:]
sub=b
for l in o.splitlines(1): sub=sub.replace(l,'#ifndef %s%s_TYPED_MEMBERS\n%s#endif\n'%(R,U,l),1)
sub=sub.replace('#endif\n#ifndef %s%s_TYPED_MEMBERS\n'%(R,U),''); K.write(c,h[:k]+sub)
K.put('009533e0',c,'{U}_VIRTUAL_MODEL {U}_TYPED_MEMBERS {U}_CONSTRUCTORS','@::@(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points)\n    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))\n    , MovementPoints(movement_points)\n    , UsePreviousPoint(true)\n{\n}\n',['C3DVector'],'??0%s@@QAE@AAVCThingCreatureBase@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z'%c)
