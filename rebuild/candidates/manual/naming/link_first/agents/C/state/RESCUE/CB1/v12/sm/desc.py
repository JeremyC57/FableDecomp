"""desc.py: DESCRIPTIVE.tsv and spec lines of C_SOUNDMGR_1 (the six CBBB rows keep the lines they brought from C_PKTABLES_1)"""
import os
L=os.environ['L']; K=L+'/k/C_SOUNDMGR_1'; H=os.environ['S']+'/wt_coord/rebuild/oracles/descriptive_names.tsv'
DN={q[0].replace('0x','').lower():q[1] for q in (l.rstrip('\n').split('\t') for l in open(H,encoding='utf-8')) if len(q)>1}
O={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(K+'/HAND.tsv')) if q[0]==q[3]}
M='CSoundManagerLH'; T='slot %d of the class table 0x0129D2C4; '; A='name and types of the slot from the Fable Anniversary Xbox 360 PDB (public symbol of CASoundManager / CSoundManagerUN), the slots aligned as in engine/CASoundManager.h; RTTI .?AVCSoundManagerLH@@'
an='one-source:anniv360-publics'; ty='best-evidence:pdb-type-record+vtable-slot'
R={'00a3e330':(M,'SetHeadroomBits',53),'00a3e350':(M,'SetOutputConfigurationToHeadphones',7),'00a3e380':(M,'IsOutputConfigurationSetToHeadphones',8),'00a3e3c0':(M,'FreezeAtmosMaps',50),'00a3e480':(M,'GetMusicOffset',49),'00a3e4b0':(M,'PlayMusic',17),'00a3e800':(M,'ExtractMetaData',51),'00a3eb60':(M,'DestroyPEmitter',5),'00a3ebf0':(M,'StopSound',14),'00a3ec30':(M,'IsSoundPlaying',15),'00a3ec90':(M,'GetNoFreeEmitters',10),'00a3ecb0':(M,'Create3DEmitter',4)}
X={a:(c,f,an,T%s+A) for a,(c,f,s) in R.items()}
X['00a3e800']=(M,'ExtractMetaData','style',T%51+'hands a file name and a CBinaryFileDataWriter to the audio system, whose message is "There was a problem serialising the extracted meta data."; no PDB or RTTI name found')
F='%s is slot %d of LHA::CFile in the type records of Ego_r.pdb and FableWin.pdb; slot %d of the class table 0x0129F094, RTTI .?AVCLHFile@@ : LHA::CFile; the class itself is in no PDB'
for a,f,s in(('00add160','GetLength',0),('00add240','BlockRead',1),('00add190','GetBlockSize',2),('00add330','DeleteMe',3)): X[a]=('CLHFile',f,ty,F%(f,s,s))
X['00add1f0']=('CLHFile','~CLHFile','best-evidence:rtti+vtable-slot','virtual destructor: the deleting destructor 0x00ADD5F0 stands in slot 4 of the class table 0x0129F094 (RTTI .?AVCLHFile@@ : LHA::CFile), as ~CFile does in both PDBs')
G='CreateFileObject is the one virtual function of LHA::CFileManager in the type records of Ego_r.pdb and FableWin.pdb; '
X['00aab7d0']=('CLHFileManager','CreateFileObject',ty,G+'slot 0 of the class table 0x0129D2B4, RTTI .?AVCLHFileManager@@ : LHA::CFileManager')
X['00aab7a0']=('CLHFileManager','CreateFileObject','style',G+'slot 1 of the class table 0x0129D2B4 is the class\'s own function of the same body for a narrow file name; no source names it, so it is spelled as the overload of slot 0')
E='slot %d of the class table 0x0129E76C (RTTI .?AVCSoundReceiverLH@@ : CASoundReceiver); no PDB of the game lists the class; '
X['00aacf90']=('CSoundReceiverLH','MovePos',an,E%2+'public symbol of the class CSoundReceiverUN in the Fable Anniversary Xbox 360 PDB')
X['00aad060']=('CSoundReceiverLH','SetPos','style',E%1+'sets the position; named as in the neighbour class CASoundEmitter')
X['00aad090']=('CSoundReceiverLH','SetOrientation','style',E%3+'takes the forward and the up vector (CWorld::RenderUpdate 0x0049E080)')
X['00aacfa0']=('CSoundReceiverLH','GetPos','style',E%4+'returns the position; named as in the neighbour class CASoundEmitter')
X['00aad020']=('CSoundReceiverLH','CSoundReceiverLH','best-evidence:rtti+ctor-shape','constructor of the class of table 0x0129E76C (RTTI); its one argument is the CSoundManagerLH that builds it (0x00A3EF00 passes this) and is kept at +0x28')
X['00aac580']=('CSoundEmitterLH','CSoundEmitterLH','best-evidence:rtti+ctor-shape','constructor of the class of table 0x0129E6EC (RTTI); arguments are the manager and the position, as Create3DEmitter 0x00A3ECB0 passes them')
de=[l for l in open(K+'/DESCRIPTIVE.tsv').read().splitlines() if l.split('\t')[1][:5]=='00a3f' and l.split('\t')[1]<'00a3ff'] ; sp=[l for l in open(K+'.spec.tsv').read().splitlines() if l[:5]=='00a3f']
for a,(c,f,b,n) in sorted(X.items()):
    o,s=O[a]; assert o!=s,a; assert f in s or f[0]=='~' or c==f,(a,f,s)
    de.append('\t'.join(('replace' if a in DN else 'add',a,s,b,n+('; was:'+DN[a] if a in DN else '')))); sp.append('\t'.join((a,c,f,n[:230]+'; the compiled name of the row is '+s)))
for a,c,f,n in(('00c087c0','LHA::CInitialiseMusicOptions','SetGainSendFader','function of the class in the type records of Ego_r.pdb and FableWin.pdb'),('00c08800','LHA::CInitialiseMusicOptions','CInitialiseMusicOptions','class of 28 bytes in the type records of Ego_r.pdb and FableWin.pdb; the constructor sets its defaults'),('00aab9a0','CASoundEmitter',"`scalar deleting destructor'",'slot 0 of the class table 0x0129E684 (RTTI .?AVCASoundEmitter@@)'),('00aacf70','CASoundReceiver',"`scalar deleting destructor'",'slot 0 of the class table 0x0129E754 (RTTI .?AVCASoundReceiver@@)'),('00aad0d0','CSoundReceiverLH',"`scalar deleting destructor'",'slot 0 of the class table 0x0129E76C (RTTI .?AVCSoundReceiverLH@@)'),('00add0e0','LHA::CFile',"`scalar deleting destructor'",'slot 4 of the class table 0x0129F06C (RTTI .?AVCFile@LHA@@)'),('00a3ff60','std::_List_base<CASoundEmitter*>','~_List_base','list of the 3-D emitters of CSoundManagerLH (+0x4C); element type as in Create3DEmitter and DestroyPEmitter'),('00a40bd0','std::vector<std::pair<std::pair<CCharString,CCharString>,CSoundAtmosChannelLH*> >','~vector','the table of atmos channels of CSoundManagerLH (+0x54)')):
    sp.append('\t'.join((a,c,f,n+'; the compiled name of the row is '+O[a][1])))
open(K+'/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+'\n'.join(sorted(de,key=lambda l:l.split('\t')[1]))+'\n'); open(K+'.spec.tsv','w').write('\n'.join(sorted(sp))+'\n')
print(len(de),'desc',len(sp),'spec; changed selfs without spec:',[a for a,(o,s) in O.items() if o!=s and a not in {l[:8] for l in sp}])
