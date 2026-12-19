import os,re,hashlib,shutil,struct,sys
S=os.environ['S']; W=os.environ['W']; WK=os.environ['FABLE_P5_WORK']
KN='MC2_BOAST_1'; K=f'{S}/missing_code/kits/{KN}'; PEND=f'rebuild/candidates/manual/pending/2026-12-18_autoport/{KN}'
shutil.rmtree(K,ignore_errors=True); os.makedirs(K+'/logs')
sys.path.insert(0,S+'/missing_code/tools'); from xdis import rd
R=W+'/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
for f in 'BOUNDS CATALOG_EDITS DESCRIPTIVE EXPECTED_MOVES GAPS MANIFEST_RELABEL OPTION_S ORACLE_EDITS OWNERS RENAMED RESIDUAL_OK TABLE_CHANGES VT_ACCEPT LABELS'.split():
    open(f'{K}/{f}.tsv','w').write(open(f'{R}/{f}.tsv').readline())
for f in 'BOOK_EXTRA.txt HDR_AS_HEAD.txt OWNER_DEFINERS.txt HEAD_LEAF.tsv DEFINERS.txt'.split(): open(f'{K}/{f}','w').close()
shutil.copy(W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh',K+'/land_check.sh')
ident={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(WK+'/ident.tsv')}
rows=[l.rstrip('\n').split('\t') for l in open(WK+'/boast.tsv')]
# slot comments per used method
SLOTS={'NewScriptFrame':'7 NewScriptFrame (+0x1C)','MsgOnQuestCompletedBeforeScreenShown':'28 MsgOnQuestCompletedBeforeScreenShown (+0x70)',
 'MsgOnQuestFailedBeforeScreenShown':'29 MsgOnQuestFailedBeforeScreenShown (+0x74)','MsgIsGameInfoClickedPast':'40 MsgIsGameInfoClickedPast (+0xA0)',
 'GetHero':'70 GetHero (+0x118)','DisplayGameInfo':'115 DisplayGameInfo (+0x1CC)','SheatheHeroWeapons':'130 SheatheHeroWeapons (+0x208)',
 'IsHeroNaked':'188 IsHeroNaked (+0x2F0)','RemoveHeroClothing':'189 RemoveHeroClothing (+0x2F4)','IsPlayerWieldingWeapon':'195 IsPlayerWieldingWeapon (+0x30C)',
 'GetHeroHealth':'257 GetHeroHealth (+0x404)','SetBoastAsFailed':'305 SetBoastAsFailed (+0x4C4)','SetBoastAsCompleted':'306 SetBoastAsCompleted (+0x4C8)',
 'CancelUsingAbility':'398 CancelUsingAbility (+0x638)'}
files=[]; nr=[]; bounds=[]; ss=[]; moves=[]; rl=[]; labels=[]
for start,end,sym in rows:
    a=start; n=int(end,16)-int(a,16); s=open(f'{WK}/src2/{a[2:]}.cpp').read()
    F=re.search(r'void CHeroBoastsScript::(\w+)',s).group(1)
    _,store,litaddr,lit=ident[a]
    used=[v for k,v in SLOTS.items() if re.search(r'Game->%s\('%k,s)]
    flags=sorted(set(re.findall(r'MasterScriptData->(\w+)',s)))
    texts=re.findall(r'"(TEXT_[A-Z_]+)"',s)
    bid=re.search(r'= (\d+) \}',s).group(1)
    extra=' MsgPerformedAnyAggressiveSpecialAbility (CScriptThing slot 39, +0x9C)' if 'Aggressive' in s else (' MsgPerformedSpecialAbility (CScriptThing slot 37, +0x94)' if 'MsgPerformedSpecialAbility' in s else '')
    hdr=f'''// NScript::CHeroBoastsScript::{F}(CCharString) 0x{a.upper()}: the boast {bid} watch thread (missing-code kit {KN}; new manifest row)
// Identity (proven, two sources): Ego_r.pdb and FableWin.pdb `{sym}`;
//   CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores this address (0x{store.upper()}, the row's only reference) in the
//   CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds for boast {bid}, next to the thread-name literal "{lit}" 0x{litaddr.upper()}.
//   reloc_bindings.tsv already binds that symbol at 0x{a.upper()} from 0x00CE1C90 (no table change).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CCharString 0x0099EAE0{", CCharString(const char*, long) 0x0099EBF0" if texts else ""};
//   CGameScriptInterfaceBase (vtable 0x01260F0C) slots {"; ".join(used)}.{(chr(10)+"//   CScriptThing:"+extra) if extra else ""}
//   {("Literal" + ("s " if len(texts)>1 else " ") + ", ".join(texts)+".") if texts else ""}
// Layout: retail NScript headers (FABLE_RETAIL_NSCRIPT: CLevelScriptBase<CQ_SunnyvaleMasterData> = CScriptBase 0x40, Game +0x40,
//   MasterScriptData +0x44); the shared engine/CQ_SunnyvaleMasterData.h (Ego_r TPI 0x11e3a) gives {", ".join(flags) if flags else "no field this thread reads"}.
// Shape: the sibling boast threads' rotated watch loop (landed 0x00CE5050 BoastBreakSiegeNoAssistance); every report is guarded by
//   a fresh IsActiveThreadTerminating() and the by-value quest name is destroyed on each exit.
// Leaf: {sym}
'''
    hdr=hdr.replace('\n//   \n','\n')
    src=hdr+s
    base=f'NScriptCHeroBoastsScript_{F}_{a}'; D=f'{a[:2]}/{a[2:4]}'
    sp=f'rebuild/src/compiled/{D}/{base}.cpp'; tp=f'rebuild/tests/{D}/{base}_test.cpp'
    for p,txt,kind in [(sp,src,'new row source'),(tp,open(f'{WK}/tests/{a}_test.cpp').read(),'new row test')]:
        os.makedirs(os.path.dirname(f'{K}/stage/{p}'),exist_ok=True); open(f'{K}/stage/{p}','w',newline='\n').write(txt)
        files.append([p,hashlib.sha1(txt.encode()).hexdigest(),str(txt.count('\n')),f'{PEND}/stage/{p}',kind,''])
    b=rd(int(a,16),n).hex()
    nr.append([a,'NScript::CHeroBoastsScript',F,str(n),b,f'{D}/{base}.cpp',f'{D}/{base}_test.cpp',f'{a}_TEST PASS','','','add'])
    bounds.append([a,str(n),f'NScript::CHeroBoastsScript::{F}',f'{KN}: referenced only from ControlNewBoast 0x00CE1C90 (store at 0x{store.upper()}, thread name "{lit}"); manifest gap of the previous row; extent = ret 4 + int3 padding to the next start; Ego_r.pdb / FableWin.pdb {sym}'])
    ss.append([a,sym,'RELOCATION_MATCH',sym]); moves.append([a,'-','agree_pdb']); rl.append(a)
    labels.append([a,f'NScript::CHeroBoastsScript::{F}',f'{KN}; Ego_r.pdb + FableWin.pdb {sym}; ControlNewBoast thread-name literal 0x{litaddr.upper()}'])
w=lambda f,hdr,L,mode='a': open(f'{K}/{f}',mode).write(((hdr+'\n') if hdr else '')+''.join('\t'.join(r)+'\n' for r in L))
w('FILES.tsv','staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1',files,'w')
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest',nr,'w')
w('BOUNDS.tsv',None,bounds); w('SELF_SYMBOLS.tsv',None,ss,'w'); w('LABELS.tsv',None,labels)
open(f'{K}/ROWS.txt','w').write('\n'.join(rl)+'\n'); shutil.copy(f'{K}/ROWS.txt',f'{K}/rows.txt')
print('built',K,len(rl))
