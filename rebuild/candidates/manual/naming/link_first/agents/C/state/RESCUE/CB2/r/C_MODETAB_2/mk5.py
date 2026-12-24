exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk4.py').read())
def defs(s): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
AIC=defs('CCHARSTRING CCLASS BASE_OBJECT DEF_CLASS_BASE CDEFSTRINGTABLE CRESOURCELIST CDEFINITIONMANAGER CTCBASE CTHING CTHING_GETTC_EXPANDED CTHING_ORIGINAL_VTABLE CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_DRAINED')
AII=''.join('#include "%s"\n'%x for x in 'stlport/fable_containers.h fable_string.h engine/C3DVector.h engine/ETCInterfaceType.h engine/CDefClassBase.h engine/CDefinitionManager.h engine/CThing.h engine/CThingBaseDef.h engine/CThingCreatureBase.h engine/CThingAICreature.h'.split())
ON='#include "engine/%s"\n'
# RearUp::OnDeactivate, renamed (was ?OnDeactivate@CModeDragonRearUp@@QAEXXZ)
def top(r,lines):   # own comment head for the renamed rows whose text had none worth keeping
    return lines
def write(r,comm,body): open(N+'e/'+r+'.cpp','w',encoding='latin-1').write('\n'.join('// '+x for x in comm)+'\n'+body)
c='CModeDragonRearUp'
write('008d6a10',['NCreatureMode::CModeDragonRearUp::OnDeactivate() -- a player creature\'s suspended AI released, then the stand mode\'s own OnDeactivate (tail call)',
 'Leaf: ?OnDeactivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ','Retail: Fable.exe (TLC, VC7.1) @ 0x008D6A10. Callees: CThingAICreature::SuspendAI 0x00833A10, CModeStandBase::OnDeactivate 0x00861D00.',
 'Name (account C, %s): Ego_r.pdb + FableWin.pdb; slot 6 of the class table 0x01268420 (RTTI .?AVCModeDragonRearUp@NCreatureMode@@). Was ?OnDeactivate@CModeDragonRearUp@@QAEXXZ on local classes; now on the shared headers.'%D],
 AIC+AII+H(c)+'void NCreatureMode::CModeDragonRearUp::OnDeactivate()\n{\n    if (ParentThing.GetType() == 1)\n        ((CThingAICreature&)ParentThing).SuspendAI(false, this);\n    CModeStandBase::OnDeactivate();\n}\n')
c='CModeDragonHover'
edit('CTCWillResponse.h',[(' static void FABLE_FASTCALL SetThingIsForcePushable(CThing*,bool);\n',' static void FABLE_FASTCALL SetThingIsForcePushable(CThing*,bool);\n#ifdef FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET\n'+OPT%('row 0x008D6A30','Ego_r.pdb + FableWin.pdb ?SetThingIsEpicSpellable@CTCWillResponse@@SIXPAVCThing@@_N@Z. Declaration only.').lstrip()+' static void FABLE_FASTCALL SetThingIsEpicSpellable(CThing*,bool);         // 0x007E4330\n#endif\n')]) if False else None
t=open(HI+'CTCWillResponse.h',encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); a=' static void FABLE_FASTCALL SetThingIsForcePushable(CThing*,bool);\n'; assert t.count(a)==1
t=t.replace(a,a+'#ifdef FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET\n // Opt-in (account C, %s, row 0x008D6A30): Ego_r.pdb + FableWin.pdb ?SetThingIsEpicSpellable@CTCWillResponse@@SIXPAVCThing@@_N@Z. Declaration only.\n static void FABLE_FASTCALL SetThingIsEpicSpellable(CThing*,bool);   // 0x007E4330\n#endif\n'%D)
open(IG+'CTCWillResponse.h','w',encoding='latin-1',newline='').write(t.replace('\n',nl))
write('008d6a30',['NCreatureMode::CModeDragonHover::OnActivate() -- the stand mode\'s own OnActivate, then the dragon is made no target of epic spells (tail call)',
 'Leaf: ?OnActivate@CModeDragonHover@NCreatureMode@@UAEXXZ','Retail: Fable.exe (TLC, VC7.1) @ 0x008D6A30. Callees: CModeStandBase::OnActivate 0x008621A0, CTCWillResponse::SetThingIsEpicSpellable(CThing*, bool) 0x007E4330.',
 'Name (account C, %s): Ego_r.pdb + FableWin.pdb; slot 5 of the class table 0x0126845C (RTTI .?AVCModeDragonHover@NCreatureMode@@). Was the stand-in @FableDestValV_008d6a30@4 on overlay types; now on the shared headers.'%D],
 AIC+SB+HV+'#define FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET\n'+AII+H(c)+'#include "engine/CTCWillResponse.h"\nvoid NCreatureMode::CModeDragonHover::OnActivate()\n{\n    CModeStandBase::OnActivate();\n    CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false);\n}\n')
