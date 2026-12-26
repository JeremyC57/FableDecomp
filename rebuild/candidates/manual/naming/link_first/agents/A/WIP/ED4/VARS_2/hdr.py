import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
p='rebuild/include/engine/CDisplayEngine.h'; t,n=rd(p)
if 'CDISPLAYENGINE_FADERANGERATIO' not in t:
    a='    static float GamePrimitiveDefaultFadeRangeRatio;                     // 0x013B8774\n#endif\npublic:\n'; assert t.count(a)==1
    t=t.replace(a,a[:-8]+'''#ifdef FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO
    // Opt-in (kit E4_VARS_2, rows 0x00434F60 0x00663C40 0x00665860 0x0070D940): the protected static ?GamePrimitiveDefaultFadeRangeRatio@CDisplayEngine@@1MA
    // (both PDBs) and FableWin.pdb's public accessor ?GetGamePrimitiveDefaultFadeRangeRatio@CDisplayEngine@@SIMXZ, expanded in retail. No layout change.
#ifndef FABLE_RETAIL_CDISPLAYENGINE_INITENGINE_PASS27
protected:
    static float GamePrimitiveDefaultFadeRangeRatio;                     // 0x013B8774
#endif
public:
    static float __fastcall GetGamePrimitiveDefaultFadeRangeRatio() { return GamePrimitiveDefaultFadeRangeRatio; }
#endif
public:
'''); wr(p,t,n)
p='rebuild/include/fable_threaded_file.h'; t,n=rd(p)
if 'CTHREADEDFILE_GETMANAGER' not in t:
    a='''    static class CThreadedFileManager Manager;
public:
#endif
'''; assert t.count(a)==1
    t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CTHREADEDFILE_GETMANAGER
    // Opt-in (kit E4_VARS_2, row 0x00401B80): the private static ?Manager@CThreadedFile@@0VCThreadedFileManager@@A (0x013BC870) and
    // FableWin.pdb's public accessor ?GetManager@CThreadedFile@@SIPAVCThreadedFileManager@@XZ, expanded in retail. No layout change.
#ifndef FABLE_RETAIL_BANK_WAIT_PASS33
private:
    static class CThreadedFileManager Manager;
public:
#endif
    static class CThreadedFileManager* __fastcall GetManager() { return &Manager; }
#endif
'''); wr(p,t,n)
