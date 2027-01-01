"""var.py : wrong variants of the unit against the tests of 00c057d0 and 00c04f90 (one value or condition each); result logs/variants.txt"""
import sys,os,shutil; K=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.environ['KEEP']); from lib7 import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V; from pathlib import Path; import io,contextlib
U=open(K+'/st/rebuild/src/compiled/00/c0/global_trflushblock_00c057d0.cpp',encoding='utf-8').read(); wk=Path(K+'/var'); wk.mkdir(exist_ok=True)
T={a:open(glob.glob(K+'/st/rebuild/tests/00/c0/*_%s_test.cpp'%a)[0],encoding='utf-8').read() for a in('00c057d0','00c04f90')}
X=[('none','',''),
('init_block 0x00C03EE0: end code not counted','s->dyn_ltree[END_BLOCK].Freq = 1;','s->dyn_ltree[END_BLOCK].Freq = 0;'),
('pqdownheap 0x00C03F50: ties not broken by depth','tree[n].Freq == tree[m].Freq && depth[n] <= depth[m]','tree[n].Freq == tree[m].Freq && depth[n] < depth[m]'),
('gen_bitlen 0x00C04020: overflow moves one leaf less','s->bl_count[bits+1] += 2;','s->bl_count[bits+1] += 1;'),
('gen_codes 0x00C05230: one code length too few','bits <= MAX_BITS; bits++) {\n        next_code','bits < MAX_BITS - 2; bits++) {\n        next_code'),
('build_tree 0x00C052C0: depth of the smaller son','s->depth[n] >= s->depth[m]','s->depth[n] <= s->depth[m]'),
('scan_tree 0x00C04260: run of 6 after an equal length','s->bl_tree[REPZ_3_10].Freq++;','s->bl_tree[REPZ_11_138].Freq++;'),
('send_tree 0x00C04340: short zero run in 2 bits','send_bits(s, count-3, 3);','send_bits(s, count-3, 2);'),
('build_bl_tree 0x00C054C0: last code not looked at','max_blindex = BL_CODES-1;','max_blindex = BL_CODES-2;'),
('send_all_trees 0x00C04850: lengths in 4 bits','.Len, 3);','.Len, 4);'),
('compress_block 0x00C04B70: distance not less one','dist--; /* dist is now','/* dist is now'),
('set_data_type 0x00C04F90: end of the text range','while (n < 128)','while (n < 129)'),
('bi_flush 0x00C05040: a full buffer is kept','if (s->bi_valid == 16) {','if (s->bi_valid == 15) {'),
('bi_windup 0x00C050C0: eight bits take two bytes','if (s->bi_valid > 8) {','if (s->bi_valid > 7) {'),
('copy_block 0x00C05130: second word not inverted','put_short(s, (ush)~len);','put_short(s, (ush)len);'),
('_tr_init 0x00C051C0: bit buffer not cleared','    s->bi_buf = 0;\n',''),
('_tr_stored_block 0x00C05530: last block not marked','(STORED_BLOCK<<1)+eof','(STORED_BLOCK<<1)'),
('_tr_align 0x00C055D0: no second empty block','s->bi_valid < 9) {','s->bi_valid < 0) {'),
('_tr_flush_block 0x00C057D0: header of a stored block forgotten','if (stored_len+4 <= opt_lenb','if (stored_len <= opt_lenb'),
('table static_dtree: last code','{{ 7},{ 5}},{{23},{ 5}}','{{ 7},{ 5}},{{22},{ 5}}'),
('table bl_order: two places changed','4,12,3,13,2,14,1,15}','4,12,3,13,2,14,15,1}'),
('table base_dist: last value','16384, 24576','16384, 24575')]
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
L=[one(i) for i in range(len(X))]; s='variant\ttest of 00c057d0\ttest of 00c04f90\n'+'\n'.join('\t'.join(x) for x in L)+'\n'; open(K+'/var/RESULT.tsv','w').write(s); print(s)
