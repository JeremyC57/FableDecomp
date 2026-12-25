import os,re,subprocess
L=os.environ['L']; D=L+'/v12/u3/'
R=open(D+'all.lst').read().split()
cls={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(D+'rows.tsv') if '\t' in l}
for l in open(D+'rows.tsv'):
    q=l.split('\t')
    if len(q)>2 and q[1] in('-','x'):
        c=re.sub('^(NUISystem|NPlayerGui)','',q[2].rsplit('/',1)[1].split('_')[0]); c=re.sub('^CDrawQuestInfo(?=CQ)','',c); cls[q[0]]=c
cls.update({'00542330':'CIconText','00543b30':'CIconText'})
miss=[a for a in R if a not in cls]
if miss: print('no class',miss)
H=lambda a:'0x'+a.upper()
order=list(dict.fromkeys(cls.get(a,'?') for a in R))
out=subprocess.run(['python3',L+'/v12/ui/tabsum.py',D+'tabs2.txt',L+'/k/C_UITABLES_3/HAND.tsv','md'],capture_output=True,text=True).stdout
T='| Class | Table | Rows | Slots before | Wrong before | Slots now | Wrong now |\n|---|---|---|---|---|---|---|\n'+'\n'.join(l for l in out.split('\n') if l.startswith('|'))+'\n'
n=len({l.split('|')[1].strip() for l in out.split('\n') if l.startswith('|')}-{'CEnginePrimitiveHandle'})
why={'fable_ime.h':('FABLE_RETAIL_CIME_EDITBOX','three methods of CIME (Enable, SetEditBoxRegion, SetEditBox)'),
'CFrontEndManager.h':('FABLE_RETAIL_CFRONTENDMANAGER_ACTION','two declared methods'),
'CMovie.h':('FABLE_RETAIL_CMOVIE_FREETEXTURES','FreeTextures, which Fable.exe expands in the destructor, and two static members'),
'CUserProfileManager.h':('FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEACTIONS','two declared methods'),
'NPlayerGui_CDrawBettingHUD.h':('FABLE_RETAIL_CDRAWBETTINGHUD_CTOR','the constructor, declared'),
'NPlayerGui_CDrawLetterBoxBlackBars.h':('FABLE_RETAIL_DRAW_LETTERBOX_CTOR','the constructor, declared'),
'NPlayerGui_CDrawProjectileTargetingCentre.h':('FABLE_RETAIL_DRAWPROJECTILECENTRE_CTOR','the constructor, declared'),
'NPlayerGui_CDrawQuestInfo.h':('FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR and _TIMER_CTOR','two constructors of the inner classes, declared'),
'NUISystem_CEditBox.h':('FABLE_RETAIL_CEDITBOX_ISANEDITBOXACTIVE','the static member IsAnEditBoxActive'),
'NUISystem_CList.h':('FABLE_RETAIL_CLISTSTATE_STRUCT','CListState as a struct, as in the PDBs'),
'NUISystem_CMouseCursor.h':('FABLE_RETAIL_CMOUSECURSOR_GPOSITION','the static member GPosition'),
'NUISystem_CNavButton.h':('FABLE_RETAIL_CNAVBUTTON_COPY_CTOR','the copy constructor, declared'),
'NUISystem_CRedefinerList.h':('FABLE_RETAIL_CREDEFINERLIST_OVERRIDES','the four slots in which its table differs from CScrollableList\'s')}
hd='\n'.join('  - %s: `%s`, %s'%(('' if k=='fable_ime.h' else 'engine/')+k,a,b) for k,(a,b) in why.items())
s=open(D+'readme3.tpl').read().replace('12 shared headers get one switch each','%d shared headers get a switch each'%len(why)).replace('12 shared headers get an opt-in','%d shared headers get an opt-in'%len(why))
s=s.replace('@@TAB@@',T).replace('@@HDRS@@',hd).replace('@@NCLS@@',str(n)).replace('@@ROWS@@','\n'.join('- %s: %s'%(c,' '.join(H(a) for a in R if cls.get(a,'?')==c)) for c in order))
open(L+'/k/C_UITABLES_3.README.md','w').write(s); print(len(s),n,re.findall(r'@@[A-Z]+@@',s))
