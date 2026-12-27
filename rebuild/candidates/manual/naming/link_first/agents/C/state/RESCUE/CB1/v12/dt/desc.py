import os
L=os.environ['L']; I='LHA::CDriver (class record 0x62d64 of Ego_r.pdb and 0x70c90 of FableWin.pdb: five virtual functions in this order)'
import re
def rec():
    pass
N={}
for a,s,n,c,f,u in (('00c1e280','?CalculateNumBytesToHold16BitData@CDriver@@UAEHXZ',0,'CDriver','CalculateNumBytesToHold16BitData','returns the size as 16-bit PCM plus the bytes of whole disc blocks'),
('00c1e300','?SyncLoad16BitData@CDriver@@UAEHPAXAAI1@Z',1,'CDriver','SyncLoad16BitData','reads the data into the buffer, unwraps and decodes it, and gives back offset and size'),
('00c1e4d0','?GetNumChannels@CDriver@@UAEHXZ',2,'CDriver','GetNumChannels','returns the channel word of the format'),
('00c1e570','?GetSampleRate@CDriver@@UAEHXZ',3,'CDriver','GetSampleRate','returns the sample rate of the format'),
('00c1e500','?GetApproxDurationInSecs@CDriver@@UAEMXZ',4,'CDriver','GetApproxDurationInSecs','calls CAudioFormat::GetApproxDurationInSecs 0x00C2D9A0')):
    N[a]=('add',s,'best-evidence:pdb-type-record+vtable-slot','slot %d of the class table 0x012B33F0, which implements the interface %s; %s; the name of the function is the interface\'s, the class has no PDB record and keeps its landed name'%(n,I,u),c,f)
N['00c2d920']=('add','?GetPCMBufferSize@CAudioFormat@@QAEKXZ','style','libpk, no PDB or RTTI for the class; member of the 20-byte format record CAudioFormat like its two callees 0x00C2D800 and 0x00C2D820; returns the size of the data as 16-bit PCM at 44.1 kHz, which the callers 0x00C1E300 and 0x00C26090 allocate as the decode buffer','CAudioFormat','GetPCMBufferSize')
N['00c31230']=('replace','?OnRecord@CWaveDataReader@@UAEXPAVCLoadLog@@PBX@Z','style','libpk, no PDB or RTTI for the class; only slot of the class table 0x012B4D3C, which 0x00C30F60 stores for the "LHAudioWaveData" reader; copies one record into the wave map; parameter types as in 0x00C30F60 and the sister 0x00C313C0; was:?OnRecord@CWaveDataReader@@UAEXPAXPBUSWaveDataRecord@@@Z','CWaveDataReader','OnRecord')
open(L+'/k/C_DRIVERTAB_1/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join('%s\t%s\t%s\t%s\t%s\n'%(v[0],a,v[1],v[2],v[3]) for a,v in sorted(N.items())))
open(L+'/k/C_DRIVERTAB_1.spec.tsv','w').write(''.join('%s\t%s\t%s\t%s; the compiled name of the row is %s\n'%(a,v[4],v[5],v[3].split('; was:')[0],v[1]) for a,v in sorted(N.items())))
