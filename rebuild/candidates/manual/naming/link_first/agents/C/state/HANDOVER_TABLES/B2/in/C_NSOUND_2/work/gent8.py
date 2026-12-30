"""gent8.py: the tests that C_NHEAD_3 landed for Run 0x00C47F10 and for five unwind rows, on the names and headers of this kit; what they run and check stays. tests_only/ (rows whose source stays); 00c47f10 to tests_only/00c47f10.landed"""
import glob,os,subprocess
N='SCRATCH/lanes/CD2/'; T=N+'tree/rebuild/tests/'
def put(r,out,E):
    f=glob.glob(T+r[:2]+'/'+r[2:4]+'/*_%s_test.cpp'%r); assert len(f)==1; t=subprocess.run(['git','-C','/home/user/FableDecomp','show',open(N+'n2/commit.txt').read().strip()+':'+os.path.relpath(f[0],N+'tree')],capture_output=True,text=True,check=True).stdout.replace('\r\n','\n')   # the lane's tree does not move its tests
    for a,b in E: assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b)
    open(N+'n2/tests_only/'+out,'w').write(t if t.endswith('\n') else t+'\n')
RUN=(('#include "libpk/CASyncDecoder.h"\n','#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n#include "libpk/CASyncDecoder.h"\n'),
 ('message.m_open.m_segment.m_0 = 32; message.m_open.m_segment.m_4 = 33; message.m_open.m_segment.m_8 = 34;','message.m_open.m_segment = PKCBufferedReaderParams(32, 33, 34);'),
 ('SDecoderMessage CDecoderRequestMailbox::Take()\n','template<> SDecoderMessage PKCMailbox<SDecoderMessage>::Receive()\n'),
 ('((CASyncDecoder*)g_decoder)->CASyncDecoder::Run()','((CASyncDecoderWorker*)g_decoder)->CASyncDecoderWorker::Run()'))
for r in ('01215910','01215918','01215920','0121592b'): put(r,r+'.cpp',RUN+((' of CASyncDecoder::Run 0x00C47F10',' of CASyncDecoderWorker::Run 0x00C47F10'),))
put('00c47f10','00c47f10.landed',RUN+(('0x00C47F10: CASyncDecoder::Run()','0x00C47F10: CASyncDecoderWorker::Run()'),('4, 4, 4, 2, 1, 1, 1, 1, 2, 2, 9, 5 }','4, 4, 4, 2, 1, 1, 1, 1, 2, 2, 6, 5 }')))
put('01211d52','01211d52.cpp',(('#include "libpk/PKCWideString_00c16820.h"\n',''),('struct RG; int __fastcall fn_00c16800(RG* string) { g_from = string; Step("t"); Throw(1); return (int)g_t; }','const unsigned short* PKCWideString::GetText() const { g_from = this; Step("t"); Throw(1); return g_t; }'),
 ('void PKCWideString_00c16820::Assign(','void PKCWideString::Assign(')))
print('tests',len(glob.glob(N+'n2/tests_only/*')))
