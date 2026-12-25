import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/x')
from conv import *
OLD='class CBaseObject;\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n'
P0='class CThing { public:\n    unsigned char _pad0[0x20];'; P1=BO+'class CThing : public CBaseObject { public:\n    unsigned char _pad08[0x18];'
CB='CIntelligentPointer<CThingCreatureBase>'; CT='CIntelligentPointer<CThing>'
def blk(cls,v,dst,ind,st='%s = pointer;'): return '{\n%s    %s pointer;\n%s    pointer.Set(%s);\n%s    %s\n%s}'%(ind,cls,ind,v,ind,st%dst,ind)
t=T('00962c10'); t.R(P0,P1).R(OLD,'class CThingCreatureBase : public CThing { };\n'+IP(A)); t.dropstruct('struct CIntelligentPointerThing'); t.dropstruct('struct CIntelligentPointerCreature')
t.R('    CIntelligentPointerCreature PEnemy; ','    '+CB+' PEnemy; '); q='PEnemy = CIntelligentPointerCreature(enemy);'
s=t.t; t.R(q,'PEnemy = '+CB+'((CThingCreatureBase*)enemy);').w('a'); t.t=s; t.R(q,blk(CB,'(CThingCreatureBase*)enemy','PEnemy',' '*12)).w('b'); t.t=s; t.R(q,blk(CB,'(CThingCreatureBase*)enemy','PEnemy',' '*12,'%s.Set(pointer.Get());')).w('c')
t=T('00963640'); t.R(P0,P1).R(OLD,'class CThingCreatureBase : public CThing { };\n'+IP(A,'_FORCEINLINE_CTOR')); t.dropstruct('struct CIntelligentPointerThing'); t.dropstruct('struct CIntelligentPointerCreature')
t.R('    CIntelligentPointerCreature PEnemy; ','    '+CB+' PEnemy; ').R('    CIntelligentPointerThing PArena','    '+CT+' PArena')
t.R(q,'PEnemy = '+CB+'((CThingCreatureBase*)enemy);').R('CIntelligentPointerThing(target)',CT+'(target)').w('a')
t=T('0097b900'); t.R(P0,P1).R(OLD,'class CThingCreatureBase : public CThing { };\n'+IP(A)); t.dropstruct('struct CIntelligentPointerThing'); t.dropstruct('struct CIntelligentPointerCreature')
t.R('class CThingCreatureBase;\n',''); t.R('    CIntelligentPointerCreature PEnemy; ','    '+CB+' PEnemy; ').R('    CIntelligentPointerThing PArena','    '+CT+' PArena')
s=t.t; t.R(q,'PEnemy = '+CB+'((CThingCreatureBase*)enemy);').R('CIntelligentPointerThing(arena)',CT+'(arena)').R('CIntelligentPointerCreature(0)',CB+'(0)').w('a')
t.t=s; t.R(q,blk(CB,'(CThingCreatureBase*)enemy','PEnemy',' '*12)).R('PArenaCentre = CIntelligentPointerThing(arena);',blk(CT,'arena','PArenaCentre',' '*4)).R('PEnemy = CIntelligentPointerCreature(0);',blk(CB,'0','PEnemy',' '*8)).w('b')
t=T('0096f770'); t.R(P0,P1).cut('class CBaseObject;\nstruct CBaseIntelligentPointer','class CSummonerDef',IP('_CTOR_OUTOFLINE','_ASSIGN_OUTOFLINE'))
t.R('PTarget = CIntelligentPointerCreature(enemy);',blk(CT,'enemy','PTarget',' '*20,'%s.Set(pointer.Get());')).w('a')
t=T('00968bc0'); t.cut('class CBaseObject;\nstruct CBaseIntelligentPointer','float __fastcall GFFloatRandom',IP(A)+'\n'); t.dropstruct('struct CIntelligentPointerCreature')
t.R('    CBaseIntelligentPointer PUser;  ','    CIntelligentPointer<CThingAICreature> PUser;  ').R('struct CTCBarPoint {','class CThingAICreature : public CThing { };\nstruct CTCBarPoint {')
q='bar->PUser = CIntelligentPointerCreature(0);'
s=t.t; t.R(q,'bar->PUser = CIntelligentPointer<CThingAICreature>(0);').w('a'); t.t=s; t.R(q,blk('CIntelligentPointer<CThingAICreature>','0','bar->PUser',' '*8)).w('b')
