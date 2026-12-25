import sys,subprocess; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r'); from act import *
K=Kit('C_ACTION_7','CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR','fable_string.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CCreatureActionBase.h engine/CCombatActionBase.h')
B='CCombatActionBase'; G=L+'tt/act2/vt/ghidra_out/'
P=open(G+'fablewin_obj_functions.tsv').read()+open(G+'egor_obj_functions.tsv').read()
SIG={'AAVCThingCreatureBase@@@Z':['CThingCreatureBase& creature'],'AAVCThingCreatureBase@@0@Z':['CThingCreatureBase& creature','CThingCreatureBase& target'],'AAVCThingCreatureBase@@AAVCThing@@@Z':['CThingCreatureBase& creature','CThing& target'],
'AAVCThingCreatureBase@@J@Z':['CThingCreatureBase& creature','long level_to_cast'],'AAVCThingCreatureBase@@_N@Z':['CThingCreatureBase& creature','bool create_effects'],'AAVCThingCreatureBase@@AAVCThing@@M@Z':['CThingCreatureBase& creature','CThing& target','float charge_distance'],
'AAVCThingCreatureBase@@M@Z':['CThingCreatureBase& creature','float float_height'],'PAXAAVCThingCreatureBase@@ABVCCharString@@@Z':['void* haste_key','CThingCreatureBase& creature','const CCharString& animation']}
NEW={'CastWillHarvestSoulSpell','DragonFireBeamOutOf','DragonHoverInto','JackGetUp','TrollVulnerableInto','TrollVulnerableOutOf'}
VIR={}   # class -> list of virtual lines of a new header (order: FableWin.pdb class record), from the tool's compgen
MEM={'008bc660':'    , LevelToCast(level_to_cast)\n','008bd040':'    , CreateEffects(create_effects)\n','008cdff0':'    , HasteKey(haste_key)\n','008b8190':'    , Landed(false)\n','0096bf10':'    , Landed(false)\n','0096bf90':'    , Landed(false)\n','00977290':'    , FloatHeight(float_height)\n','008bb670':'    , ImmediateCast(false)\n    , OneAnimCast(false)\n    , LevelToCast(-1)\n    , TimeLimit(0)\n'}
SKIP='0087e690 0097b620 009533e0'.split()   # by hand below
rows=[l.rstrip('\n').split('\t') for l in open(L+'tt/act4.tsv')]
exec(open(K.A+'vir.py').read())
for tab,vt,slots,rr in rows:
    c=vt[4:].split('@')[0]; U=c.upper()
    todo=[r for r in rr.split(',') if r not in SKIP]
    if not todo: continue
    dec=[]
    for a in todo:
        t=subprocess.run(['python3',L+'r/fnonly.py',a+'.cpp'],capture_output=True,text=True,cwd=K.A+'head').stdout; m=re.search(r'%s::%s\((.*?)\)\s*:\s*CCombatActionBase\(([^;{]*)'%(c,c),t,re.S); assert m,(a,t[-400:])
        two=m[1].count('&')==2 or 'long value' in m[1]; ls=sorted(set(re.findall(r'\?\?0%s@@QAE@([^\s]+)'%c,P))-{'ABV0@@Z'})
        if len(ls)>1: ls=[x for x in ls if (x!='AAVCThingCreatureBase@@@Z')==(a=='00907fb0')]
        assert len(ls)==1,(a,ls); s=ls[0]; sig=SIG[s]; anim=re.search(r'"([A-Z_]+)"\s*(?:, -1)?\);\s*(?:SetCombatAnimation\(name\)|\})',t[m.end()-1:]) or re.search(r'SetCombatAnimation\("(\w+)"',t)
        pr=re.search(r'(\d+), ?(CSoundPair\(\)|GetSoundPair\([^,]+, ?(\(const char\*\)0|0|"\w+")\))',m[2]); assert pr,(a,m[2])
        snd=pr[2] if pr[2]=='CSoundPair()' else 'GetSoundPair(creature, %s)'%('static_cast<const char*>(0)' if '0' in pr[3] and '"' not in pr[3] else pr[3])
        base='creature, '+('target, ' if 'target' in ' '.join(sig) else '')+pr[1]+', '+snd
        dec.append((a,', '.join(sig),base,anim and anim[1],s))
    D1=['%s(%s);   // 0x%s'%(c,x[1],x[0].upper()) for x in dec]
    if c[len(X):] in NEW:
        K.new(c,B,B,'public:\n'+''.join('    %s\n'%d for d in D1)+VIR[c],'0x114',tab,slots,'No member of its own.'); sw=''
    else:
        if c in FORCE: h=None; sw=FORCE[c]
        else: h=K.have(c)
        k=[] if not h else [m for m in re.finditer(r'^class %s ?: ?public \w+ ?\{.*\n'%c,h or '',re.M)]; assert k or not h,c; vm=U+'_VIRTUAL_MODEL'
        pos=(h or '').find('#ifdef FABLE_RETAIL_'+vm); pos=pos if pos>=0 else (h or '').find('defined(FABLE_RETAIL_'+vm)
        if not h: pass
        elif re.search(r'#ifdef FABLE_RETAIL_%s_CTOR\b'%U,h) and pos>=0: sw=vm+' '+U+'_CTOR'
        elif pos>=0: K.edit(c,D1,[i for i,m in enumerate(k) if m.start()>pos][0]); sw=vm+' '+U+'_CONSTRUCTORS'
        else: sw=BRANCH[c]
    for a,sig,base,anim,s in dec:
        body='{\n    {\n        CCharString name("%s", -1);\n        SetCombatAnimation(name);\n    }\n}\n'%anim if anim else ('{\n    SetCombatAnimation(animation);\n}\n' if a=='008cdff0' else '{\n    ChargeDistance = charge_distance;\n}\n' if a=='008c4e20' else '{\n}\n')
        K.put(a,c,sw,'@::@(%s)\n    : CCombatActionBase(%s)\n%s%s'%(sig,base,MEM.get(a,''),body),leaf='??0%s@@QAE@%s'%(c,s))
exec(open(K.A+'hand.py').read())
K.end(); import os; os.system("python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/pin.py %sinc/engine/*.h | tail -1"%K.A)
