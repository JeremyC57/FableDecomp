import os,re,glob,subprocess
W=os.environ['W']+'/'; SRC=open('w/V3/mkt2.py').read(); D='w/V4/ts3/'
exec(SRC[SRC.index('def split(b)'):SRC.index("play=open(")].replace("'w/V3/'","D"))
def rd(a):
    p=glob.glob(W+'rebuild/tests/00/*/*_%s_test.cpp'%a)[0]; b=subprocess.run(['git','-C',W,'show','HEAD:'+p[len(W):]],capture_output=True,check=True).stdout.decode('latin1'); return p,b.replace('\r\n','\n'),'\r\n' in b
def wr(p,t,cr):
    q=D+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if cr else t)
def cutfn(b,name,put):
    m=re.search(r'^(?:extern "C" )?(?:static )?[\w ]+\*{0,2} ?\*?(?:__fastcall )?%s ?\([^)]*\)(?:\s*//[^\n]*)?\s*\{'%name,b,re.M); assert m,name; d=0
    for j in range(m.end()-1,len(b)):
        d+={'{':1,'}':-1}.get(b[j],0)
        if not d: break
    return b[:m.start()]+put+b[j+1:].lstrip('\n')
ROW='          // the row\'s own object\n'
def byname(a,name,decl,gone=(),more=()):
    p,b,cr=rd(a); b=cutfn(b,name,'extern "C" '+decl+ROW)
    for g in gone: b=cutfn(b,g,'')
    for x,y in more: assert b.count(x)==1,(a,x); b=b.replace(x,y)
    wr(p,b,cr)
F='''struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; I64 offset, end; unsigned char oy[0x1c]; int links; I64* offsets; I64* dataoffsets; long* serialnos; I64* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; I64 pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};'''
und=[l.strip() for l in subprocess.run(['python3','-B','w/V1/und.py','w/V4/o/00c8bb20.obj'],capture_output=True,text=True).stdout.split('uses\n')[1].split('\n') if l.strip()]
und=[x for x in und if not x.startswith(('??_C','__real','__imp_','__all','__ftol','__fltused','__alloca','___security')) ]
def vorbis(a,name,decl,i64,gone=(),defs=(),pre=None):
    p,b,cr=rd(a)
    if pre: i,j=b.index(pre[0]),b.index(pre[1]); b=b[:i]+b[j:]
    m=re.search(r'(?:typedef )?struct (?:OggVorbis_File|VF) \{.*?\}( \w+)?;',b,re.S); assert m,a
    b=b.replace(m[0],F.replace('I64',i64)+('\ntypedef OggVorbis_File VF;' if 'struct VF' in m[0] else '')); b=cutfn(b,name,'extern "C" '+decl+ROW)
    if 'struct vorbis_info' not in b.split('struct OggVorbis_File')[0]: b=b.replace('struct OggVorbis_File {','struct vorbis_info;\nstruct OggVorbis_File {',1)
    for g in gone: b=cutfn(b,g,'')
    for x,y in defs: assert b.count(x)==1,(a,x); b=b.replace(x,y)
    h,z=split(b); inc=''.join('#include <%s>\n'%x for x in ('cstdlib','cmath') if '#include <%s>'%x not in h)
    al='// the object is the whole of vorbisfile.c: what the row never calls ends the test\n'+''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und)
    wr(p,h+inc+al+'extern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }\nextern "C" { static int* __cdecl ErrnoPlace() { return 0; } int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor; }   // the imports\n'+z,cr)
