import os
T=os.environ['L']+'/v12/sal/inc/engine/'
def rw(f,o,n):
    b=open(T+f,'rb').read(); cr=b'\r\n' in b; s=b.decode('latin1').replace('\r\n','\n'); assert s.count(o)==1,(f,o); s=s.replace(o,n)
    open(T+f,'wb').write((s.replace('\n','\r\n') if cr else s).encode('latin1'))
rw('CSalPlatform.h',' bool CreateSwBufferedDirectSound(const CPLATFORMDESC*);\n','''#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL   // 0x00C3EE10 builds CSalOutputOpenAL, no DirectSound output (rows 0x00C3EE10, 0x00C3F9D0; descriptive)
 bool CreateSwOpenAL(const CPLATFORMDESC*);
#else
 bool CreateSwBufferedDirectSound(const CPLATFORMDESC*);
#endif
''')
rw('CSalOutputMM.h','''private:
 wavehdr_tag* m_pWaveHeaderTable;''','''private:
#ifdef FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK
 static void __stdcall WaveCallback(HWAVEOUT__*,unsigned int,unsigned long,unsigned long,unsigned long);   // 0x00C5D720; GameCODA SDK 2.10, SalOutputMM.obj
#endif
 wavehdr_tag* m_pWaveHeaderTable;''')
rw('CSalOutputMM.h','''FABLE_STATIC_ASSERT(sizeof(CSalOutputMM)==0x38);
FABLE_STATIC_ASSERT(sizeof(CSalOutputKS)==0x5c);
''','''FABLE_STATIC_ASSERT_AT(19, sizeof(CSalOutputMM)==0x38);
FABLE_STATIC_ASSERT_AT(20, sizeof(CSalOutputKS)==0x5c);
#ifdef FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR   // the block header of the Windows multimedia API (mmsystem.h), 0x20 bytes
struct wavehdr_tag {
 char* lpData;unsigned long dwBufferLength,dwBytesRecorded,dwUser,dwFlags,dwLoops;
 wavehdr_tag* lpNext;unsigned long reserved;
};
FABLE_STATIC_ASSERT(sizeof(wavehdr_tag)==0x20);
#endif
''')
