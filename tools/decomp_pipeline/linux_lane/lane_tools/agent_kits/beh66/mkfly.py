# mkfly.py <addr> <Class> <size hex> <vft hex> <init addr> <update addr> <members (decl|cmt;...)> : FlyingThingBase-derived R1 inline Alloc (BEST AFTER rs1)
import sys,os
A=os.environ['A']; B=A+'/batches/b3'
a,C,sz,vt,ia,ua,mem=sys.argv[1:8]; size=int(sz,16)
ms=''.join(('    '+d).ljust(72)+'// '+c+'\n' for d,c in (x.split('|') for x in mem.split('#') if x))
src=f'''// {C}::Alloc() -- the AI state-group factory: new {C} (operator new 0x00BFEA1A, 0x{size:X} bytes) with its compiler-generated default constructor inlined: CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase 0x009126C0 (out of line), then the {C} vftable 0x{vt.upper()}
// Leaf: ?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x{a.upper()}, 36 bytes (/Os: push esi ; push 0x{size:x} ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ; push 0x{size:x} = sizeof({C}) (Ego_r.pdb); vftable 0x{vt.upper()} (RTTI .?AV{C}@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark {C}'s default ctor compiler-generated, so the class declares none and `new {C}` inlines the
//   implicit one, as retail does. Layout: no engine header models {C}, so it is declared here on engine/CAIStateGroup_FlyingThingBase.h (the landed
//   SmallBirdWander 0x008FF84E form), with its Ego_r.pdb members at their offsets; virtuals: the retail vftable slots bound to {C} spellings.
//   Base: CAIStateGroup_FlyingThingBase's default ctor is user-declared in Ego_r + FableWin (public), so FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
//     declares it and the inlined implicit ctor calls the landed 0x009126C0 out of line.
// BEST AFTER run rs1 (agent BEH11): slot 12 0x{ua.upper()} (and slot 1 0x{ia.upper()} where rs1 respelt it) bind rs1's PDB spellings of the landed rows.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_C3DVECTOR
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
enum EScriptAIPriority;
class CAIBrain; class CThingAICreature; class CCharString;
class {C} : public CAIStateGroup_FlyingThingBase {{
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x{a.upper()} Ego_r.pdb + FableWin.pdb
    virtual void Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&); // slot 1 0x{ia.upper()} Ego_r.pdb + FableWin.pdb ?Initialise@{C}@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
    virtual void Update();                                              // slot 12 0x{ua.upper()} Ego_r.pdb + FableWin.pdb ?Update@{C}@@UAEXXZ
protected:
{ms}}};
FABLE_STATIC_ASSERT(sizeof({C}) == 0x{size:x});

CAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()
{{
    return new {C};
}}
'''
open(f'{B}/src/{a}.cpp','w').write(src)
t=open(os.popen(f"ls {os.environ['W']}/rebuild/tests/00/8f/*_008ff84e_test.cpp").read().strip()).read()
open(f'{B}/src/{a}_test.cpp','w').write(t.replace('008ff84e',a).replace('CAIStateGroup_SmallBirdWander',C).replace('0x24',f'0x{size:x}').replace('pad[0x1c]',f'pad[0x{size-8:x}]'))
open(B+'/spec.tsv','a').write(f'{a}\t{C}\t36\t?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ\t??2@YAPAXI@Z;??0CAIStateGroup_FlyingThingBase@@QAE@XZ;??_7{C}@@6B@\t{vt}\n')
print('ok',a)
