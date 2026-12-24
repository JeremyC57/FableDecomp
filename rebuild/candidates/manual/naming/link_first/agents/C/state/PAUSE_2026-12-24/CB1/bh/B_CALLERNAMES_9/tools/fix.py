exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
import re
C=open(W2+'../build_candidates.ps1',encoding='utf-8-sig').read()
def mod(a): return re.search(r"Module = '([^']*)'",C[C.index("Address = '%s'"%a):])[1]
S='an STLport template instance (README)'
V='std::vector<CDefPointer<const CHeroAbilityDef>>'; SC='std::_Rb_tree<EClothingSuitPart, std::pair<const EClothingSuitPart, bool>, ...>'; SP='std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent *>, ...>'
A='std::vector<std::pair<unsigned long, CAnimationEntry>>'
oracle([('005bacec',SC+'::_M_lower_bound'),('005e3c60',A+'::resize'),('005f83d7',V+'::_M_allocate_and_copy'),('005f8c1f',SP+'::_M_create_node'),('005f9f37',V+'::_M_clear')])
catalog([('005bacec',mod('005bacec'),SC,S),('005f8c1f',mod('005f8c1f'),SP,S),('005f9f37',mod('005f9f37'),V,S)])
findings2([l.split('\t')[0] for l in open('LANEROOT/p9_b6/k75/HAND.tsv').read().split('\n')[1:] if l],{})
logs('k75/OUTDIFF.txt')
selfleaf([])
diffcopy('k75')
