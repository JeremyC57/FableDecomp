# gen.py : C_ACTION_3, the actions with one pointer member over CCreatureActionBase: constructor and copy constructor on the shared headers. Writes e/ROW.cpp, inc/engine (headers with opt-ins), newinc (new headers).
import re,glob,os,sys
A='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_3/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h/'
D='(account C, 2026-12-25)'
def show(p): return os.popen('git -C %s show HEAD:%s'%(W,p)).read()
FL=os.popen('git -C %s ls-files rebuild/src/compiled'%W).read().split()
SRC={f[-12:-4]:f for f in FL}
R='FABLE_RETAIL_'
# class (without CCreatureAction_) | member | pointee | ctor row | copy row | switches that give the retail class | form of the header (P: member typed, O: opaque bytes, C: copy ctor is there, N: new) | ctor params | ctor args float float anim [sound] a b | member init | table
T='''PlayerInteractionGreet|PTarget|CThing|0062dad0|0062ef60|{U}_VIRTUAL_MODEL {U}_CTOR|P|CThing* target|-1.0f, 0.0f, "STANDARD_WAVE"|target
PlayerInteractionInsult|PTarget|CThing|0062dbc0|0062efe0|{U}_VIRTUAL_MODEL {U}_CTOR|P|CThing* target|-1.0f, 0.0f, "STANDARD_INSULT"|target
PlayerInteractionThreaten|PTarget|CThing|0062dca0|0062f060|{U}_VIRTUAL_MODEL {U}_CTOR|P|CThing* target|-1.0f, 0.0f, "STANDARD_THREATEN"|target
PlayerInteractionBribe|PTarget|CThing|0062dd80|0062f0e0|{U}_VIRTUAL_MODEL {U}_CTOR|P|CThing* target|-1.0f, 0.0f, "STANDARD_BRIBE"|target
PlayerInteractionFlirt|PTarget|CThing|0062de60|0062f160|{U}_VIRTUAL_MODEL {U}_CTOR|P|CThing* target|-1.0f, 0.0f, "STANDARD_FLIRT"|target
TavernGameMasterInteraction|PTarget|CThing|0062df40|0062f1e0|{U}_VIRTUAL_MODEL {U}_CTOR|P|CThing* target|-1.0f, 0.0f, "STANDARD_WAVE"|target
AddRealObjectToInventory|PReceivedObject|CThingObject|007eb2d0|007eb420||N|CThingObject& receivedObject|0.0f, 0.0f, ""|&receivedObject
PlayerInteractionViewQuests|PTarget|CThing|007eb490|007eb600|{U}_VIRTUAL_MODEL|O|CThing* target|-1.0f, 0.0f, ""|target
UseSwitch|PSwitch|CThing|007ee010|007ee160||N|CThing& switchThing|-1.0f, 1.0f, "PICK_UP_OBJECT"|&switchThing
OpenChest|PChest|CThing|007ee7e0|007eea80|{U}|P|CThing& chest, const CCharString& animation|-1.0f, 1.0f, animation|&chest
BlowHorn|PObjectToUse|CThing|00842ec0|0084c2c0|{U}|C|CThing& horn|-1.0f, 1.0f, "BLOW_KNOTHOLE_HORN", owner.GetSoundPair("HORN_BLOW")|&horn
ShopkeeperPutAway|Goods|CThing|00843670|0084c240||P|CThing* goods|-1.0f, 1.0f, "PUT_AWAY"|goods
PickUpGenericBox|PThingToPickUp|CThing|00843700|0084c670|CCREATUREACTION_GENERICBOX|P|CThing& target|-1.0f, 0.0f, "ST_PICK_UP_GENERIC_BOX"|&target
FillBucket|PAICreature|CThingAICreature|00843840|0084c5f0|{U}_VIRTUAL_MODEL GOTOWELL_PASS29|P|-|-1.0f, 1.0f, "STANDARD_SCARED"|&creature
ShowLove|PAICreature|CThingAICreature|008438c0|0084c750|{U}_VIRTUAL_MODEL|O|-|-1.0f, 0.0f, "STANDARD_EXCITED"|&creature
PickUpJugToFill|PThingToPickUp|CThing|00844140|0084cac0|TAVERN_FILL_JUG_PASS30|P|CThing& target|-1.0f, 0.0f, "FILL_JUG_INTO"|&target
PutDownJugFromFilling|PThingToPutDown|CThing|008441d0|0084cb40|TAVERN_FILL_JUG_PASS30|P|CThing& jug|-1.0f, 0.5f, "FILL_JUG_OUTOF"|&jug
GetOutOfBed|PBed|CThing|00860060|00860240|{U}|P|CThing& bed, const CCharString& animation|-1.0f, 0.5f, animation, CSoundPair(), 100, 50|&bed
BanditKingThrowWeapons|Target|CThingCreatureBase|008c7fd0|008c9790|{U}|P|CThingCreatureBase& target|-1.0f, 0.75f, "BK_THROW_WEAPONS"|=&target
KickCreature|PTarget|CThingCreatureBase|00933f10|00934000||P|CThingCreatureBase* target|-1.0f, 0.8f, "KICK"|target
PickCrop|PObjectToUse|CThingObject|009405f0|009406e0|{U}|C|CThingObject& crop|-1.0f, 1.0f, "PICKING"|&crop
MagicBlast|PEnemy|const CThingCreatureBase|00982150|009826d0||N|const CThingCreatureBase& enemy|-1.0f, 1.0f, "STANDARD_CAST"|&enemy
Hammer|PObjectToUse|CThing||0084c880|{U}_VIRTUAL_MODEL|O||''|'''
TAB={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tt/act2.tsv'):
    q=l.rstrip('\n').split('\t'); TAB[q[1][4:-5]]=q[0].upper()
PDBN=dict(l.rstrip('\n').split('\t')[:2] for l in open(A+'slots.tsv')) if os.path.exists(A+'slots.tsv') else {}
out=[]
for l in T.split('\n'):
    n,m,p,ct,cp,sw,form,par,arg,ini=l.split('|'); c='CCreatureAction_'+n; U=c.upper(); sw=[x.replace('{U}',U) for x in sw.split()]
    decl='    %s(const %s& other);                      // 0x%s'%(c,c,cp.upper())
    ctd='    %s(CThingCreatureBase& owner, %s);   // 0x%s'%(c,par,ct.upper()) if par!='-' else '    %s(CThingAICreature& creature);   // 0x%s'%(c,ct.upper())
    csw=[]; tsw=[]
    H='rebuild/include/engine/%s.h'%c
    if form=='N':
        h='''#ifndef FABLE_ENGINE_%s_H
#define FABLE_ENGINE_%s_H
// %s %s: the whole class for the rows that define its functions or emit its table.
// Table 0x%s, 70 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records (%s : CCreatureActionBase). Layout: the base is 0xA8 bytes in Fable.exe (0xB4 in Ego_r.pdb).
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase; class CThingObject;
class %s : public CCreatureActionBase {
public:
%s
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
#ifdef FABLE_RETAIL_%s_COPY_CTOR
%s
#endif
private:
    CIntelligentPointer<%s> %s;    // +0xa8
};
FABLE_STATIC_ASSERT(sizeof(%s) == 0xb0);
#endif
'''%(U,U,c,D,TAB[c],c,c,ctd,U,decl,p,m,c)
        csw=[U+'_COPY_CTOR']; open(A+'newinc/engine/%s.h'%c,'w').write(h); open(A+'inc/engine/%s.h'%c,'w').write(h)
    elif form in 'PO':
        h=show(H); csw=[U+'_COPY_CTOR']
        k=re.search(r'^class %s ?: ?public CCreatureActionBase ?\{\n(?:public:\n)?'%c,h,re.M); assert k,(c,'class line')
        assert 'public:' in k[0] or 'public:' in h[k.end():k.end()+20],c
        note='    // Opt-in %s, off by default: the copy constructor, out of line in Fable.exe (compiler-generated in Ego_r.pdb and FableWin.pdb); Clone calls it.\n'%D
        if form=='P': h=h[:k.end()]+'#ifdef %s%s_COPY_CTOR\n'%(R,U)+note+decl+'\n#endif\n'+h[k.end():]
        else:
            tsw=[U+'_CTOR']
            o=re.search(r'^    unsigned char %s\[0x8\];.*\n'%m,h[k.end():],re.M); assert o,(c,'member'); i=k.end()+o.start(); j=k.end()+o.end()
            new='#ifdef %s%s_CTOR\n    // Opt-in %s, off by default: the constructor (Ego_r.pdb and FableWin.pdb) and the member with its type of the class record. Same offset and size.\n'%(R,U,D)
            if ct: new+=ctd+'\n'
            new+='#ifdef %s%s_COPY_CTOR\n%s\n#endif\n    CIntelligentPointer<%s> %s;    // +0xa8\n#else\n%s#endif\n'%(R,U,decl,p,m,h[i:j])
            h=h[:i]+new+h[j:]
            q='#include "engine/CCreatureActionBase.h"\n'; assert q in h[:k.start()],c
            x=h.rindex(q,0,k.start())+len(q); h=h[:x]+'#ifdef %s%s_CTOR\n#include "engine/CIntelligentPointer.h"\nclass CThing; class CThingCreatureBase; class CThingAICreature;\n#endif\n'%(R,U)+h[x:]
        open(A+'inc/engine/%s.h'%c,'w').write(h)
    PRE=['CCHARSTRING','BASE_OBJECT','CTHING','CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CINTELLIGENTPOINTER','CCREATUREACTIONBASE','CCREATUREACTIONBASE_FULL_MEMBERS','CCOUNTEDPOINTER','C3DVECTOR','DEF_CLASS_BASE']
    if 'AICreature' in p: PRE.append('CTHINGAICREATURE')
    for a,kind in ((ct,'ctor'),(cp,'copy')):
        if not a: continue
        t=show(SRC[a]); hd=[]
        for x in t.split('\n'):
            if not x.startswith('//'): break
            if x.startswith('// Leaf:'): continue
            hd.append(x)
        s=PRE+sw+tsw+(csw+['CINTELLIGENTPOINTER_COPY','CCREATUREACTIONBASE_COPYCTOR'] if kind=='copy' else ['CCREATUREACTIONBASE_ANIMCTOR'])
        if kind=='ctor' and ini.startswith('='): s.append('CINTELLIGENTPOINTER_ASSIGN')
        if 'GetSoundPair' in arg and kind=='ctor': s.append('CTHING_ORIGINAL_VTABLE')
        inc=['fable_string.h','stlport/fable_containers.h','engine/CThingAICreature.h' if 'AICreature' in p else 'engine/CThingCreatureBase.h','engine/CThingObject.h' if 'CThingObject' in p else 'engine/CThing.h','engine/CCreatureActionBase.h','engine/%s.h'%c]
        if kind=='copy':
            leaf='??0%s@@QAE@ABV0@@Z'%c
            b='%s::%s(const %s& other)\n    : CCreatureActionBase(other)\n    , %s(other.%s)\n{\n}\n'%(c,c,c,m,m)
        else:
            leaf=None; o='owner' if par!='-' else 'creature'
            ar=[x.strip() for x in re.split(r', (?![^(]*\))',arg)]; f=ar[:2]; an=ar[2]; so=ar[3] if len(ar)>3 else 'CSoundPair()'; z=', '.join(ar[4:]) or '0, 0'
            if so=='CSoundPair()': so='CSoundPair()'
            head='%s::%s(CThingCreatureBase& owner, %s)'%(c,c,par) if par!='-' else '%s::%s(CThingAICreature& creature)'%(c,c)
            call='    : CCreatureActionBase(%s, %s, %s, GetRandomAnimFromName(%s, %s), %s, %s)\n'%(o,f[0],f[1],o,an,so,z)
            b=head+'\n'+call+('    , %s(%s)\n{\n}\n'%(m,ini) if not ini.startswith('=') else '{\n    %s = CIntelligentPointer<%s>(%s);\n}\n'%(m,p,ini[1:]))
        hd.append('// Class %s: the shared headers in place of the local copies; the class table has retail\'s 70 slots.'%D)
        if leaf: hd.insert(1,'// Leaf: '+leaf)
        open(A+'e/%s.cpp'%a,'w').write('\n'.join(hd)+'\n'+''.join('#define %s%s\n'%(R,x) for x in dict.fromkeys(s))+''.join('#include "%s"\n'%x for x in inc)+b); out.append(a)
import shutil; shutil.copyfile(A+'007eb390.cpp',A+'e/007eb390.cpp'); out.append('007eb390')
open(A+'e_rows.txt','w').write('\n'.join(out)+'\n'); print(len(out),'rows')
import subprocess; subprocess.check_call(['python3','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/hdfix.py','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_3'])
