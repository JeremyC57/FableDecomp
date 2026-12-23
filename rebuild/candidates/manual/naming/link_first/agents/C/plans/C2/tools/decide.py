"""decide.py: the standing name per input entry -> tmp/decide.json. L = landed name stands, U = used name stands, else the exact third name."""
import json
from common import *
D=inp();N={}
X='??1CEntityScriptBase@@UAE@XZ'
U=[6,29,30,35,39,42,57,59,64,70,71,72,73,76,82,83,84,85,86,95,96,101,104,106,113,118,119,120,121,123,125,126,127,133,139,144,146,149,156,175,180,181,194,197,749,750]+list(range(160,164))+list(range(167,171))+[173,174]+list(range(176,180))+list(range(182,186))+list(range(188,192))
U+=[48,1,2,21,22,27,43,44,45,52,67,68,102,159,164,171]
L=[4,7,11,13,14,16,17,24,25,26,28,31,32,36,37,40,41,46,50,51,55,56,58,60,61,62,63,65,66,69,74,75,77,81,87,88,89,91,97,98,99,103,105,107,108,114,115,122,124,134,135,136,137,138,140,141,142,143,145,147,148,150,151,152,153,154,155,157,158,165,166,186,187,192,193,198,199,200,201,371,744,745,746,751]
for i,d in enumerate(D):
    if d['addr']=='00f35b40':N[i]=X
for i in U:N[i]=D[i]['used']
for i in L:N[i]=D[i]['landed']
N[3]=D[2]['used'];N[38]=D[39]['used'];N[49]=D[48]['used'];N[195]=N[196]=D[194]['used'];N[33]=N[34]=D[33]['landed']
N[78]=D[78]['used'].replace('@@QAEXXZ','@@AAEXXZ')
li='V?$list@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@'
N[79]='?FindFurthestSpawnPoint@CQ_MinionCampScript@NScript@@QAE_NAB%sAAPBVCScriptThing@@AAM@Z'%li
N[80]='?GetRandomSpawnPoint@CQ_MinionCampScript@NScript@@QAEXAB%sAAVCScriptThing@@@Z'%li
N[90]='?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@AAVCScriptThing@@@@UAEXXZ'
for i in(116,117):N[i]=D[i]['used'].replace('@@QAEXXZ','@@AAEXXZ')
if os.path.exists(ME+'/tmp/P1.names.json'):
    m={r[0]:r[2] for r in json.load(open(ME+'/tmp/P1.names.json')) if r[0]!='-'}
    for i in(53,54,92,93,94,100,109,110,111,112,128,129,130,131,172):N[i]=m.get(D[i]['addr'],D[i]['used'])
u=lambda i:D[i]['used']
es=lambda s:s   # STLport 4.6 names of the two script maps, spelt like their landed siblings (0045106f / 004518b7 / 0042b587) and like the uses in 00CBFB7D
P2='U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@'
N[0]='??0?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@QAE@ABU01@@Z';N[5]=u(5);N[7]=N[6];N[9]=N[10]=u(9);N[15]=u(15);N[19]=N[20]=u(19);N[23]=u(23)
N[8]='??0?$_Rb_tree_base@%sV?$allocator@%s@2@@std@@QAE@ABV?$allocator@%s@1@@Z'%(P2,P2,P2)
N[18]='??0?$_Rb_tree@VCCharString@@%sU?$_Select1st@%s@3@U?$less@VCCharString@@@3@V?$allocator@%s@3@@std@@QAE@ABU?$less@VCCharString@@@1@ABV?$allocator@%s@1@@Z'%(P2,P2,P2,P2)
N[47]=u(47)
N[12]=u(12);N[747]=u(747);N[748]=u(748)   # 00CD2AFD assigns one value to each element (call 008ABD10): std::fill; 44-byte fill_n; copy_backward_ptrs has two pointer parameters
N[132]=D[132]['landed'];N.pop(751,None)   # 751: open, both names proven (folded pair)
json.dump(N,open(ME+'/tmp/decide.json','w'),indent=0)
miss=[i for i in range(len(D)) if i not in N];print('decided',len(N),'of',len(D),'left',miss)
if __name__=='__main__' and '-v' in sys.argv:
    for i in(53,92,93,175,181,156,80):print(i,N[i])
