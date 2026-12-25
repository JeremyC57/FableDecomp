# autospec.py KIT: write k/KIT.spec.tsv (address module name evidence) from the self changes: std templates by their function name, members from the table M
from lib import *
k=sys.argv[1]
CB='CCountedPointer<CEntityScriptBindingBase>'
M={'009a0550':('CBasicString<char>','CBasicString<char>'),'009a07a0':('CCharStringData','CCharStringData'),'009a07f0':('CCharStringData','CCharStringData'),
'004a8fb0':('CAtmosCopyInfo','~CAtmosCopyInfo'),'004af240':('CQuestManager::CQuestCard','~CQuestCard'),'004b65c0':('NQuestManager::CRuntimeQuestPersistence::CPersistInfo','~CPersistInfo'),
'004fad50':('CThingAICreatureInit','~CThingAICreatureInit'),'00525df0':('CThingTypeInit','~CThingTypeInit'),'00754b90':('CEnginePrimitiveAttachmentInfo','~CEnginePrimitiveAttachmentInfo'),
'00564890':('CTCHeroOnlineScoreboard::CClanMember','~CClanMember'),'006f8fc0':('CSymbolMap::CSymbolInfo','~CSymbolInfo'),'00cb6000':('std::pair<CCharString,CScriptInfo>','~pair'),
'006951a0':('std::pair<const long,CCharString>','pair'),'009cb910':('CBankCreatorException','CBankCreatorException'),'00cbc940':('std::vector<std::pair<CCharString,'+CB+' > >','_M_insert_overflow')}
S={}
for l in open(L+'/k/%s/KIT.tsv'%k).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>6 and q[3]=='self': S[q[0]]=q[5]
out=[]
for a,s in sorted(S.items()):
    ev='the compiled name of the row is '+s
    if a in M: mod,nm=M[a]
    elif s.startswith('??$?'): print('BY HAND',a,s); continue
    elif s.startswith('??$'): nm=re.match(r'\?\?\$(\w+)@',s)[1]; mod='std'; assert '@std@@' in s
    elif s.startswith('_$E') or re.match(r'\?(\w+)@',s): continue   # member with its landed module and name, or an initializer thunk
    else: print('BY HAND',a,s); continue
    out.append('\t'.join((a,mod,nm,ev)))
open(L+'/k/%s.spec.tsv'%k,'w').write('\n'.join(out)+'\n' if out else ''); print(k,len(out),'of',len(S))
