"""mkunit.py : deflate.c of zlib 1.2.1 as the unit of row 00c006a0, without the functions that Fable.exe does not have and without z_deflateParams (no row); types from the landed trees unit. env ZL = zlib-1.2.1"""
import re,os,glob,sys
K=os.path.dirname(os.path.abspath(__file__))+'/'; ZL=os.environ['ZL']; W=os.environ['W'].rstrip('/')+'/'; T=open(os.environ['L']+'/kit_C_ZTREES_1/st/rebuild/src/compiled/00/c0/global_trflushblock_00c057d0.cpp').read()
types=T[T.index('typedef unsigned char  Byte;'):T.index('#define local static')]
lic=T[T.index('/* zlib.h -- interface'):T.index('*/\n',T.index('/* zlib.h -- interface'))+3]
V=open(ZL+'/deflate.c',encoding='latin1').read().replace('\r','')
V=V[V.index('const char deflate_copyright[]'):]
# the branches of the configuration that Fable.exe has
DEF={'GZIP':1}; VAL={'TOO_FAR <= 32767':1,'MIN_MATCH != 3':0,'(defined(UNALIGNED_OK) && MAX_MATCH == 258)':0}; out=[]; st=[]
for l in V.split('\n'):
    m=re.match(r'#\s*(ifdef|ifndef|if|else|endif)\b\s*(.*?)\s*(/\*.*)?$',l)
    if m:
        k,x=m.group(1),m.group(2)
        if k=='ifdef': st.append(DEF.get(x,0))
        elif k=='ifndef': st.append(0 if x in DEF or x=='NO_DUMMY_DECL' else 1)
        elif k=='if': st.append(VAL[x])
        elif k=='else': st[-1]=1-st[-1]
        else: st.pop()
        continue
    if all(st): out.append(l)
V='\n'.join(out); V=V.replace('#  define TOO_FAR 4096','#define TOO_FAR 4096'); V=re.sub(r' OF\(\((.*?)\)\);',r'(\1);',V,flags=re.S)
# debug statements
def nodebug(t):
    o=''; i=0
    for m in re.finditer(r'(?:(?<=\n)[ \t]*|(?<=[;{}])[ \t]*)?\b(Assert|Tracevv|Tracev|Trace|check_match)[ \t]*\(',t):
        if m.start()<i: continue
        if t[t.rfind('\n',0,m.start())+1:m.end()].lstrip().startswith(('#','/*','*')): continue
        d=1; k=m.end(); q=0
        while d: 
            c=t[k]
            if c=='"' and t[k-1]!='\\': q=1-q
            elif not q: d+=(c=='(')-(c==')')
            k+=1
        assert t[k]==';',t[m.start():k+20]; k+=1
        e=t.index('\n',k); tail=t[k:e].strip()
        if tail in('','\\') : k=e+1; a=t.rfind('\n',0,m.start(1))+1; assert t[a:m.start(1)].strip()=='',t[a:k]; o+=t[i:a]
        else: o+=t[i:m.start(1)]
        i=k
    return o+t[i:]
V=nodebug(V); V=re.sub(r'#\s*define check_match\(s, start, match, length\)\n','',V)
def proto(t):
    o=[]; i=0; rx=re.compile(r'^((?:local|int|uLong|void)\b[^;{}()=]*?)\b(\w+)\s*\(([\w, \n]*)\)\n((?:    [^\n;]*;[^\n]*\n)+)\{',re.M)
    def f(m):
        pre,n,args,dec=m.groups(); P={}
        for d in dec.split('\n'):
            d=re.sub(r'/\*.*','',d).strip()
            if not d: continue
            ty,rest=re.match(r'((?:const )?\w+) +(.*);',d).groups()
            for q in rest.split(','): q=q.strip(); s=q.startswith('*'); P[q.lstrip('*')]=ty+('* ' if s else ' ')+q.lstrip('*')
        A=[P[a.strip()] for a in args.split(',')]; h=pre.replace('ZEXPORT','__cdecl')+n+'('+', '.join(A)+')'
        return h+'\n{'
    return rx.sub(f,t)
V=proto(V)
# functions without a row
def drop(t,n):
    m=re.search(r'^(?:int|uLong) __cdecl '+n+r'\([^\n]*\)\n\{.*?\n\}\n',t,re.M|re.S); assert m,n
    a=m.start(); c=t.rfind('/* ====',0,a)      # its own comment in front, if nothing but that stands between
    if c>0 and t.find('*/',c)>0 and t[t.find('*/',c)+2:a].strip()=='': a=c
    return t[:a]+t[m.end():].lstrip('\n')