BR=('#define rint(x)','static long rint_long(')
I='__int64'; O='OggVorbis_File* vf'
vorbis('00c8a920','ov_halfrate_p','int __fastcall ov_halfrate_p(%s);'%O,I,defs=(('static int vorbis_synthesis_halfrate_p(','extern "C" int __fastcall vorbis_synthesis_halfrate_p('),('std::memset(&vf, 0, sizeof vf);','std::memset(&vf, 0, sizeof vf);')))
vorbis('00c8a950','ov_seekable','long __fastcall ov_seekable(%s);'%O,I); vorbis('00c8b9b0','ov_pcm_tell','%s __fastcall ov_pcm_tell(%s);'%(I,O),I,defs=(('vf.ready_state = 4;','vf.ready_state = 2;'),))
vorbis('00c8a960','ov_bitrate_instant','long __fastcall ov_bitrate_instant(%s);'%O,I,defs=(('vf.ready_state = 4;','vf.ready_state = 2; vf.bittrack = 1000.0000001; vf.samptrack = 441.00000004;      // every byte of both has to be cleared'),))
vorbis('00c8aa00','ov_raw_total','i64 __fastcall ov_raw_total(VF* vf, int i);',I); vorbis('00c8aa80','ov_pcm_total','ogg_int64_t __fastcall ov_pcm_total(%s, int i);'%O,I)
vorbis('00c8b9d0','ov_time_tell','double __fastcall ov_time_tell(%s);'%O,I,gone=('ov_pcm_total','ov_time_total'),defs=(('    vf.seekable = 0; vf.pcm_offset = 4410;','''    vf.ready_state = 2;
    ogg_int64_t pcm3[6] = { 0, 2000, 0, 2000, 0, 2000 }; vorbis_info vi3[3]; vi3[0].rate = 1000; vi3[1].rate = 2000; vi3[2].rate = 500;
    OggVorbis_File three = vf; three.links = 3; three.pcmlengths = pcm3; three.vi = vi3;      // three links with a rate each: the loop has to go on to the right one
    three.pcm_offset = 1500; ok &= near_(ov_time_tell(&three), 1.5);
    three.pcm_offset = 3000; ok &= near_(ov_time_tell(&three), 2.5);
    three.pcm_offset = 5000; ok &= near_(ov_time_tell(&three), 5.0);
    vf.seekable = 0; vf.pcm_offset = 4410;'''),))
vorbis('00c8bae0','ov_comment','vorbis_comment* __fastcall ov_comment(%s, int link);'%O,I); vorbis('00c8cb70','ov_bitrate','long __fastcall ov_bitrate(%s, int i);'%O,I,gone=('ov_time_total','rint_long','rint_long_f'),pre=BR,defs=(('    /* unseekable: link 0','''    /* a link that starts behind 8 GB: 30000 bytes in 7 s = 34285.71 bps -> 34286 */
    ogg_int64_t far_[2] = { ((ogg_int64_t)1 << 33) + 5, ((ogg_int64_t)1 << 33) + 30005 }, farData[1] = { ((ogg_int64_t)1 << 33) + 5 }, farLengths[2] = { 0, 44100 * 7 };
    vf.links = 1; vf.offsets = far_; vf.dataoffsets = farData; vf.pcmlengths = farLengths;
    if (ov_bitrate(&vf, 0) != 34286 || ov_bitrate(&vf, -1) != 34286) return fail("behind 8 GB");
    vf.links = 2; vf.offsets = offsets; vf.dataoffsets = dataoffsets; vf.pcmlengths = pcmlengths;
    /* unseekable: link 0'''),))
def plain(a,name,decl):
    p,b,cr=rd(a); b=cutfn(b,name,'extern "C" '+decl+ROW); h,z=split(b); inc=''.join('#include <%s>\n'%x for x in ('cstdlib','cmath') if '#include <%s>'%x not in h)
    al='// the object is the whole of vorbisfile.c: what the row never calls ends the test\n'+''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und)
    wr(p,h+inc+al+'extern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }\nextern "C" { static int* __cdecl ErrnoPlace() { return 0; } int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor; }   // the imports\n'+z,cr)
plain('00c8bb10','host_is_big_endian','int __fastcall host_is_big_endian(void);')
byname('00c8d970','ogg_stream_reset','int __fastcall ogg_stream_reset(ogg_stream_state* os);',more=(('    std::printf(ok ?','''    static ogg_stream_state now, want; std::memset(&now, 0x55, sizeof now); std::memset(&want, 0x55, sizeof want);      // every other member stays as it is
    want.body_fill = want.body_returned = want.lacing_fill = want.lacing_packet = want.lacing_returned = 0; want.header_fill = want.e_o_s = want.b_o_s = 0; want.pageno = -1; want.packetno = want.granulepos = 0;
    ok = ok && ogg_stream_reset(&now) == 0 && std::memcmp(&now, &want, sizeof now) == 0;
    std::printf(ok ?'''),))