# renamed with their local classes
RN='Name (account C, %s): Ego_r.pdb + FableWin.pdb %%s, slot %%d of the class table 0x%%s. Was %%s.'%D
sub('008d9740',[(r'struct CModeJackOfBladesFloat \{\n    void\*                    __vftable;         // \+0x00\n','namespace NCreatureMode {\nclass CModeJackOfBladesFloat {\npublic:\n    virtual void             OnActivate();      // slot 5\n'),
 (r'(?<=PEmitter2;         // \+0x7c\n)    void OnActivate\(\);\n\};\n\nvoid CModeJackOfBladesFloat','};\n}\n\nvoid NCreatureMode::CModeJackOfBladesFloat')],RN%('?OnActivate@CModeJackOfBladesFloat@NCreatureMode@@UAEXXZ',5,'01267D10','?OnActivate@CModeJackOfBladesFloat@@QAEXXZ'))
sub('008d77a0',[(r'struct CModeJackOfBladesScream \{\n    unsigned char           _pad00\[0x74\];\n','namespace NCreatureMode {\nclass CModeJackOfBladesScream {\npublic:\n    virtual void            FrameUpdate();         // slot 3\n    unsigned char           _pad04[0x70];\n'),
 (r'    void FrameUpdate\(\);\n\};\n\nvoid CModeJackOfBladesScream','};\n}\n\nvoid NCreatureMode::CModeJackOfBladesScream')],RN%('?FrameUpdate@CModeJackOfBladesScream@NCreatureMode@@UAEXXZ',3,'01267D5C','?FrameUpdate@CModeJackOfBladesScream@@QAEXXZ'))
sub('008e7a00',[(r'(?<=PEffect;           // \+0x80\n)    void OnActivate\(\);','    virtual void OnActivate();')],RN%('?OnActivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@UAEXXZ',5,'01280228','?OnActivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@QAEXXZ (not virtual)'))
for r,cl,k,tab_ in (('008d6650','CModeDazed',13,'01267CC4'),('008d6660','CModeDazed',14,'01267CC4'),('008d6670','CModeStunned',13,'01267C74'),('008d6680','CModeStunned',14,'01267C74')):
    h,t,nl=head(r); new=('GetParticleEffectIndex','J','long') if k==13 else ('GetModeDurationSeconds','M','float'); old={13:'GetOutOfActionRecoveryFrames',14:'GetOutOfActionTimeSeconds'}[k]
    body='\n'.join(t.split('\n')[len(h):])
    body=body.replace('    long  GetOutOfActionRecoveryFrames();          // 0x00662020: def +0xfc through the creature def at +0xe0 (label "Getter_FieldE0_FC")','    long  GetStunnedParticleIndex() const;         // 0x00662020: CThingCreatureDef::StunnedParticle, def +0xfc')
    body=body.replace('ParentThing->GetOutOfActionRecoveryFrames()','ParentThing->GetStunnedParticleIndex()')
    body=body.replace('struct CModeOutOfActionBase : CModeBase {          // vtable 0x0126743C; byte-packed (the attacker pointer sits at +0x6d)\n    virtual long  GetOutOfActionRecoveryFrames();  // slot 13 (+0x34): base 0x0073DA20, overridden per mode\n    virtual float GetOutOfActionTimeSeconds() = 0; // slot 14 (+0x38): how long the creature stays out of action\n',
      'struct CModeOutOfActionBase : CModeBase {          // vtable 0x0126743C; byte-packed (PEmitter sits at +0x6d)\n    virtual long  GetParticleEffectIndex() const;  // slot 13 (+0x34): base 0x0073DA20, overridden per mode\n    virtual float GetModeDurationSeconds() const = 0; // slot 14 (+0x38): how long the creature stays out of action\n')
    a='    virtual %s %s();\n'%(new[2],old); assert body.count(a)==1,r; body=body.replace(a,'private:\n    virtual %s %s() const;\n'%(new[2],new[0]))
    a='%s %s::%s()\n'%(new[2],cl,old); assert body.count(a)==1,r; body=body.replace(a,'%s %s::%s() const\n'%(new[2],cl,new[0])); assert 'OutOfActionR' not in body and 'OutOfActionT' not in body,r
    sym='?%s@%s@NCreatureMode@@EBE%sXZ'%(new[0],cl,new[1]); who=cl[5:].lower()
    cm=['NCreatureMode::%s::%s() const -- %s'%(cl,new[0],'the effect that a %s creature carries: the creature def\'s StunnedParticle'%who if k==13 else 'how long a %s creature stays out of action: the creature rolls it from its def'%who),'Leaf: '+sym]
    cm+=[l[3:] for l in h[2:] if 'Names are descriptive' not in l and 'Callee: CThingCreatureBase::GetOutOfAction' not in l]
    if k==13: cm+=['Vtable 0x%s slot 13. Callee: CThingCreatureBase::GetStunnedParticleIndex @ 0x00662020 (tail jump: `mov ecx,[ecx+4] ; jmp`).'%tab_]
    cm+=['Name (account C, %s): Ego_r.pdb + FableWin.pdb %s; was the made-up %s. %s'%(D,sym,old,'OnActivate 0x008D7270 hands the result of slot 13 to CTCDParticleEmitter::Create as the effect index.' if k==13 else 'OnActivate 0x008D7270 multiplies the result of slot 14 with the frame rate.')]
    if r=='008d6650': cm+=['The PDBs also have ?GetDazedParticleIndex@CThingCreatureBase@@QBEJXZ. CThingCreatureDef has one index only, StunnedParticle, so both functions have the same bytes and retail keeps one of them, at 0x00662020.']
    write(r,cm,body.lstrip('\n'))
