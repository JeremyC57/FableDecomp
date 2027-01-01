"""var.py : wrong variants of the unit against the test of 00c00600 (one value or condition each); result logs/variants.txt"""
import sys,os,shutil; K=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.environ['KEEP']); from lib7 import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V; from pathlib import Path; import io,contextlib
U=open(K+'/st/rebuild/src/compiled/00/c0/global_00c006a0_00c006a0.cpp',encoding='utf-8').read(); wk=Path(K+'/var'); wk.mkdir(exist_ok=True)
T={a:open(glob.glob(K+'/st/rebuild/tests/00/c0/*_%s_test.cpp'%a)[0],encoding='utf-8').read() for a in('00c00600',)}
X=[('none','',''),
('putShortMSB 0x00C00600: low byte first','put_byte(s, (Byte)(b >> 8));\n    put_byte(s, (Byte)(b & 0xff));','put_byte(s, (Byte)(b & 0xff));\n    put_byte(s, (Byte)(b >> 8));'),
('flush_pending 0x00C00630: total_out not counted','    strm->total_out += len;\n',''),
('z_deflate 0x00C006A0: header without the check bits','header += 31 - (header % 31);','header += 30 - (header % 31);'),
('z_deflate 0x00C006A0: trailer written again','if (s->wrap > 0) s->wrap = -s->wrap;',';'),
('z_deflate 0x00C006A0: no BUF_ERROR for a second flush','flush <= old_flush','flush < old_flush'),
('z_deflate 0x00C006A0: full flush keeps the hash','if (flush == Z_FULL_FLUSH) {','if (flush == Z_FULL_FLUSH + 9) {'),
('z_deflateEnd 0x00C00AE0: busy stream gives Z_OK','return status == BUSY_STATE ? Z_DATA_ERROR : Z_OK;','return Z_OK;'),
('z_deflateEnd 0x00C00AE0: prev not freed','    TRY_FREE(strm, strm->state->prev);\n',''),
('read_buf 0x00C00D50: one byte less than there is room','if (len > size) len = size;','if (len >= size) len = size - 1;'),
('lm_init 0x00C00DD0: chain length of the nice length','= configuration_table[s->level].max_chain;','= configuration_table[s->level].nice_length;'),
('longest_match 0x00C00E60: chain never shortened','chain_length >>= 2;','chain_length >>= 0;'),
('longest_match 0x00C00E60: nice match not limited','if (len >= nice_match) break;','if (len > nice_match) break;'),
('longest_match_fast 0x00C00FD0: lookahead not looked at','return (uInt)len <= s->lookahead ? (uInt)len : s->lookahead;','return (uInt)len;'),
('fill_window 0x00C01090: prev not moved down','            p = &s->prev[n];\n','            p = &s->prev[n]; n = 1;\n'),
('fill_window 0x00C01090: match_start not moved','            s->match_start -= wsize;\n',''),
('deflate_stored 0x00C011A0: block size one less','max_block_size = s->pending_buf_size - 5;','max_block_size = s->pending_buf_size - 6;'),
('deflate_fast 0x00C013C0: no insert behind a match','if (s->match_length <= s->max_insert_length &&','if (s->match_length < s->max_insert_length &&'),
('deflate_slow 0x00C01750: TOO_FAR one less','> TOO_FAR)','>= TOO_FAR)'),
('deflate_slow 0x00C01750: last literal forgotten','    if (s->match_available) {\n        _tr','    if (0) {\n        _tr'),
('z_deflateReset 0x00C01B60: data type not set','    strm->data_type = Z_UNKNOWN;\n',''),
('z_deflateInit2_ 0x00C01F90: window of 256 kept','if (windowBits == 8) windowBits = 9;',';'),
('z_deflateInit2_ 0x00C01F90: gzip taken for zlib','windowBits -= 16;','windowBits -= 16; wrap = 1;'),
('z_deflateInit_ 0x00C021C0: memory level 9','MAX_WBITS, DEF_MEM_LEVEL,','MAX_WBITS, DEF_MEM_LEVEL + 1,'),
('configuration_table: level 2', '{4,    5, 16,    8', '{4,    5, 16,    9'),
('configuration_table: level 3', '{4,    6, 32,   32', '{4,    7, 32,   32'),
('configuration_table: level 5', '{8,   16, 32,   32', '{8,   16, 33,   32'),
('configuration_table: level 8', '{32, 128, 258, 1024', '{32, 128, 258, 1023'),
('configuration_table: level 9', '{32, 258, 258, 4096', '{31, 258, 258, 4096')]
def one(i):
    n,a,b=X[i]; t=U
    if i:
        c=t.count(a)
        if c<1: return n,'NOT FOUND',''
        t=t.replace(a,b,1)
    p=str(wk)+'/v%d.cpp'%i; open(p,'w',encoding='utf-8',newline='\n').write(t); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,p[:-4]+'.obj','/GS','/TC'],cwd=W,capture_output=True,text=True,env=dict(os.environ,C32X_TOOLSET=''))
    if r.returncode: return n,'COMPILE '+r.stdout[-300:],''
    out=[]; w2=Path(str(wk)+'/w%d'%i); w2.mkdir(exist_ok=True)
    for q in T:
        with contextlib.redirect_stderr(io.StringIO()): V.use_toolset(''); out.append(V.behaviour_of(T[q],q,q+'_TEST PASS',w2,V.env(),p[:-4]+'.obj'))
    shutil.rmtree(w2); return (n,)+tuple(out)
from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(2) as ex: L=list(ex.map(one,range(len(X)))); s='variant\ttest of 00c00600\n'+'\n'.join('\t'.join(x) for x in L)+'\n'; open(K+'/var/RESULT.tsv','w').write(s); print(s)
