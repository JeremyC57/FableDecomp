# kit C_VORBIS_2: the 12 other functions of vorbisfile.c into the unit 0x00C8BB20; res0_pack into the unit 0x00C9FF80
import os,re
W=os.environ['W']+'/'; P={x[-12:-4]:x for x in open('w/J/cpps_now.txt').read().split()}; rd=lambda a: open(W+P[a],encoding='latin1',newline='').read().replace('\r\n','\n')
r=rd('00c8bb20')
def one(a,b):
    global r; assert r.count(a)==1,(r.count(a),a); r=r.replace(a,b)
def fn(a,name):   # the function as its landed row has it, without the linkage word (the unit is one extern "C" block)
    t=rd(a).rstrip()+'\n'; m=re.search(r'^(?:extern "C" )?((?:__declspec\(noinline\) )?[\w ]+\*{0,2} ?__fastcall \*?%s\([^;{]*\)\s*\{.*?^\}\n)'%name,t,re.M|re.S); assert m,a
    return m[1]
def at(a,name):   # with the address behind the head, as the unit's other functions have it
    t=fn(a,name); i=t.index('\n'); h=t[:i]; h=h if '//' in h else (h.rstrip('{').rstrip()).ljust(88)+'// 0x'+a.upper()+('\n{' if h.rstrip().endswith('{') else ''); return h+t[i:]
def drop(name):   # the declaration of a function that the unit now has itself
    global r; m=re.findall(r'^(?=\S)[^\n]*\b%s\([^{}\n]*\);[^\n]*\n'%name,r,re.M); assert len(m)==1,(name,m); r=r.replace(m[0],'')
for n in ('ov_clear','ov_pcm_total','ov_halfrate_p','host_is_big_endian','ov_time_seek_page'): drop(n)
SC='int __fastcall ogg_stream_clear(ogg_stream_state* os);'; drop('ogg_stream_clear')
i=r.index('#pragma auto_inline(on)\n'); assert r.index('int __fastcall ov_halfrate(')>i   # ov_clear 0x00C8A7E0 stands between _fetch_and_process_packet and ov_halfrate
r=r[:i]+'\n__declspec(dllimport) void __cdecl free(void* block);\n'+SC.ljust(88)+'// 0x00C8CE80\n'+'int __fastcall ogg_sync_clear(ogg_sync_state* oy);'.ljust(88)+'// 0x00C8D420\n\n'+at('00c8a7e0','ov_clear')+r[i:]
i=r.index('int __fastcall ov_halfrate('); j=r.index('\n}\n',i)+3
r=r[:j]+'\nint __fastcall vorbis_synthesis_halfrate_p(vorbis_info* vi);                           // 0x00C8F050\n#pragma auto_inline(off)\n'+'\n'.join(at(a,n) for a,n in (('00c8a920','ov_halfrate_p'),('00c8a950','ov_seekable'),('00c8a960','ov_bitrate_instant'),('00c8aa00','ov_raw_total'),('00c8aa80','ov_pcm_total')))+'#pragma auto_inline(on)\n'+r[j:]
i=r.index('int __fastcall ov_time_seek('); j=r.index('\n}\n',i)+3
r=r[:j]+'\n#pragma auto_inline(off)\n'+'\n'.join(at(a,n) for a,n in (('00c8b880','ov_time_seek_page'),('00c8b9b0','ov_pcm_tell'),('00c8b9d0','ov_time_tell')))+'#pragma auto_inline(on)\n'+r[j:]
i=r.index('static __declspec(noinline) int __stdcall vorbis_ftoi('); r=r[:i]+'#pragma auto_inline(off)\n'+at('00c8bae0','ov_comment')+'\n'+at('00c8bb10','host_is_big_endian')+'#pragma auto_inline(on)\n'+r[i:]
t=rd('00c8cb70'); i=t.index('extern "C" __declspec(dllimport) double __cdecl floor(double);'); j=t.index('extern "C" double __fastcall ov_time_total('); r=r.rstrip('\n')+'\n\n/* ---- ov_bitrate 0x00C8CB70 ---- */\n'+t[i:j]+t[t.index('\n',j)+1:].lstrip('\n')
one('this file is the one unit of lib/vorbisfile.c for 31 rows. It holds the statics, opening, seeking, decoding, seeking by time and\n//   crosslapping; all 32 functions that have a row are equal to Fable.exe.','this file is the one unit of lib/vorbisfile.c for 44 rows (kits C_VORBIS_1 and C_VORBIS_2): every function of the file that\n//   has a row stands here, and all of them are equal to Fable.exe.')
i=r.index('//   Twelve short functions of vorbisfile.c'); r=r[:i]+r[r.index('\n',i)+1:]
open('w/V4/src/00c8bb20.cpp','w',encoding='latin1',newline='').write(r)
q,u=rd('00c9fea0'),rd('00c9ff80')
il=q[q.index('extern "C" static int ilog('):q.index('extern "C" int __fastcall icount(')]; pk=q[q.index('extern "C" void __fastcall res0_pack('):].rstrip()+'\n'
a='extern "C" int __fastcall icount('; assert u.count(a)==1; u=u.replace(a,il+a); a='extern "C" vorbis_info_residue* __fastcall res0_unpack('; assert u.count(a)==1; u=u.replace(a,'extern "C" void __fastcall oggpack_write(oggpack_buffer*,unsigned long,int);\n'+pk+a)
open('w/V4/src/00c9ff80.cpp','w',encoding='latin1',newline='').write(u)