a='    // Opt-in (PLAN5 P5C_TCB_1, row 0x00662030)'
edit('CThingCreatureBase.h',[('#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDHEALTHTHRESHOLD\n','#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDPARTICLEINDEX\n'+OPT%('row 0x00662020','Ego_r.pdb 0x0053CE70 + FableWin.pdb 0x01D9A490 ?GetStunnedParticleIndex@CThingCreatureBase@@QBEJXZ. Declaration only.')+mem('long GetStunnedParticleIndex() const','0x00662020')+'#endif\n#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDHEALTHTHRESHOLD\n')])
sib=open(S+'/wt_cb2_h/'+[l for l in os.popen('cd %s/wt_cb2_h && git ls-files rebuild/src/compiled/00/66'%S).read().split() if l.endswith('_00662030.cpp')][0]).read().replace('\r\n','\n')
b='\n'.join(l for l in sib.split('\n') if not l.startswith('//')); b=b.replace('GETSTUNNEDHEALTHTHRESHOLD','GETSTUNNEDPARTICLEINDEX').replace('float CThingCreatureBase::GetStunnedHealthThreshold() const','long CThingCreatureBase::GetStunnedParticleIndex() const').replace('PDef->StunHealthThreshold','PDef->StunnedParticle')
write('00662020',['CThingCreatureBase::GetStunnedParticleIndex() const -- returns the creature def\'s StunnedParticle (CThingCreatureDef +0xFC; Ego_r +0x104)','Leaf: ?GetStunnedParticleIndex@CThingCreatureBase@@QBEJXZ',
 'Retail: Fable.exe (TLC, VC7.1) @ 0x00662020, 13 bytes, thiscall: `mov eax,[ecx+0E0h] ; mov eax,[eax+0FCh] ; ret`.',
 'Name (account C, %s): Ego_r.pdb / FableWin.pdb. In both PDBs the function stands right before GetStunnedHealthThreshold and GetStunnedTimeSeconds; in Fable.exe those two are 0x00662030 and 0x00662040.'%D,
 '  GetDazedParticleIndex, which stands before GetDazedHealthThreshold in the PDBs, has the same bytes (the def has one index only) and no address of its own in Fable.exe. Was ?Getter_FieldE0_FC@@YIIPBUGetter_FieldE0_FC_OuterOverlay@@@Z on an overlay type.'],b.lstrip('\n'))
