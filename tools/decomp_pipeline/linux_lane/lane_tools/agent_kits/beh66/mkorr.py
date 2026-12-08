# mkorr.py <batchdir> <rows.def>: write src/<a>.cpp + src/<a>_test.cpp for CAIStateGroup_OpinionReactionRoot tier-1b rows from family
# templates. rows.def lines: addr<TAB>name<TAB>len<TAB>family<TAB>arg1<TAB>arg2
import sys,os
B,defs=sys.argv[1:3]; A=os.environ['A']
os.makedirs(B+'/src',exist_ok=True)
PRE={k:open(f'{A}/draft/{k}.h').read() for k in ('pre_orr','pre_orr_deed','pre_wife','pre_anim')}
C='CAIStateGroup_OpinionReactionRoot'
ID=('// Identity: Ego_r.pdb + FableWin.pdb {leaf} (private bool, thiscall); its address is in the Behaviours table initializer\n'
    '//   (row 0x01221D20).\n'
    '// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, add-only opt-in _REACTIONHANDLERS, agent BEH3).\n')
def fam_offer(n,a,l,text,_):
    hdr=(f'// {C}::{n}() -- turn to face the thing reacted to, then say "{text}"; true once the speech finished\n'
         f'// Leaf: ?{n}@{C}@@AAE_NXZ\n'
         f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {l} bytes: TurnToFace 0x0095EDF0 (false returns its al), the CCharString ctor 0x0099EBF0\n'
         f'//   (literal, -1), WaitForTextToLoadThenSpeak 0x0095ED80 (layer 1 = DIALOGUE_LAYER_MIDGROUND), `!= 2` kept in bl across the dtor\n'
         f'//   0x0099EAE0, then `test bl,bl ; sete al`. The bool is declared before the string scope (the bl result outlives the string).\n')
    body=(f'bool {C}::{n}()\n{{\n    if (!TurnToFace())\n        return false;\n    bool in_progress;\n    {{\n'
          f'        CCharString text("{text}", -1);\n'
          f'        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED;\n'
          f'    }}\n    if (in_progress)\n        return false;\n    return true;\n}}\n')
    test=('struct Root { bool face; int speak; int calls;\n'
          '  bool TurnToFace() { ++calls; return face; } int Wait() { ++calls; return speak; }\n'
          '  bool Update() { if (!TurnToFace()) return false; bool in_progress; { in_progress = Wait() != 2; } if (in_progress) return false; return true; } };\n'
          'static bool run(bool f, int s, int* calls) { Root r = { f, s, 0 }; bool b = r.Update(); *calls = r.calls; return b; }\n'
          'int main()\n{\n    int c1, c2, c3;\n    bool a = run(false, 2, &c1), b = run(true, 2, &c2), d = run(true, 1, &c3);\n'
          f'    if (!(!a && c1 == 1 && b && c2 == 2 && !d && c3 == 2)) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}\n')
    return 'pre_orr',hdr,body,test
