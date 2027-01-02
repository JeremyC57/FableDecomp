import os,re,glob,subprocess
W=os.environ['W']+'/'; und=open('w/V3/uses.txt').read().split()
def rd(a):
    p=glob.glob(W+'rebuild/tests/00/*/*_%s_test.cpp'%a)[0]; b=subprocess.run(['git','-C',W,'show','HEAD:'+p[len(W):]],capture_output=True,check=True).stdout.decode('latin1'); return p,b.replace('\r\n','\n'),'\r\n' in b
def wr(p,t,cr):
    q='w/V3/'+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if cr else t)
def split(b):
    k=max(b.rindex(x)+len(x) for x in re.findall(r'#include <\w+(?:\.h)?>\n',b)); return b[:k],b[k:]
def both(a,extra_inc,front,rowtext):
    p,b,cr=rd(a); h,m=split(b); assert b.count('int main()')==1
    inc=''.join('#include <%s>\n'%x for x in extra_inc if '#include <%s>'%x not in h)
    wr(p,h+inc+front+rowtext+'\n// ---- the model\nnamespace model {\n'+m.replace('int main()','static int Model()').strip()+'\n}   // namespace model\nint main()\n{\n    if (!row::RowObject()) { std::printf("%s_TEST FAIL (object)\\n"); return 1; }\n    return model::Model();\n}\n'%a,cr)
play=open('w/V3/play.h').read(); defd=set(re.findall(r'(\w+)\([^;{]*\)\s*\{',play)); alt=''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und if re.sub(r'^[@_?]','',n).split('@')[0] not in defd)
for a,h in (('00c8c3e0','c3e0'),('00c8c580','c580'),('00c8c730','c730'),('00c8bf90','bf90')): both(a,('cstdio','cstdlib','cstring'),alt,play+open('w/V3/%s.h'%h).read()+'}   // namespace row\n')
md=open('w/V3/mdct.h').read().replace('SIGN_F',os.environ.get('SF','')).replace('SIGN_B',os.environ.get('SB',''))
both('00c9c1e0',('cstdio','cmath'),'',md+'// 128 points: this stage and then the 32-point function; 2048 points: this stage in front of the others; 64 points do without it\nstatic bool RowObject() { return Transform(64, 6) && Transform(128, 7) && Transform(2048, 11); }\n}   // namespace row\n')
both('00c9c2f0',('cstdio','cmath'),'',md+'// from 256 points on the transform has stages of this function, each with its own step through the table\nstatic bool RowObject() { return Transform(256, 8) && Transform(512, 9) && Transform(2048, 11); }\n}   // namespace row\n')
both('00c9cb40',('cstdio','cmath'),'',open('w/V3/bin.h').read())
both('00ca0620',('cstdio','cstring'),'',open('w/V3/a0620.h').read())
# the function itself in place of the copy
def byname(a,name,decl,more=()):
    p,b,cr=rd(a); m=re.search(r'^(?:static )?[\w ]+\*{0,2} ?\*?%s ?\([^)]*\)\s*\{'%name,b,re.M); assert m,a; d=0
    for j in range(m.end()-1,len(b)):
        d+={'{':1,'}':-1}.get(b[j],0)
        if not d: break
    t=b[:m.start()]+'extern "C" '+decl+'          // the row\'s own object'+b[j+1:]
    for x,y in more: assert t.count(x)==1,(a,x); t=t.replace(x,y)
    wr(p,t,cr)
for a,n,r in (('00c8ccf0','ogg_page_version','int'),('00c8cd00','ogg_page_continued','int'),('00c8cd10','ogg_page_bos','int'),('00c8cd20','ogg_page_eos','int'),('00c8cdc0','ogg_page_serialno','int'),('00c8cde0','ogg_page_pageno','long'),('00c8cd30','ogg_page_granulepos','ogg_int64_t')):
    byname(a,n,'%s __fastcall %s(ogg_page* og);'%(r,n))
for a,n in (('00c95c60','vorbis_book_codeword'),('00c95c80','vorbis_book_codelen')): byname(a,n,'long __fastcall %s(codebook* book, int entry);'%n)
F='''struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; I64 offset, end; unsigned char oy[0x1c]; int links; I64* offsets; I64* dataoffsets; long* serialnos; I64* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; I64 pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};'''
def real(a,name,decl,i64):
    p,b,cr=rd(a); m=re.search(r'struct OggVorbis_File \{.*?\};',b,re.S); al=''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und)
    byname(a,name,decl,()); q='w/V3/'+p[len(W):]; t=open(q,encoding='latin1',newline='').read().replace('\r\n','\n'); assert t.count(m[0])==1; t=t.replace(m[0],F.replace('I64',i64)); h,z=split(t)
    wr(p,h+'#include <cstdlib>\n'+al+'extern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }\nextern "C" { static int* __cdecl ErrnoPlace() { return 0; } int* (__cdecl* _imp___errno)(void) = ErrnoPlace; }\n'+z,cr)
real('00c8bab0','ov_info','vorbis_info* __fastcall ov_info(OggVorbis_File* vf, int link);','__int64'); real('00c8aaf0','ov_time_total','double __fastcall ov_time_total(OggVorbis_File* vf, int i);','ogg_int64_t')
