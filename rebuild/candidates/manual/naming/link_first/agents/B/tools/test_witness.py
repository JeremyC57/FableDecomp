"""test_witness.py CHECKOUT respell_batch.py : definer_check's five cases on made-up tables (respell_batch_witness.patch)"""
import sys,os,types,shutil,collections
sys.path[:0]=[sys.argv[1]+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch']
src=open(sys.argv[2]).read(); i=src.index('def definer_check('); j=src.index('\ndef leafeq_plan(')
def run(orph,B,tab,tch,ok):
    w=os.path.abspath('_t_witness') if not os.getcwd().endswith('_t_witness') else os.getcwd(); shutil.rmtree(w,ignore_errors=True); os.makedirs(w+'/rebuild/oracles'); os.makedirs(w+'/out'); os.chdir(w)
    open('rebuild/oracles/reloc_bindings.tsv','w').write('symbol\ttarget\taddress\n'+''.join('%s\t%s\t%s\n'%x for x in tab)); open('rebuild/oracles/self_symbols.tsv','w').write('h\n')
    def sh(cmd):
        open(cmd[3]+'/ORPHANS.tsv','w').write('symbol\trow\tuse\tverdict\n'+''.join('\t'.join(o)+'\n' for o in orph)); return types.SimpleNamespace(stdout='',stderr='')
    import re
    g=dict(os=os,re=re,sys=sys,shutil=shutil,collections=collections,sh=sh,KT='.'); exec(src[i:j],g)
    b=open('rebuild/oracles/reloc_bindings.tsv').read(); r=g['definer_check'](tch,ok,'out',B,{x[:2] for x in tab}); assert open('rebuild/oracles/reloc_bindings.tsv').read()==b; return r
X='?_Push_heap@@YIXPAUSPair@@@Z'; tab=[(X,'004cb640','004cbed0')]; d=[('delete',X,'004cb640','004cbed0','n')]
print('1 other address      ',[r[:4] for r in run([(X,'004d04f0','references','ORPHAN')],{(X,'004cb640'):{'004cbed0'},(X,'004cfd80'):{'004d04f0'}},tab,d,{'004cbed0'})])
print('2 definer only       ',[r[:4] for r in run([(X,'004d04f0','defines','ORPHAN')],{(X,'004cb640'):{'004cbed0'}},tab,d,{'004cbed0'})])
print('3 mixed: binder wins ',[r[:4] for r in run([(X,'004d04f0','references','ORPHAN'),(X,'00500000','references','ORPHAN')],{(X,'004cb640'):{'004cbed0','00500000'},(X,'004cfd80'):{'004d04f0'}},tab,d,{'004cbed0'})])
print('4 line exists already',[r[:4] for r in run([(X,'004d04f0','references','ORPHAN')],{(X,'004cfd80'):{'004d04f0'}},tab+[(X,'004cfd80','00600000')],d,{'004cbed0'})])
print('5 unknown to census  ',[r[:4] for r in run([(X,'004d04f0','references','ORPHAN')],{},tab,d,{'004cbed0'})])