for n in ('deflateSetDictionary','deflatePrime','deflateParams','deflateBound','deflateCopy'): V=drop(V,n)
for n in ('deflateInit2_','deflateInit_','deflateReset','deflateEnd','deflate','adler32','crc32'): V=re.sub(r'(?<![\w.>"/])'+n+r'(?= ?\()','z_'+n,V)
DECL='''#define local static
#define FAR
#define GZIP
#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_STREAM_ERROR  (-2)
#define Z_DATA_ERROR    (-3)
#define Z_MEM_ERROR     (-4)
#define Z_BUF_ERROR     (-5)
#define Z_VERSION_ERROR (-6)
#define Z_DEFAULT_COMPRESSION (-1)
#define Z_FILTERED      1
#define Z_HUFFMAN_ONLY  2
#define Z_RLE           3
#define Z_DEFAULT_STRATEGY 0
#define Z_UNKNOWN       2
#define Z_DEFLATED      8
#define Z_NULL          0
#define ZLIB_VERSION    "1.2.1"
#define MAX_MEM_LEVEL   9
#define MAX_WBITS       15
#define DEF_MEM_LEVEL   8
#define PRESET_DICT     0x20 /* preset dictionary flag in zlib header */
#define MIN_MATCH       3
#define MAX_MATCH       258
#define LITERALS        256
#define INIT_STATE      42
#define BUSY_STATE      113
#define FINISH_STATE    666
#define max_insert_length  max_lazy_match

#ifdef __cplusplus
extern "C" {
#endif
/* zlib.h, zutil.h (the public names have the prefix z_, as with Z_PREFIX) */
int   __cdecl z_deflateInit2_(z_streamp strm, int level, int method, int windowBits, int memLevel, int strategy, const char* version, int stream_size);
int   __cdecl z_deflateReset(z_streamp strm);
int   __cdecl z_deflateEnd(z_streamp strm);
uLong __cdecl z_adler32(uLong adler, const Bytef* buf, uInt len);
uLong __cdecl z_crc32(uLong crc, const Bytef* buf, uInt len);
voidpf __cdecl zcalloc(voidpf opaque, unsigned items, unsigned size);
void  __cdecl zcfree(voidpf opaque, voidpf ptr);
extern const char* const z_errmsg[10]; /* indexed by 2-zlib_error */
#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]
#define ERR_RETURN(strm,err) \\
  return (strm->msg = (char*)ERR_MSG(err), (err))
#define zmemcpy memcpy
#define zmemzero(dest, len) memset(dest, 0, len)
#define ZALLOC(strm, items, size) \\
           (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

/* deflate.h */
#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}
#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)
void __cdecl _tr_init(deflate_state* s);
void __cdecl _tr_flush_block(deflate_state* s, charf* buf, ulg stored_len, int eof);
void __cdecl _tr_align(deflate_state* s);
void __cdecl _tr_stored_block(deflate_state* s, charf* buf, ulg stored_len, int eof);
#define d_code(dist) \\
   ((dist) < 256 ? _dist_code[dist] : _dist_code[256+((dist)>>7)])
extern const uch _length_code[];
extern const uch _dist_code[];
'''
h=open(ZL+'/deflate.h',encoding='latin1').read(); i=h.index('# define _tr_tally_lit'); DECL+=h[i:h.index('#else',i)].replace('# define','#define')+'\n'
HEAD=open(K+'head.txt').read()
V=V.replace('(uchf *)','(uch *)'); V=re.sub(r'\bFAR ','',V).replace('#define FAR\n',''); DECL=DECL.replace('#define FAR\n','')
V=V.replace('typedef block_state (*compress_func)','typedef block_state (__cdecl *compress_func)'); V=re.sub(r'\n{3,}','\n\n',V)
S=HEAD+lic+'#include <string.h>\n'+types+DECL+V.rstrip('\n')+'\n#ifdef __cplusplus\n}\n#endif\n'
o=K+'st/rebuild/src/compiled/00/c0/global_00c006a0_00c006a0.cpp'; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w',encoding='utf-8',newline='\n').write(S); print(len(S.split('\n')),'lines')
