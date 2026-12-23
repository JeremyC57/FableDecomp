exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
I='CThingFilter_IsAnAlly'
oracle([('006a7a40',I+'::operator()'),('007f59c0','CTCTargetingBase::OnInitialActivate'),('008039a0','CTCTargetingPlayer::IsTargetedThingInRange'),('00806990','std::__push_heap'),('00807520','std::__adjust_heap'),
('008081b0','std::__pop_heap'),('0080b4f0','std::sort'),('008183e0','std::__insertion_sort'),('00818c20','std::sort')])
P='Ego_r.pdb and FableWin.pdb name the member (README)'; T='an STLport template instance (README)'
import re
C=open('LANEROOT/p9_b6/wt2/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def mod(a): return re.search(r"Module = '([^']*)'",C[C.index("Address = '%s'"%a):])[1]
catalog([('006a7a40',mod('006a7a40'),I,P),('007f59c0','CTCTargetingAI','CTCTargetingBase',P)]+[(a,'_global','std',T) for a in ('00806990','00807520','008081b0','0080b4f0','008183e0','00818c20')])
findings2([l.split('\t')[0] for l in open('LANEROOT/p9_b6/k66/HAND.tsv').read().split('\n')[1:] if l],{})
logs('k66/OUTDIFF.txt')
diffcopy('k66')
