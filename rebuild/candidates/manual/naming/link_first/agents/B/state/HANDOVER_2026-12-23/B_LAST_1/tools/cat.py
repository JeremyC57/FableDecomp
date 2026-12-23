"""CATALOG_EDITS, MANIFEST_RELABEL, LABELS, DESCRIPTIVE of k_last"""
import re
B='LANEROOT/p9_b4/'; W=B+'w2/'; cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('}',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace')}
F={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(B+'k10/flags.tsv')}; ce=[];mr=[];la=[]
N={'00c5c130': ('_global', 'sal_levelToGain', 'GameCODA SDK 2.10, CODAApi.lib SalSw2DVoice.obj (one source; no PDB covers libpk)'), '00bd91c0': ('CEngineInternalPrimitiveAnimatedMesh::CCache', 'CCache', 'FableWin.pdb ??0CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ (one PDB)'), '00bd9200': ('CEngineInternalPrimitiveAnimatedMesh::CCache', '~CCache', 'FableWin.pdb ??1CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ (one PDB)'), '0090ba50': ('LHNetworkLib::DatagrammPacket', "`scalar deleting destructor'", 'FableWin.pdb LServerSocket.obj ??_GDatagrammPacket@LHNetworkLib@@QAEPAXI@Z (one PDB; placed)'), '0090ba20': ('LHNetworkLib::DatagrammPacket', '~DatagrammPacket', 'FableWin.pdb LServerSocket.obj ??1DatagrammPacket@LHNetworkLib@@QAE@XZ (one PDB; placed)'), '006d41f0': ('CPersistTraits<std::pair<CCharString, long> >', 'TransferIn', 'Ego_r.pdb + FableWin.pdb; self symbol of the row'), '00b6bab0': ('std', '__uninitialized_copy<CVertexShader *, CVertexShader *>', 'STLport instance; the name the landed callers 00b6c120 and 00b6c5d0 bind')}
for a in open(B+'k_last/rows.txt').read().split():
    if a in N:
        mod,n,ev=N[a]
        if fld(a,'Module')!=mod: ce.append((a,'Module',fld(a,'Module'),mod))
        if (man[a][1],man[a][2])!=(n,mod): mr.append((a,mod,n,man[a][1],man[a][2])); la.append((a,mod+'::'+n,ev))
    of=fld(a,'CompilerFlags'); nf=F.get(a) or (of if of!='-' else '/O2 /Oy /W3')
    if (of if of!='-' else '/O2 /Oy /W3')!=nf: ce.append((a,'CompilerFlags',of,nf))
def w(f,h,X): open(B+'k_last/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in X)); print(f,len(X))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la)