def fam_dist(n,a,l,op,c):
    hdr=(f'// {C}::{n}() -- runnable while the thing reacted to is {"within" if op=="<" else "farther than"} {c} of the creature\n'
         f'// Leaf: ?{n}@{C}@@AAE_NXZ\n'
         f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {l} bytes: PBrain->PCreature (+0x04, +0x18) loaded, GetPItem 0x00A01B50 on\n'
         f'//   ThingReactingTo (+0x6B), CThing::GetPos 0x004C73D0 on the creature then on the target, the target-minus-creature difference,\n'
         f'//   its x87 magnitude (fsqrt) compared {op} the float literal ({c}), `mov al,1` / `xor al,al` (the if / return form).\n')
    if c in ('2.4f','8.4f'):
        base={'2.4f':'2.0f','8.4f':'7.0f'}[c]
        hdr+=(f'//   The literal is {base} * 1.2f (retail {"0x4019999A" if c=="2.4f" else "0x41066667"}: the float product of FollowUpdate\'s {base} distance\n'
              f'//   (FollowCloseUpdate 0x00985420 / FollowFarUpdate 0x00985430) and 1.2f; plain {c} would be {"0x4019999A" if c=="2.4f" else "0x41066666"}). FITTED spelling.\n')
        cexpr=f'{base} * 1.2f'
    else: cexpr=c
    body=(f'bool {C}::{n}()\n{{\n    if ((ThingReactingTo->GetPos() - GetCreature().GetPos()).GetMagnitude() {op} {cexpr})\n'
          f'        return true;\n    return false;\n}}\n')
    test=('#include <cmath>\nstruct V { float x, y, z; };\n'
          f'static bool rule(V t, V c) {{ float dx = t.x - c.x, dy = t.y - c.y, dz = t.z - c.z; if ((float)std::sqrt(dx*dx + dy*dy + dz*dz) {op} {cexpr}) return true; return false; }}\n'
          'int main()\n{\n    V o = { 0, 0, 0 }; V n = { 0.5f, 0.5f, 0.0f }; V f = { 30.0f, 0, 0 };\n'
          f'    bool want_near = {"true" if op=="<" else "false"};\n'
          f'    if (!(rule(n, o) == want_near && rule(f, o) == !want_near)) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}\n')
    return 'pre_orr',hdr,body,test
