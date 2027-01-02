# one vorbisfile.c unit: the text of 0x00C8BB20 plus the seek-by-time functions (0x00C8B770) and the lapping part (0x00C8BF90, 0x00C8C240), in the order of the file
import os,re
W=os.environ['W']+'/'; P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; rd=lambda a: open(W+P[a],encoding='latin1',newline='').read().replace('\r\n','\n')
r,t,b,g=rd('00c8bb20'),rd('00c8b770'),rd('00c8bf90'),rd('00c8c240')
def cut(s,a,z,inc=True):
    i=s.index(a); j=s.index(z,i); return s[i:j+(len(z) if inc else 0)]
k='\n\n/* ---- vorbisfile.c decode entry points'; assert r.count(k)==1
tm=cut(t,'#pragma auto_inline(off)','#pragma auto_inline(on)\n')+t[t.index('\nextern "C" int __fastcall ov_time_seek('):].rstrip('\n')+'\n'
tm=tm.replace('extern "C" __declspec','__declspec').replace('extern "C" int','int')
info=cut(b,'__declspec(noinline) vorbis_info * __fastcall ov_info','\n}\n'); d='vorbis_info* __fastcall ov_info(OggVorbis_File* vf, int link);'; i=r.index(d); i2=r.index('\n',i)
r=r[:i]+info.rstrip('\n')+r[i2:]
r=r.replace(k,'\n\n/* ---- seeking by time (ov_time_total 0x00C8AAF0, ov_time_seek 0x00C8B770) ---- */\n'+tm+k)
lap=cut(b,'static __declspec(noinline) void __stdcall _ov_splice(','\n\n/* make sure vf is INITSET */',False)
get=cut(g,'int __fastcall vorbis_synthesis_lapout(','#pragma auto_inline(on)\n')
rest=b[b.index('void __fastcall _analysis_output_always('):].rstrip(); rest=rest[:rest.rindex('}   /* extern "C" */')]
d=rd('00c8c730'); dl=d[d.index('int __stdcall _ov_d_seek_lap('):].rstrip(); dl=dl[:dl.rindex('}   /* extern "C" */')]; dl=dl.replace('int __fastcall ov_time_seek(OggVorbis_File *vf,double pos);            /* 0x00C8B770 */\n','')
assert not dl.startswith('static')
z='}   // extern "C"'; assert r.rstrip().endswith(z); r=r.rstrip()[:-len(z)]
r+='''
/* ---- crosslapping (_ov_splice 0x00C8BF90, _ov_getlap 0x00C8C240, ov_crosslap 0x00C8C3E0, _ov_64_seek_lap 0x00C8C580, _ov_d_seek_lap 0x00C8C730) ---- */
void* __cdecl _alloca(unsigned int size);
#pragma intrinsic(_alloca)
#define alloca _alloca
float* __fastcall vorbis_window(vorbis_dsp_state* v, int W);                            // 0x00C90C80
int __fastcall ov_halfrate_p(OggVorbis_File* vf);                                       // 0x00C8A920

'''+lap+'\n\n'+get+'\n'+rest+'static '+dl+z+'\n'
open('w/V2/src/00c8bb20.cpp','w',encoding='latin1',newline='').write(r)
# head comments
s=r; a='with ov_read and ov_read_float appended in file order; only\n//   `@ov_read@28` is this row. Devices'; assert s.count(a)==1
s=s.replace(a,'with ov_read and ov_read_float appended; only\n//   `@ov_read@28` is this row. Devices')
a='// Extent note: the catalogued'; assert s.count(a)==1
s=s.replace(a,'''// Unit (kit C_VORBIS_1): this file is the one unit of lib/vorbisfile.c for 31 rows. It holds the statics, opening, seeking, decoding, seeking by time and
//   crosslapping; all 32 functions that have a row are equal to Fable.exe. /GS is the flag of the whole file: ov_raw_seek reads the cookie at 0x00C8AB76.
//   Twelve short functions of vorbisfile.c (ov_clear 0x00C8A7E0, ov_pcm_total 0x00C8AA80 and others) still have files of their own.
'''+a); open('w/V2/src/00c8bb20.cpp','w',encoding='latin1',newline='').write(s)
t=rd('00ca36e0')
def q(a,b):
    global t; assert t.count(a)==1,a; t=t.replace(a,b)
q('/* Same-TU caller with the text of floor0_inverse2. Not graded. */','/* floor0_inverse2, 0x00CA39C0 */'); q('int vorbis_floor0_map_lazy_init_caller(','int __fastcall floor0_inverse2(')
q('The static body is defined here with a same-TU caller (the 2003 body of floor0_inverse2, whose row is 0x00CA39C0) so VC7.1 gives it that\n//   convention itself. Land the leaf only.','This file holds both functions, as floor0.c does, so VC7.1 gives the static function that convention itself. 0x00CA39C0 is a thin row of it.')
open('w/V2/src/00ca36e0.cpp','w',encoding='latin1',newline='').write(t)
