import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(B+'k_rp/own.tsv')}
VV='std::vector<std::vector<std::pair<long,long> > >'; VM='std::vector<std::map<unsigned long,NUISystem::CUIState> >'; CP='CCountedPointer<CTCLightningNode::CLightningBranch>'
S='STLport 4.6 instantiation from the shared header'
R={'004da6f7':(CP,'~CCountedPointer','FableWin.pdb 0x01C3FE14'),'004d799a':(CP,'ReleaseData','FableWin.pdb 0x01C43B66'),'005bc080':(VV,'~vector',S+'; bound by 0x005B76D1 and 0x005B8743'),'005bc0a3':(VV,'_M_clear',S+'; only caller _M_insert_overflow 0x005BC0FB'),
'00440bd0':('std','__destroy_aux',S+'; element pair<C3DVector,CCharString>'),'0053cc6a':('std','__destroy_aux',S+'; element map<unsigned long,NUISystem::CUIState>'),'0053cda0':(VM,'_M_clear',S+'; only caller _M_insert_overflow 0x0053CEF6'),'005b26e9':('std','__destroy_aux',S+'; element CDefPointer<const CThingBaseDef>'),
'00c6ac10':('CSalReverb','IsSoftware',''),'00c540e0':('CSalReverb','AddSwInput',''),'00c71740':('CSalOpenALReverb','Process',''),'00c6ac00':('CSalReverb','Release',''),'00c540f0':('CSalBaseReverb','GetFrame','')}
G='one-source:gamecoda-sdk'; L='GameCODA SDK 2.10 CODAApi.lib '
D={'00c6ac10':('?IsSoftware@CSalReverb@@UBE_NXZ',G,L+'SalBaseReverb.obj defines this symbol, same body, slot 3 of 0x012B95A8, 0x012B95C4, 0x012BEDF4; no PDB name'),
'00c540e0':('?AddSwInput@CSalReverb@@UAEXPBH@Z',G,L+'SalBaseReverb.obj defines this symbol, same body, slot 4 of 0x012B95A8, 0x012B95C4, 0x012B89C8, 0x012BEDF4; no PDB name'),
'00c71740':('?Process@CSalOpenALReverb@@UAEXXZ',G,L+'SalOpenALReverb.obj defines this symbol, same body, slot 6 of 0x012BEDF4; no PDB name'),
'00c6ac00':('?Release@CSalReverb@@UAEXXZ','slot-position (SDK 2.10 class)',"name of the derived class's override in the same slot (slot 2 of 0x012B95C4 against slot 2 of 0x012B89C8, 0x00C54170); the SDK has no body for the base class; no PDB name"),
'00c540f0':('?GetFrame@CSalBaseReverb@@UAEXPAF@Z',G,L+'SalBaseReverb.obj defines this symbol, slot 7 of 0x012B95C4, 0x012B89C8; no PDB name')}
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('\n    }',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace')}; have={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='utf-8')}
ce=[];mr=[];la=[];de=[]
for a,(m,n,ev) in sorted(R.items()):
    if a in D:
        s,b,ev=D[a]; assert s==own[a][1],(a,s,own[a]); old=a in have; de.append(('replace' if old else 'add',a,s,b,ev+('; was:'+have[a][1] if old else '')))
    if a!='005bc080' and fld(a,'Module')!=m: ce.append((a,'Module',fld(a,'Module'),m))
    if a!='005bc080' and (man[a][1],man[a][2])!=(n,m): mr.append((a,m,n,man[a][1],man[a][2])); la.append((a,m+'::'+n,ev))
def w(f,h,L): open(B+'k_rp/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la); w('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote',de)
print(len(ce),len(mr),len(la),len(de))