def fam_comment(n,a,l,deed,dv):
    hdr=(f'// {C}::{n}() -- post the {deed} deed to the hero opinion deed log of the thing reacted to; always true\n'
         f'// Leaf: ?{n}@{C}@@AAE_NXZ\n'
         f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {l} bytes: three GetPItem 0x00A01B50 on ThingReactingTo (+0x6B: null, IsDead +0x91\n'
         f'//   bit 0, then the TCI_HERO_OPINION_DEED_LOG presence bit +0x28 & 0x20000 inside GetTC), the CVectorMap LowerBound 0x0040F020 lookup\n'
         f'//   (key 0x51), CThing::GetPos 0x004C73D0 of the creature, CTCHeroOpinionDeedLog::PostDeed 0x006C6990 (deed {dv}, post type 1\n'
         f'//   RECIPIENT, the rest 0); `mov al,1`.\n')
    body=(f'bool {C}::{n}()\n{{\n    if (ThingReactingTo.Get() != 0 && !ThingReactingTo.Get()->IsDead())\n    {{\n'
          f'        CTCHeroOpinionDeedLog* ptc_deed_log;\n'
          f'        if (ThingReactingTo.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &ptc_deed_log))\n'
          f'            ptc_deed_log->PostDeed({deed}, GetCreature().GetPos(), 0, &GetCreature(),\n'
          f'                OPINION_POST_DEED_TYPE_RECIPIENT, false, false, 0, false, 0);\n    }}\n    return true;\n}}\n')
    test=('struct Log { int posted; long deed; };\nstruct Thing { bool dead; Log* log; };\n'
          f'static bool rule(Thing* t) {{ if (t != 0 && !t->dead) {{ if (t->log) {{ t->log->posted++; t->log->deed = {dv}; }} }} return true; }}\n'
          'int main()\n{\n    Log lg = { 0, 0 }; Thing alive = { false, &lg }; Thing dead = { true, &lg }; Thing nolog = { false, 0 };\n'
          '    bool ok = rule(0) && rule(&dead) && rule(&nolog) && lg.posted == 0 && rule(&alive) && lg.posted == 1 && lg.deed == '+dv+';\n'
          f'    if (!ok) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}\n')
    return 'pre_orr_deed',hdr,body,test
def fam_wifedeed(n,a,l,deed,dv):
    hdr=(f'// {C}::{n}() -- post the {deed} deed to the hero opinion deed log of the thing reacted to; always true\n'
         f'// Leaf: ?{n}@{C}@@AAE_NXZ\n'
         f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {l} bytes: GetPItem 0x00A01B50 on ThingReactingTo (+0x6B), the TCI_HERO_OPINION_DEED_LOG\n'
         f'//   bit +0x28 & 0x20000 and LowerBound 0x0040F020 (key 0x51) of GetTC, a second GetPItem for GetPos 0x004C73D0 (the target\'s position),\n'
         f'//   CTCHeroOpinionDeedLog::PostDeed 0x006C6990 (deed {dv}, post type 1 RECIPIENT, creature PBrain->PCreature, the rest 0); `mov al,1`.\n')
    body=(f'bool {C}::{n}()\n{{\n    CTCHeroOpinionDeedLog* ptc_deed_log;\n'
          f'    if (ThingReactingTo.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &ptc_deed_log))\n'
          f'        ptc_deed_log->PostDeed({deed}, ThingReactingTo.Get()->GetPos(), 0, &GetCreature(),\n'
          f'            OPINION_POST_DEED_TYPE_RECIPIENT, false, false, 0, false, 0);\n    return true;\n}}\n')
    test=('struct Log { int posted; long deed; };\nstruct Thing { Log* log; };\n'
          f'static bool rule(Thing* t) {{ if (t->log) {{ t->log->posted++; t->log->deed = {dv}; }} return true; }}\n'
          'int main()\n{\n    Log lg = { 0, 0 }; Thing with = { &lg }; Thing without = { 0 };\n'
          '    bool ok = rule(&without) && lg.posted == 0 && rule(&with) && lg.posted == 1 && lg.deed == '+dv+';\n'
          f'    if (!ok) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}\n')
    return 'pre_wife',hdr,body,test
def fam_wiferun(n,a,l,kind,_):
    if kind=='notjust':
        hdr=(f'// {C}::{n}() -- runnable unless the creature is a wife who has just married\n')
        cond='    CTCWife* ptc_wife;\n    if (GetCreature().GetTC(TCI_WIFE, &ptc_wife) && ptc_wife->JustMarried)\n        return false;\n    return true;\n'
        desc='JustMarried (+0x25) set -> `xor al,al`, else `mov al,1`.'
        rule='static bool rule(bool has, bool just, int att) { (void)att; if (has && just) return false; return true; }\n'
        chk='rule(false,true,13) && rule(true,false,13) && !rule(true,true,13)'
    else:
        hdr=(f'// {C}::{n}() -- runnable when the creature is a wife who has just married and loves or likes the hero\n')
        cond=('    CTCWife* ptc_wife;\n    if (GetCreature().GetTC(TCI_WIFE, &ptc_wife) && ptc_wife->JustMarried &&\n'
              '        (ptc_wife->OpinionAttitude == OPINION_ATTITUDE_TYPE_WIFE_LOVE || ptc_wife->OpinionAttitude == OPINION_ATTITUDE_TYPE_WIFE_LIKE))\n'
              '        return true;\n    return false;\n')
        desc='JustMarried (+0x25) and OpinionAttitude (+0x10) 13 / 14 (WIFE_LOVE / WIFE_LIKE) -> `mov al,1`, else `xor al,al`.'
        rule='static bool rule(bool has, bool just, int att) { if (has && just && (att == 13 || att == 14)) return true; return false; }\n'
        chk='!rule(false,true,13) && !rule(true,false,13) && rule(true,true,13) && rule(true,true,14) && !rule(true,true,15)'
    hdr+=(f'// Leaf: ?{n}@{C}@@AAE_NXZ\n'
          f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {l} bytes: PBrain->PCreature, the TCI_WIFE presence bit (+0x38 & 0x800000, interface 215)\n'
          f'//   and LowerBound 0x0040F020 (key 0xD7) of CThing::GetTC; {desc}\n')
    body=f'bool {C}::{n}()\n{{\n'+cond+'}\n'
    test=rule+f'int main()\n{{\n    if (!({chk})) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}\n'
    return 'pre_wife',hdr,body,test
def fam_anim(n,a,l,text,anim):
    layer='DIALOGUE_LAYER_MIDGROUND'; ln='1'
    if ':' in anim: anim,ln=anim.split(':'); layer={'1':'DIALOGUE_LAYER_MIDGROUND','2':'DIALOGUE_LAYER_BACKGROUND'}[ln]
    hdr=(f'// {C}::{n}() -- turn to face the thing reacted to, say "{text}", then play "{anim}" at it;\n'
         f'//   true once the animation action finished\n'
         f'// Leaf: ?{n}@{C}@@AAE_NXZ\n'
         f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {l} bytes: the OfferGift*Update prologue (TurnToFace 0x0095EDF0, the text through\n'
         f'//   WaitForTextToLoadThenSpeak 0x0095ED80 at layer {ln} ({layer}), `!= 2` in bl across the CCharString dtor), then in the same stack slot the\n'
         f'//   animation name (CCharString ctor 0x0099EBF0), the by-value CIntelligentPointer<const CThing> from ThingReactingTo (base ctor\n'
         f'//   0x00A01B10, vtable 0x01237F1C, GetPItem 0x00A01B50, SetPItem 0x00A01B90), CCreatureAction_PlayAnimation 0x008424F0 (creature,\n'
         f'//   name, CSoundPair(), false, true, false, 0, 0), CAIStateGroupBase::AIAction_PerformActionTargetFaceAndWait 0x0097DCB0 (.., false),\n'
         f'//   ~CCreatureActionBase 0x00693EF0, ~CCharString 0x0099EAE0, `== 2`. Both strings sit in sibling block scopes (one shared slot).\n')
    body=(f'bool {C}::{n}()\n{{\n    if (!TurnToFace())\n        return false;\n    bool in_progress;\n    {{\n'
          f'        CCharString text("{text}", -1);\n'
          f'        in_progress = WaitForTextToLoadThenSpeak(text, NSpeechGainManager::{layer}) != AI_ACTION_FINISHED;\n'
          f'    }}\n    if (in_progress)\n        return false;\n    {{\n'
          f'        CCharString anim("{anim}", -1);\n'
          f'        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), anim, CSoundPair(), false, true, false, 0, 0),\n'
          f'            ThingReactingTo, false) == AI_ACTION_FINISHED;\n    }}\n}}\n')
    test=('struct Root { bool face; int speak; int act; int calls;\n'
          '  bool TurnToFace() { ++calls; return face; } int Wait() { ++calls; return speak; } int Act() { ++calls; return act; }\n'
          '  bool Update() { if (!TurnToFace()) return false; bool in_progress; { in_progress = Wait() != 2; } if (in_progress) return false; { return Act() == 2; } } };\n'
          'static bool run(bool f, int s, int x, int* calls) { Root r = { f, s, x, 0 }; bool b = r.Update(); *calls = r.calls; return b; }\n'
          'int main()\n{\n    int c1, c2, c3, c4;\n    bool a = run(false, 2, 2, &c1), b = run(true, 1, 2, &c2), d = run(true, 2, 1, &c3), e = run(true, 2, 2, &c4);\n'
          f'    if (!(!a && c1 == 1 && !b && c2 == 2 && !d && c3 == 3 && e && c4 == 3)) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}\n')
    return 'pre_anim',hdr,body,test
F=dict(offer=fam_offer,dist=fam_dist,comment=fam_comment,wifedeed=fam_wifedeed,wiferun=fam_wiferun,anim=fam_anim)
n=0
for l in open(defs):
    if not l.strip() or l.startswith('#'): continue
    a,nm,ln,fam,x1,x2=(l.rstrip('\n').split('\t')+['',''])[:6]
    pre,hdr,body,test=F[fam](nm,a,ln,x1,x2)
    leaf=f'?{nm}@{C}@@AAE_NXZ'
    open(f'{B}/src/{a}.cpp','w').write(hdr+ID.format(leaf=leaf)+PRE[pre]+body)
    open(f'{B}/src/{a}_test.cpp','w').write('#include <cstdio>\n'+test+f'    std::printf("{a}_TEST PASS\\n");\n    return 0;\n}}\n')
    n+=1
print(n,'rows written')
