# after gen.py: members with their real type behind the _CONSTRUCTORS switch, and hand edits of rows
import re
A='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_8/'
R='FABLE_RETAIL_'
def hdr(c,fields,inc=()):
    sw=R+c.upper()+'_CONSTRUCTORS'
    for d in ('inc','newinc'):
        import os
        p=A+d+'/engine/%s.h'%c
        if not os.path.exists(p): continue
        t=open(p).read()
        if 'their own types' in t: continue
        i=t.index('#ifdef '+sw); e=t.index('\n#pragma pack(pop)',i); body=t[i:e]
        for old,new in fields:
            ls=[l for l in body.split('\n') if re.match(r'\s+(float|unsigned char)\s+(%s)\b'%old,l)]; assert ls,(c,old)
            blk='\n'.join(ls)+'\n'; assert blk in body,(c,old)
            body=body.replace(blk,'#ifdef %s\n    %s   // the member in its own type\n#else\n%s#endif\n'%(sw,new,blk))
        tail=t[e:]; j=tail.index('\n#else') if '\n#else' in tail else len(tail)
        k=tail[:j]; names='|'.join(f[0] for f in fields); out=[]
        for l in k.split('\n'):
            if 'STATIC_ASSERT' in l and re.search(r', (%s)\)'%names,l): l='#ifndef %s\n%s\n#endif'%(sw,l)
            out.append(l)
        k='\n'.join(out).replace('\n#endif\n#ifndef %s\n'%sw,'\n')
        t=t[:i]+body+k+tail[j:]
        for x in inc: t=t.replace('class %s : '%c,'class %s : '%c,1)
        # complete types before the pack
        q=t.index('#include "engine/CCombatActionBase.h"'); q2=t.index('\n',q)+1
        t=t[:q2]+''.join('#ifdef %s\n#include "engine/%s.h"\n#endif\n'%(sw,x) for x in inc)+t[q2:]
        open(p,'w').write(t)
V='C3DVector'
hdr('CCreatureAction_BlockBase',[(r'MovementDirection_[XYZ]','C3DVector     MovementDirection;')],[V])
hdr('CCreatureActionHero180RunningTurn',[(r'RequiredFacing_[XYZ]','C3DVector     RequiredFacing;')],[V])
hdr('CCreatureAction_Ambush',[(r'JumpDest_[XYZ]','C3DVector     JumpDest;')],[V])
hdr('CCreatureAction_ScorpionCharge',[(r'StartPos_[XYZ]','C3DVector     StartPos;')],[V])
hdr('CCreatureAction_BattleChargeImpact',[('Left','CIntelligentPointer<CThing> Left;'),('Right','CIntelligentPointer<CThing> Right;')],['CIntelligentPointer'])
hdr('CCreatureAction_BattleChargeMiss',[('Left','CIntelligentPointer<CThing> Left;'),('Right','CIntelligentPointer<CThing> Right;')],['CIntelligentPointer'])
def row(a,*subs):
    p=A+'e/%s.cpp'%a; t=open(p).read()
    for o,n in subs:
        if n in t: continue
        assert o in t,(a,o); t=t.replace(o,n,1)
    open(p,'w').write(t)
row('008f4f40',('#define FABLE_RETAIL_CCREATUREACTION_DRAGONSWOOP_CONSTRUCTORS\n','#define FABLE_RETAIL_CCREATUREACTION_DRAGONSWOOP_CONSTRUCTORS\n#define FABLE_RETAIL_DRAGON_SWOOP_PASS29\n'))
row('008bb320',('GetCombatSoundPair','GetSoundPair'),('#define FABLE_RETAIL_CTHINGCREATUREBASE\n','#define FABLE_RETAIL_CTHINGCREATUREBASE\n#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE\n'))
for a in ('008bce10','008bce50'): pass
c='CCreatureAction_FinishFireballSpell'
for d in ('inc',):
    p=A+d+'/engine/%s.h'%c; t=open(p).read()
    if t.count('SetAnims')<2:
        i=t.index('_CONSTRUCTORS'); m=re.compile(r'(    CCreatureAction_FinishFireballSpell\([^\n]*\n)+').search(t,i); t=t[:m.end()]+'private:\n    void SetAnims();   // 0x008BAB70\n'+t[m.end():]; open(p,'w').write(t)
# CastBattleCharge: Dir stands at +0x115 in Fable.exe
c='CCreatureAction_CastBattleCharge'; p=A+'inc/engine/%s.h'%c; t=open(p).read(); sw=R+c.upper()+'_CONSTRUCTORS'
if '_pad121' not in t:
    x='class CCreatureAction_CastBattleCharge : public CCombatActionBase {\n'; assert t.count(x)==1
    t=t.replace(x,'#ifdef %s\n#pragma pack(push, 1)   // Dir stands at +0x115 (Ego_r.pdb +0x12d)\n#endif\n'%sw+x)
    x='    C3DVector Dir;\n    float Distance;\n    long Level;\n    bool IsZTargetting;\n'; assert t.count(x)==1
    t=t.replace(x,'    C3DVector Dir;\n#ifdef %s\n    unsigned char _pad121[3];\n#endif\n    float Distance;\n    long Level;\n    bool IsZTargetting;\n#ifdef %s\n    unsigned char _pad12d[3];\n#endif\n'%(sw,sw))
    i=t.index('_pad12d[3]'); j=t.index('\n};\n',i)+4; t=t[:j]+'#ifdef %s\n#pragma pack(pop)\n#endif\n'%sw+t[j:]
    open(p,'w').write(t)
for a in ('008bb130','008bb200'):
    p=A+'e/%s.cpp'%a; t=open(p).read()
    if 'goto empty' in t:
        i=t.index('    if (animationName.PStringData == 0) {'); t=t[:i]+'''    if (animationName == "") {
        OneAnimCast = false;
        SetCombatAnimation("WILL_CAST_FORCE_SPELL_INTO");
    } else {
        OneAnimCast = true;
        SetCombatAnimation(animationName);
    }
}
'''
        open(p,'w').write(t)

row('00855af0',('#define FABLE_RETAIL_C3DVECTOR\n','#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_C3DVECTOR_CLEAR\n'),('    , MovementDirection()\n{\n','{\n    MovementDirection.Clear();\n'))

for a in ('008ce4b0','008ce570'): row(a,('#define FABLE_RETAIL_CINTELLIGENTPOINTER\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n'))
