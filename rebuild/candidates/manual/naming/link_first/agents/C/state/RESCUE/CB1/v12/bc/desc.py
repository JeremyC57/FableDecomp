import os,re,subprocess
L=os.environ['L']; O=L+'/pm/bk_bcold/'; P='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d; '
rd={}
for l in subprocess.run(['git','-C',os.environ['W'],'show','origin/FullDecomp-C:rebuild/oracles/descriptive_names.tsv'],capture_output=True).stdout.decode().split('\n'):
    p=l.split('\t')
    if len(p)>1: rd[p[0].replace('0x','').lower()]=p[1]
D={}
for l in open(L+'/k/C_SYSTEM_LIST_1/DESCRIPTIVE.tsv').read().split('\n')[1:]:   # part 2, the list of the banks
    p=l.split('\t')
    if len(p)==5: D[p[1]]=p
LIST=set(D)
for l in open(O+'C_BANK_CLASS_1/DESCRIPTIVE.tsv').read().split('\n')[1:]:
    p=l.split('\t')
    if len(p)==5 and p[1] not in LIST: D[p[1]]=p
N='??0CBankProcessor@@QAE@PAUCBankData@@PAVCStreamSoundBank@@PAVCLoadLog@@@Z'; D['00c2e0c0'][2]=N
X={'00c09860':('??_GPKSerialiseCWriter@@UAEPAXI@Z','PKSerialiseCWriter',"`scalar deleting destructor'",'slot 0 of the class table 0x012B1AA0, the interface of the writer that PKSerialiseCParser keeps (0x00C31990); calls the destructor and frees the object when bit 0 is set'),
'00c17260':('?LoadBank@@YGXPAVCLoadLog@@PAXPAVPKSerialiseCWriter@@@Z','global','LoadBank','file-local function of 0x00C172F0: reads the bank data of the open file into the log and writes them to the writer'),
'00c172f0':('?ExtractBankMetaData@@YI_NPAVPKCFileManager@@PBGIPAVPKSerialiseCWriter@@@Z','global','ExtractBankMetaData','the only caller is CSoundSystem::ExtractMetaData 0x00C09110, whose name is that of LHA::CSystem; opens the bank file, reads its data and writes them to the writer; sister of OpenBankFile 0x00C17640'),
'00c17820':('?SerialiseBankMetaData@@YI_NPAUCBankData@@PAVPKSerialiseCWriter@@@Z','global','SerialiseBankMetaData','the only caller 0x00C17260 reports "There was a problem serialising the extracted meta data." when it returns false; makes a parser from the writer and calls CBankData::Transfer 0x00C2EE80'),
'00c31990':('??0PKSerialiseCParser@@QAE@PAVPKSerialiseCWriter@@@Z','PKSerialiseCParser','PKSerialiseCParser','constructor for writing: no reader, keeps the writer that ValidateWriter 0x00C31A70 returns; the only caller 0x00C17820 hands the parser to CBankData::Transfer 0x00C2EE80')}
for a,(s,c,f,n) in X.items(): D[a]=['add',a,s,'style',P+n]
o=['action\taddress\tsymbol\tbasis\tnote']
for a in sorted(D):
    p=D[a]; p[4]=p[4].replace(' (NE4 2026-12-23)','').replace('CScriptHost::PurgeUnreferencedOwners','CStreamSoundBank::DeleteUnreferencedSamples')
    p[0]='replace' if a in rd else 'add'
    if a in rd and rd[a]!=p[2]: p[4]=re.sub(r'; was:\S+','',p[4]).rstrip('; ')+'; was:'+rd[a]
    o.append('\t'.join(p))
open(L+'/k/C_BANK_CLASS_1/DESCRIPTIVE.tsv','w').write('\n'.join(o)+'\n')
S={}
for l in open(L+'/k/C_SYSTEM_LIST_1.spec.tsv').read().split('\n'):
    if l and l[:8] in LIST: S.setdefault(l[:8],[]).append(l)
for l in open(O+'C_BANK_CLASS_1.spec.tsv').read().split('\n'):
    if l and l.split('\t')[0] not in LIST: S.setdefault(l.split('\t')[0],[]).append(l)
S.pop('00c2e0c0',None); S['00c2e0c0']=['00c2e0c0\tCBankProcessor\tCBankProcessor\tdescriptive (libpk, no PDB or RTTI): constructor from the bank data, the sound bank (CStreamSoundBank, class table 0x012B25A8) and the load log; the compiled name of the row is '+N]
for a,(s,c,f,n) in X.items(): S[a]=['%s\t%s\t%s\tdescriptive (libpk, no PDB or RTTI): %s; the compiled name of the row is %s'%(a,c,f,n,s)]
al=set(open(L+'/v12/bc/all.lst').read().split()); print('spec rows not in the kit',[a for a in S if a not in al])
open(L+'/k/C_BANK_CLASS_1.spec.tsv','w').write('\n'.join(x for a in sorted(S) for x in S[a])+'\n'); open(L+'/k/C_BANK_CLASS_1.spec.tsv','a').write(''.join('%s\t=flags\t-\t/O2 /Oy /W3 /EHsc\n'%a for a in ('00c0ffa0','00c1e230','00c0e580','00c0e590','00c1d8b0'))); print('descriptive',len(o)-1,'spec',len(S))
open(L+'/k/C_BANK_CLASS_1.spec.tsv','a').write(''.join('%s\t=flags\t/O2 /Oy /W3 /EHsc\t/O2 /Oy /W3 /EHsc /GS\n'%a for a in '00c16ce0 00c16d90 00c16f00 00c17400 01211dac 01211dc1 01211de8 01211df3 01211dfe 01211e45'.split()))   # E17GS: the flags of the file they include
