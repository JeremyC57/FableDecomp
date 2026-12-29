import os,struct,re
from capstone import *
d=open(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); b=va+0x400000; t=d[rp:rp+rs]
c=Cs(CS_ARCH_X86,CS_MODE_32)
T='''430345 43019f 430022 CPlayerGuiDef|ScriptSprites 459bb6
453309 4517e5 450f79 CUILocaleGraphicsDef|WorldMapRegionName 45a0ee
45336d 451835 450fd5 CMaterialDef|BlendedSwordHitEffects 455cd1
45338b 451876 451022 CCombatTypeDef|AttackPatterns 455da3
453429 451916 4510e8 CTargetingDef|TargetingRanges 4538cb
4534a6 4519d9 4511cf COpinionPersonalityDef|AttitudeEnabled 456f71
4534c4 451a1a 45121c COpinionSourceDef|ProducedOpinion 456ffe
453536 451a5b 451269 CArmourDef|AugmentationResponse 458573
453572 451add 451303 CCombatAbilityBlockingData|ValidBlockWeaponTypes 453de0
454ad1 45170f 450e6e CGlobalDef|ConversationCameras 458994
454aef 4517bb 450f2c CPlayerGuiDef|GameActionValues 459bb6'''
def dis(a,n): return list(c.disasm(t[a-b:a-b+n],a))
def calls(a,n):
    r=[]
    for i in dis(a,n):
        if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'): r.append(i.op_str)
        if i.mnemonic=='ret': break
    return r
for l in T.splitlines():
    m,tr,ba,mem,cal=l.split(); m,tr,ba,cal=[int(x,16) for x in(m,tr,ba,cal)]
    sz=[i.op_str for i in dis(ba,60) if i.mnemonic=='push' and re.match(r'(0x)?[0-9a-f]+$',i.op_str)][:1]
    at=[]
    L=dis(cal,2600)
    for k,i in enumerate(L):
        if i.mnemonic=='call' and i.op_str==hex(m):
            le=[x for x in L[max(0,k-4):k] if 'ecx' in x.op_str.split(',')[0]]
            at.append(le[-1].mnemonic+' '+le[-1].op_str if le else '?')
    print(hex(m),'->tree',hex(tr) in calls(m,40),'->base',hex(ba) in calls(tr,60),'node',sz,mem,at)