# DragonGetHit::OnActivate, Scream::SetSwordObject, TailPlunge::SetTarget, SuperAttack::OnActivate: the shared classes
c='CModeDragonGetHit'
PL=defs('GUARD_FRAMEUPDATE_PASS29 CINTELLIGENTPOINTER_ASSIGN CTHINGPLAYERCREATURE PLAYER CMAINGAMECOMPONENT CMAINGAMECOMPONENT_PLAYERMANAGER CMAINGAMECOMPONENT_GETPLAYERMANAGER')
def keep(r,cls,body,note,drop=()):
    h,t,nl=head(r); h=[l for l in h if not any(d in l for d in drop)]; open(N+'e/'+r+'.cpp','w',encoding='latin-1',newline='').write(('\n'.join(h+['// '+note])+'\n'+body).replace('\n',nl))
nn=lambda c:'Class (account C, %s): the shared engine/NCreatureMode_%s.h and the shared CThing, CIntelligentPointer in place of the local copies.'%(D,c)
keep('008d7510',c,defs('CCHARSTRING DEF_CLASS_BASE CTCBASE CTHING CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_DRAINED')+PL+''.join('#include "engine/%s"\n'%x for x in 'CThingPlayerCreature.h CThingAICreature.h CPlayer.h CPlayerManager.h CMainGameComponent.h'.split())+H(c)+
 'void NCreatureMode::CModeDragonGetHit::OnActivate()\n{\n    CModeStandBase::OnActivate();\n    PTarget = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();\n    if (ParentThing.GetType() == 1)\n        ((CThingAICreature&)ParentThing).SuspendAI(true, this);\n}\n',nn(c),('Globals: the engine singleton','Naming wave 18','inline static accessor Get()'))
TH=defs('CCHARSTRING CCLASS BASE_OBJECT DEF_CLASS_BASE CTCBASE CTHING CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN')
c='CModeJackOfBladesScream'
keep('008d7370',c,TH+defs('CRIGHTHANDEDSET CRIGHTHANDEDSET_SET')+'#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'+H(c)+'void NCreatureMode::CModeJackOfBladesScream::SetSwordObject(CThing& sword)\n{\n    PSword = CIntelligentPointer<CThing>(&sword);\n    InitialSwordPos = PSword->GetPos();\n}\n',nn(c),('Plan phase 3','local CIntelligentPointer stand-in'))
c='CModeScorpionKingTailPlunge'
keep('008d7430',c,TH+defs('CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE')+'#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n#include "stlport/fable_containers.h"\n#include "engine/CThingCreatureBase.h"\n'+H(c)+'void NCreatureMode::CModeScorpionKingTailPlunge::SetTarget(CThingCreatureBase& target)\n{\n    PTarget = CIntelligentPointer<CThingCreatureBase>(&target);\n    TargetPos = PTarget->GetPos();\n}\n',nn(c),('Plan phase 3',))
c='CModeScreamerSuperAttack'
f=''.join(l for l in os.popen('cat %s/wt_cb2_h/rebuild/src/compiled/00/8d/*_008da410.cpp'%S) if l.startswith('#')); f=f.replace(H('CModeScreamerAggressive'),'#include "engine/CThingCreatureBase.h"\n#include "engine/CThingAICreature.h"\n'+H(c)).replace('#include "fable_string.h"\n',defs('CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_DRAINED')+'#include "fable_string.h"\n',1)
keep('008d8330',c,f+'void NCreatureMode::CModeScreamerSuperAttack::OnActivate()\n{\n    CModeStandBase::OnActivate();\n    if (GetParentThing().GetType() == 1)\n        static_cast<CThingAICreature&>(GetParentThing()).SuspendAI(true, this);\n    if (!IS_THING_ALIVE(PTarget))\n        return;\n    long effect = 0;\n    CDefPointer<const CSpecialEffectsDef> pdef;\n'
 '    GetParentThing().GetDef()->GetSubDef(&pdef);\n    pdef->GetEffectFromString("SUPER_ATTACK_BEAM", effect);\n    CThing* beam = CTCDParticleEmitter::Create(effect, GetParentThing().GetPos(), false);\n    if (IS_THING_ALIVE(beam))\n        PLightningBeamParticleEmitter = CIntelligentPointer<CThing>(beam);\n}\n',nn(c),('Plan phase 5','Plan phase 3'))