IMP='extern "C" { int (__cdecl* _imp__toupper)(int) = toupper; }   // the import\n'
def upper(b): x='#include <cctype>\n'; assert b.count(x)==1; return ((x,x+IMP),)
byname('00c8dd90','vorbis_comment_query','char* __fastcall vorbis_comment_query(vorbis_comment* vc, const char* tag, int count);',('tagcompare','vorbis_comment_query_count'),upper('#include <cctype>\n'))
byname('00c8de50','vorbis_comment_query_count','int __fastcall vorbis_comment_query_count(vorbis_comment* vc, const char* tag);',('tagcompare','vorbis_comment_query'),upper('#include <cctype>\n'))
byname('00c92640','unitnorm','float __fastcall unitnorm(float x);',more=(('unitnorm(3.5f) == 1.0f','unitnorm(3.5f) == 1.0f && unitnorm(from_bits(0x40490fdbu)) == 1.0f'),('#include <cstring>\n','#include <cstring>\n#include <cmath>\nextern "C" { double (__cdecl* _imp__floor)(double) = std::floor; }   // the import of floor\n'),))
blk='extern "C" void* __fastcall _vorbis_block_alloc(void*, long) { std::printf("unexpected call\\n"); return 0; }\n'
for a,n in (('00c94310','dipole_hypot'),('00c943f0','round_hypot')): byname(a,n,'float __fastcall %s(float a, float b);'%n,more=(('#include <cmath>\n','#include <cmath>\n'+blk),))
al=lambda *N:''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%x for x in N)+'extern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }\n'
byname('00c94ee0','_ilog','int __fastcall _ilog(unsigned int v);',more=(('#include <cstdio>\n','#include <cstdio>\n#include <cstdlib>\n'+al('@_book_unquantize@12','@_make_words@12','@vorbis_book_clear@4')),))
R0=('@oggpack_read@8','@res0_free_info@4')
byname('00c9fe80','icount','int __fastcall icount(unsigned int v);',more=(('#include <cstdio>\n','#include <cstdio>\n#include <cstdlib>\n'+al('@oggpack_write@12',*R0)),))
p,b,cr=rd('00c9fea0'); a='extern "C" void __fastcall res0_pack('; assert b.count(a)==1; x='if(take(1))stage|=take(5)<<3;'; assert b.count(x)==1; b=b.replace(x,'if(take(1)){check(info.secondstages[i]>7);stage|=take(5)<<3;}'); wr(p,b.replace(a,'// the unit has res0_unpack 0x00C9FF80 too, which this test never calls\n'+al(*R0).replace('std::','')+a),cr)
rd0=rd
def rd(a):
    p,b,cr=rd0(a)
    for x,y in (('#ifdef _MSC_VER\n#include <malloc.h>\n#else\n#include <alloca.h>\n#define __stdcall\n#endif\n',''),('#include <stddef.h>\n#ifndef _MSC_VER\n#define __fastcall\n','#include <stddef.h>\n#include <malloc.h>\n#ifndef _MSC_VER\n#define __fastcall\n'),
                ('extern "C" void __fastcall _vp_noisemask(','static void noisemask_model(')): assert b.count(x)==1,x; b=b.replace(x,y)
    assert b.count('_vp_noisemask(&p')==1; return p,b.replace('_vp_noisemask(&p','noisemask_model(&p'),cr
both('00c93c40',('cstdio','cstring','cmath'),'',open('w/V4/noise.h').read())
rd=rd0
al2=''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und if not re.match(r'@(vorbis_(block|dsp|info|comment)_clear|ogg_(stream|sync)_clear)@',n))
both('00c8a7e0',('cstdio','cstdlib','cstring','cmath'),al2,open('w/V4/clear.h').read())
INIT=open('w/V4/init.h').read()
for a in ('00c8f5f0','00c8ff00'): both(a,('cstdio','cstdlib','cstring','cstdarg'),'',INIT)
sp=open('w/V4/seekpage.h').read(); df=set(re.findall(r'(\w+)\([^;{]*\)\s*\{',sp))|{'Seek'}
both('00c8b880',('cstdio','cstdlib','cstring','cmath'),''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und if re.sub(r'^[@_?]','',n).split('@')[0] not in df),sp)
