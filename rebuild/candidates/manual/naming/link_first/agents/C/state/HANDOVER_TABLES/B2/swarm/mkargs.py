# mkargs.py: args of the one workflow with every kit that is left, in the order of PLAN_FINAL.tsv (notes: plan, landings to wait for, joined kits, hints)
import json,csv
S='SCRATCH/'; done={'C_GETSUBDEF_1','C_GETSUBDEF_2','C_GETSUBDEF_3','C_WSCRIPT_2','C_NSTL_1','C_NSOUND_1','C_NMIX_1','C_NTEXT_8','C_WCURE_16','C_WSCRIPT_1','C_WSCRIPT_2','C_NSTL_1','C_NSOUND_2'}
landed={'C_GETSUBDEF_3','C_WSCRIPT_2','C_NSTL_1','C_ONEFILE_2','C_GETSUBDEF_1','C_GETSUBDEF_2','C_NSOUND_1','C_NMIX_1'}
X={'C_NSOUND_3':'State in STATE_KITS_D4.md, folder lanes/CD2/n3; seven header texts read by the coordinator, answers and conditions in swarm/yes/C_NSOUND_3.txt; the final diff of CSoundSystemOwner.h goes to main again.',
'C_NCURE_17':'Row 006aebf0: CRegionDef +0x70 is PreventHeroWeaponUse. 00626110 00626750 have left the kit. 0053e880 is in it. Start from the landed texts of C_GETSUBDEF_1 and _3.',
'C_NCURE_21':'Better texts of 005bf414 and 005c30d3: lanes/CD2/lt/w/bf414.cpp, lt/v/w_a.cpp.','C_WSCRIPT_3':'005bf4ed whole on the shared headers: lanes/CD2/lt/w/t4ed.cpp.',
'C_NMIX_11':'007bed30 is NThingShot::CTCShotDefinitionBase::SetKnockDown (proof in the README of C_GETSUBDEF_3); its home is renamed here.',
'C_NTEXT_7':'0041e6d3 calls 005f4519 with a wrong spelling, right is ?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKJPAVCComponent@NUISystem@@0@Z.',
'C_NMIX_24':'0085b0d0: CThingSearchTools::GetAllThings<CThing, vector<CThing*>, (unnamed namespace)::CThingFilter_IsValidCombatSpline>, const member.',
'C_NHARD_18':'004406a0 is the destructor of std::list<CIntelligentPointer<CThing const>>, 0076d900 is ??_GCTCEnemy.','C_NCURE_7':'006b1a20 006b1d30 007f53b0 have left. Three rows of C_WSCRIPT_2 wait for this kit (BACK.tsv: 005808a0 00580d21).',
'C_NCURE_6':'005c3180 has left. 005ede7f of C_NTEXT_8 waits for this kit (text in lanes/CD2/t8/later).','C_NCURE_20':'00b3c5d0 has left (C_ONEFILE_3).','C_NMIX_17':'The 15 rows of C_NMIX_1 (00c55270 and its thin rows) have left. 00c52e40 is CSalCpuInfo::Initialize.',
'C_WSCRIPT_5':'Built only after C_NR407_1 has landed (it takes 007df770; this kit edits another line of the same file).',
'C_NHEAD_3':'Starts from the landed CSalPlatform.h.','C_WCURE_4':'0058301a goes with C_NTEXT_8; take in 0052bd10 0052c630 (texts lanes/CD2/t8/later).','C_NTEXT_1':'00496fd0 goes with C_NTEXT_8.'}
P=[r for r in csv.DictReader(open(S+'swarm/PLAN_FINAL.tsv'),delimiter='\t')]; J=set(); K=[]
def add(kit,lane,note): K.append({'kit':kit,'lane':lane,'note':note+' Look into cr/tmp1/ord/BACK.tsv for every line with this kit or its rows, and into swarm/yes/%s.txt.'%kit.split('+')[0]})
add('C_GETSUBDEF_4',3,'New small kit of five rows, not in the order: 0057ff92 (GetSubDef<CAppearanceModifierDef>), 005935c4 (GetSubDef<CHeroSuitDef>), 006ae320 (GetSubDef<CGoldDef>): homes that are still strong and become pick-any (HOME_CHANGE.tsv, template, no MAY line); 005850fd and 00646dbd hold equal but strong copies of 0057ff92 and 0042b040. Form: landed 0042b1a6 of C_GETSUBDEF_3. The coordinator wants for 005850fd and 00646dbd by bytes and callers which function really stands at each address. Run the 6b trial also with the prepared texts of the waiting kits C_NCURE_17, C_NENGINE_1, C_NENGINE_2, C_NHARD_17.')
for r in P:
    k=r['kit']; j=r['joined_with']
    if k in done or k in J: continue
    kits=[k]+([x.strip() for x in j.replace('+',' ').split()] if j!='-' else []); J|=set(kits)
    w=[x.strip() for x in r['must_land_before_build'].split(',') if x.strip() not in('-','')]; w=[x for x in w if x not in landed]
    n='%s rows. %s'%(r['rows'],(r['note'] if r['note']!='-' else '').replace('nameonly.py first: every row that is not name-only needs its own test','Tests by the rule "Added 21:55" of RULES.md: copiesonly.py first, COPIES_ONLY rows keep their old test, every TEST_NEEDED row gets its own.'))
    if len(kits)>1: n+=' JOINED: %s are made as one kit under the name %s; its README names the parts; a part with an open question is taken out again.'%(' + '.join(kits),k)
    if w: n+=' Must land before the build: %s: if they have not (git log in /home/user/FableDecomp), do all but the build and answer waits_for_landing.'%', '.join(w)
    n+=' '+' '.join(X[x] for x in kits if x in X); add(k,int(r['lane']),n)
json.dump({'agents':4,'kits':K},open(S+'swarm/args_all.json','w'),indent=1); print(len(K),'kits',sum(len(x['note']) for x in K)); print('\n'.join('%d %s: %s'%(x['lane'],x['kit'],x['note'][:170]) for x in K))
