"""tests.py : (tree root, after edit.py) the behaviour tests of the kit; they run the rows' own code"""
import os,re,glob,sys
EE=os.path.dirname(os.path.abspath(__file__))
exec(open(EE+'/spec.py').read())
src=open(EE+'/../ITEM_LISTS_1/tests.py').read(); exec(src[:src.index("VIS='static void")])
if os.path.exists(EE+'/newpat.tsv'): NEWPAT.update(l.rstrip('\n').split('\t') for l in open(EE+'/newpat.tsv'))
O={}
def r1(t,u,v,n=1): assert t.count(u)==n,(u[:80],t.count(u)); return t.replace(u,v)
def chain():
    """the exhaustive test of 0x00C17640, whose text held a copy of the load chain: it includes the row now, and serves all six rows and their funclets"""
    t=open(glob.glob(os.environ['BANKBASE']+'/rebuild/tests/*/*/*_00c17640_test.cpp')[0],newline='').read().replace('\r\n','\n')
    i=t.index('// 00c17640 OpenBankFile'); j=t.index('static bool WActive'); t=t[:i]+'#include "%s"\nstatic void Check(bool ok, int line) { if (!ok) { printf("failed at line %%d\\n", line); exit(1); } }\n#undef assert\n#define assert(x) Check(!!(x), __LINE__)\n'+t[j:]
    t=re.sub(r'\bCScriptHost\b','CStreamSoundBank',t).replace('#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23\n','')
    i=t.index('CStreamSoundBank::CStreamSoundBank(void* p)'); j=t.index('void CStreamSoundBank::QueueEvent('); t=t[:i]+t[j:]
    i=t.index('void CStreamSoundBank::Post(){'); j=t.index('CLoadLog::CLoadLog():'); t=t[:i]+t[j:]
    t=t.replace('void CStreamSoundBank::QueueEvent(long key,long offset,long length){','void CStreamSoundBank::AddDeferredTrigger(unsigned long key,unsigned long offset,unsigned long length){')
    t=re.sub(r'\bHost->Deferred\b','Host->m_bDeferred',t); t=re.sub(r'\bHost->HighestPriority\b','Host->m_highestPriority',t); t=t.replace('&&Deferred==55&&HighestPriority==99','&&m_bDeferred==55&&m_highestPriority==99')
    t=r1(t,' for(unsigned n=0;n<sizeof(Host->Unrecovered0c);++n)assert(Host->Unrecovered0c[n]==0xa5);\n for(unsigned n=0;n<sizeof(Host->Unrecovered50);++n)assert(Host->Unrecovered50[n]==0xa5);\n',' for(unsigned n=0;n<sizeof(CStreamSoundBank);++n)assert(n/8==0x48/8||HostRaw[n]==0xa5);\n')
    t=r1(t,' CLoadLog log;CStreamSoundBank host(0);Log=&log;Host=&host;',' CLoadLog log;memset(HostRaw,0xa5,sizeof(HostRaw));Log=&log;Host=reinterpret_cast<CStreamSoundBank*>(HostRaw);')
    t=r1(t,'CStreamSoundBank host(0);Host=&host;CNamedSet criteria;unsigned long numbers=1;','memset(HostRaw,0xa5,sizeof(HostRaw));Host=reinterpret_cast<CStreamSoundBank*>(HostRaw);static unsigned char criteria[0x20],numbers[0x20];')
    t=r1(t,'static CLoadLog* Log;static CStreamSoundBank* Host;','static CLoadLog* Log;static CStreamSoundBank* Host;static unsigned char HostRaw[sizeof(CStreamSoundBank)];')
    t=r1(t,'SBankRequest request={0,0,(unsigned long)ExpectedChunk};','SBankRequest request;assert(!request.CriteriaTriggers&&!request.NumberTriggers&&request.Chunk==0x1000);request.Chunk=(unsigned long)ExpectedChunk;')
    i=t.index('  SBankRequest settings={'); j=t.index(';WSettings=&set',i); t=t[:i]+'  SBankRequest settings;settings.CriteriaTriggers=bits&1?reinterpret_cast<CItemDispatcher*>(criteria):0;settings.NumberTriggers=bits&2?reinterpret_cast<CItemDispatcher*>(numbers):0;settings.Chunk=chunks[cfg];settings.SampleNameTriggers=(bits&1)!=0;settings.NamedTriggers=(bits&2)!=0;settings.Option76=(bits&4)!=0;settings.Option74=(bits&8)!=0;settings.Option75=(bits&16)!=0;settings.EnableBothExtra=(bits&32)!=0'+t[j:]
    t=r1(t,'assert(m_pCriteriaTriggers==WSettings->CriteriaTriggers&&','assert((void*)m_pCriteriaTriggers==(void*)WSettings->CriteriaTriggers&&')
    t=r1(t,'CString& __fastcall CString::operator<<(const unsigned short* text){','CString& __fastcall CString::operator<<(const void* text){'); t=r1(t,'CBankProcessor::CBankProcessor(CBankData*data,void*manager,','CBankProcessor::CBankProcessor(CBankData*data,CStreamSoundBank*manager,')
    t=r1(t,'CBankData* CBankDataOwner::GetChecked(){assert(WActive&&Pointer&&WDataAlive);return Pointer;}\n','')
    t=r1(t,'CBankData* __fastcall ReadMetadataData(void*file){','template<class T> T* __fastcall PKSerialiseLoad(IRemoteSource* source){void* file=source;')
    for a in ['00c16ce0','00c16d90','00c16f00','00c17400','00c174a0','00c17640']+['01211de8','01211df3','01211dfe','01211e57','01211e62','01211e6d','01211e82']:
        x=t%() if 0 else t.replace('#include "%s"','#include "../%s"'%s_(a)[8:],1); x=x.replace('puts("01211e82_TEST PASS")','puts("%s")'%pat(a)); O[a]=x.replace('// Self-contained shared-object bank-loader behavior and unwind test.','// Behaviour and unwind test for 0x%s: the whole load chain of a sound bank, every file kind, fault and option. It runs the row\'s own code.'%a.upper())
exec(open(EE+'/tests2.py').read())
if __name__=='__main__':
    chain(); bank()
    for a,t in O.items(): open(t_(a),'w',newline='').write(t)
    print(len(O),'tests')
