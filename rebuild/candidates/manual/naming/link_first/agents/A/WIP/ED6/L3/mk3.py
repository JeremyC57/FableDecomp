"""mk3.py : ADDR.tsv lines of kit C_ONE_LEFT3 (address, name that stays, evidence, rows); repeatable"""
import os
S=os.environ['S']; K='C_ONE_LEFT3'; d='w/LEFT3'; rows=open(d+'/rows').read().split(); O=S+'/wt_ed2/rebuild/oracles/'
SE={l.split('\t')[0]:l.split('\t')[1] for l in open(O+'self_symbols.tsv',encoding='latin1') if l.count('\t')}; E='UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@'
LB='?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z'
st='STLport 4.6 template text; the callers already use it'
A=[('0040f020',LB,'engine/CVectorMap.h; about 2,400 landed objects call it by this name','006d6870 00911d90 0093e090 009357f0'),('004292c0',SE['004292c0'],st,'00429cfb'),
('00429cfb','??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ',st,'00429cfb'),
('00450e3a',SE['00450e3a'],st,'00477428'),('0045efe5','??$__uninitialized_copy@PBMPAM@std@@YIPAMPBM0PAMABU__true_type@0@@Z',st,'00477428'),('00477428','??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z',st,'00477428 004773f1 0045702e'),
('004774d6',SE['004774d6'],st,'004773f1'),('00514160',SE['00514160'],st,'00518c00 00518c90 00afe4b0 00afe5c0 0051c110'),('0051c110','?_M_insert_overflow@?$vector@'+E+'V?$allocator@'+E+'@std@@@std@@IAEXPA'+E+'ABU34@ABU__false_type@2@I_N@Z',st,'0051c110 0051c800'),
('0059299d',SE['0059299d'],st,'0055e7f0 006e60f0 007334f0'),('00c3d090','?SetError@CCodaContext@@QAEXH@Z','GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj; the callers already use it','00c3d090')]
L=[l for l in open('ADDR.tsv') if l.rstrip('\n').split('\t')[-1]!=K]
for a,n,e,r in A: assert n and set(r.split())<=set(rows),(a,n,set(r.split())-set(rows)); L.append('\t'.join((a,'B',n,e,'',r,'-','-','ready',K))+'\n')
open('ADDR.tsv','w').writelines(L); print(len(rows),'rows',len(A),'addresses')
open(d+'/flags','w').write(''.join('%s\t/O2 /Oy /W3 /EHsc\n'%a for a in ('00c3d090','00c3da00')))
