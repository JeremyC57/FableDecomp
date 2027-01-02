import os,re,glob
W=os.environ['W']+'/'; D='w/V4/ts3/'
NOW=('host_is_big_endian','ov_clear','ov_halfrate_p','ov_pcm_total','ov_time_seek_page')
for a in ('00c8aaf0','00c8bab0','00c8bf90','00c8c3e0','00c8c580','00c8c730'):
    p=glob.glob(W+'rebuild/tests/00/c8/*_%s_test.cpp'%a)[0]; b=open(p,encoding='latin1',newline='').read(); cr='\r\n' in b; b=b.replace('\r\n','\n')
    def one(x,y):
        global b; assert b.count(x)==1,(a,b.count(x),x); b=b.replace(x,y)
    def gone(names):
        global b
        for n in names: b,k=re.subn(r'#pragma comment\(linker,"/alternatename:[@?]%s@[^\n]*\n'%n,'',b); print(a,n,k)
    gone(NOW); fl='double (__cdecl* _imp__floor)(double) = std::floor;'
    if a in('00c8aaf0','00c8bab0'):
        one('_imp___errno)(void) = ErrnoPlace; }','_imp___errno)(void) = ErrnoPlace; %s }'%fl); one('#include <cstdlib>\n','#include <cstdlib>\n#include <cmath>\n')
        b=b.replace('#include <cstdlib>\n#include <cmath>\n','#include <cstdlib>\n#include <cmath>\n#pragma comment(linker,"/alternatename:@vorbis_synthesis_halfrate_p@4=_not_called")\n#pragma comment(linker,"/alternatename:@ogg_sync_clear@4=_not_called")\n',1)
    else:
        b=re.sub(r'(int\* \(__cdecl\* _imp___errno\)\(void\) = ErrnoPlace;) +// the import of errno',r'\1 %s          // the imports'%fl,b); assert fl in b
        if '#include <cmath>' not in b: one('#include <cstdlib>\n','#include <cmath>\n#include <cstdlib>\n')
        one('#include <cstring>\n','#include <cstring>\n#pragma comment(linker,"/alternatename:@ogg_sync_clear@4=_not_called")\n')
        one('int __fastcall ov_halfrate_p(File* f) { return ((Play*)f->Vi->Setup)->Half; }','int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return ((Play*)vi->Setup)->Half; }')
        one('int64 __fastcall ov_pcm_total(File*, int) { return 480; }\n','')
        b,k=re.subn(r'int __fastcall ov_time_seek_page\(File\* f, double seconds\) \{[^\n]*\n','',b); assert k==1; one(' static File* g_seekFile; static double g_seekTo; static int g_seekResult;','')
    if a=='00c8c3e0':
        one('int __fastcall ogg_stream_reset_serialno(void*, int serial) { if','static int g_resets;\nint __fastcall ogg_stream_reset_serialno(void*, int serial) { ++g_resets; if')
        x='int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return ((Play*)vi->Setup)->Half; }'
        one(x,'''// This is the last call before the object takes its blocks from the stack, and the runtime's stack function leaves ecx in the first word of a block. ecx is 0
// here, so a pointer that the object forgets to set in its first block is 0 and the next write through it stops the test.
static int __fastcall Result(int, int half) { return half; }
static int (__fastcall* g_result)(int ecx, int half) = Result;
int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return g_result(0, ((Play*)vi->Setup)->Half); }''')
        one('g_wrong = g_shown = g_order = 0;\n','g_wrong = g_shown = g_order = g_resets = 0;\n'); one('a.Inits != 1 || a.Ins != 2 ||','a.Inits != 1 || a.Ins != 2 || g_resets != 1 ||')
    if a=='00c8c730':
        gone(('ogg_page_granulepos','ogg_stream_packetpeek','ogg_sync_reset')); one('static int g_wrong, g_shown, g_order;','static int g_wrong, g_shown, g_order; static int64 g_pages[4], g_in, g_offsets[2] = { 0, 1000 }; static int g_page;')
        one('int __fastcall ogg_page_eos(Page*) { return 0; }','''int __fastcall ogg_page_eos(Page*) { return 0; }
int64 __fastcall ogg_page_granulepos(Page*) { if (g_page > 2) { ++g_wrong; return -1; } return g_pages[g_page++]; }          // the pages of a seek end at these places
int __fastcall ogg_stream_packetpeek(void* os, Packet* op) { if (!Of(os, STREAM_AT)) ++g_wrong; op->Granule = g_pages[0]; return 1; }
int __fastcall ogg_sync_reset(void*) { return 0; }''')
        i=b.index('static bool RowObject()'); j=b.index('\n}\n',i)+3
        b=b[:i]+'''// ov_time_seek_page 0x00C8B880 is the real one of the object. At RATE samples a second and with the link's own start at 20, the time of `sample` has to lead to
// the place 20 + sample: the first page ends one sample before it, the second at it, and the third page read is the first one again. A seek to any other
// place reads fewer or more pages.
enum { RATE = 1 << 20 };
static int Lap(const char* script, int before, int sample, int half, int next)
{
    Set(a, before ? OPEN : READY, script, before + 3, 10.0f, 16, 0.5f); a.F.Offsets = g_offsets; a.I.Rate = RATE; a.Half = half; a.NextBlock = next;
    int64 to = 20 + sample; g_pages[0] = to - 1; g_pages[1] = to; g_pages[2] = to + 1; g_page = 0; g_wrong = 0; return ov_time_seek_page_lap(&a.F, (double)sample / RATE);
}
static bool RowObject()
{
    g_play[0] = &a; g_play[1] = 0;
    Set(a, OPEN - 1, "", 0, 0, 16, 0); if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EINVAL) return false;
    Set(a, OPEN, "", 0, 0, 16, 0); g_page = 0; if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EOF || a.Restarts) return false;
    // eight samples are kept, then the seek, then one packet
    if (Lap("aaaha", 0, 250, 0, 0) != 0 || g_page != 2 || a.Pages || a.Ins != 1 || a.Restarts != 1 || a.F.PcmOffset != 249 || a.Waiting != 3 || a.At != 8 || *a.Script || !Spliced(a, a, 0, 8, 0.25f)) return false;
    if (Lap("aaaha", 0, 475, 0, 6) != 0 || a.F.PcmOffset != 474 || a.At != 8 || !Spliced(a, a, 0, 3, 0.25f)) return false;                          // the block after the seek is the smaller one
    if (Lap("haaa.a", 1, 50, 1, 0) != 0 || a.F.PcmOffset != 49 || a.Inits != 1 || a.At != 4 || a.Pages || !Spliced(a, a, 0, 4, 0.25f)) return false;    // half rate: four samples
    if (Lap("aaaa", 0, -1, 0, 0) != OV_EINVAL || a.Lap[0][0] != 1000.0f || a.Script[0] != 'a' || a.Restarts || g_page) return false;             // the seek fails: before the start
    if (Lap("aaaa", 0, 501, 0, 0) != OV_EINVAL || a.Lap[0][0] != 1000.0f || a.Script[0] != 'a' || a.Restarts || g_page) return false;             // and behind the end
    if (Lap("aaa", 0, 250, 0, 0) != OV_EOF || a.Restarts != 1 || a.Lap[0][0] != 1000.0f) return false;                                                // nothing after the seek
    return !g_wrong;
}
'''+b[j:]
    q=D+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(b.replace('\n','\r\n') if cr else b)
