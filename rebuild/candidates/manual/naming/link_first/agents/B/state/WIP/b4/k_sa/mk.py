import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
own={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(B+'k_sa/own.tsv')}
R={'00c6ac50':('CSalBaseReverb','~CSalBaseReverb'),'00c6ac10':('CSalReverb','IsSoftware'),'00c540e0':('CSalReverb','AddSwInput'),'00c71710':('CSalOpenALReverb','CSalOpenALReverb'),
'00c71730':('CSalOpenALReverb','Create'),'00c71740':('CSalOpenALReverb','Process'),'00c71750':('CSalOpenALReverb','GetFrame'),'00c71820':('CSalOpenALReverb','Release'),
'00c71cd0':('CSalOpenALReverb','`scalar deleting destructor\''),'00c71cf0':('CSalOpenALReverb','~CSalOpenALReverb'),
'00c6ad70':('CSalBaseReverb','CSalBaseReverb'),'00c6ad90':('CSalBaseReverb','`scalar deleting destructor\''),'00c6abf0':('CSalReverb','Create'),'00c6ac00':('CSalReverb','Release'),'00c540f0':('CSalBaseReverb','GetFrame')}
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('\n    }',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={}
for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t'); man[q[0]]=q
D={}
for l in open(B+'../sr/sheets/SALREVERB/tables.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0].endswith('descriptive_names.tsv'): x=[y.strip() for y in q[2].split(' | ')]; D[x[0]]=x
G='one-source:gamecoda-sdk'; L='GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj'
for a,x,t in (('00c6ad70','??0CSalBaseReverb@@QAE@XZ',''),('00c6ad90','??_GCSalBaseReverb@@UAEPAXI@Z',', slot 0 of 0x012B95C4'),('00c6abf0','?Create@CSalReverb@@UAEHPAVCSalPlatform@@@Z',', slot 1 of 0x012B95A8, 0x012B95C4'),
 ('00c540f0','?GetFrame@CSalBaseReverb@@UAEXPAF@Z',', slot 7 of 0x012B95C4, 0x012B89C8')): D[a]=[a,x,G,L+' defines this symbol'+t+'; no PDB name']
D['00c6ac00']=['00c6ac00','?Release@CSalReverb@@UAEXXZ','slot-position (SDK 2.10 class)',"name of the derived class's override in the same slot (slot 2 of 0x012B95C4 against slot 2 of 0x012B89C8, 0x00C54170); the SDK has no body for the base class; no PDB name"]
have={l.split('\t')[0] for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='utf-8')}
ce=[];mr=[];la=[];de=[]
for a,(m,n) in R.items():
    if fld(a,'Module')!=m: ce.append((a,'Module',fld(a,'Module'),m))
    if (man[a][1],man[a][2])!=(n,m): mr.append((a,m,n,man[a][1],man[a][2]))
    x=D[a]; assert x[1]==own[a],(a,x[1],own[a]); la.append((a,m+'::'+n,x[3])); de.append(('replace' if a in have else 'add',a,own[a],x[2],x[3]))
def w(f,h,L): open(B+'k_sa/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la); w('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote',de)
print(len(ce),len(mr),len(la),len(de),[x[0] for x in de])
