import os,re,glob
D=os.environ['L']+'/kit_E2_GETSUBDEF_2/'; os.chdir(os.environ['W'])
H='005130a0 0059350c 005bade1 005b1e5a'.split()
R=H+'005d9320 005af64e 005b0aac 005b4eba 005bd82e 005bf654 005d94b0 00646dbd 006bffd0 006d7960 0071ce80 00772250 00773950 00773e10 00774100 007744a0 007f4e80 007f4f40 007f4f80 008a1360 00927f30 0094bb20'.split()
ss={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); ss.setdefault(q[0].lower(),q[1])
f=open(D+'E2_GETSUBDEF_2.tsv','w'); m=open(D+'MODEL.tsv','w'); f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); m.write('row\tedit\n')
import subprocess
def leaf(a):
    t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read(); m=re.search(r'^// Leaf: (\S+)',t,re.M); return m and m[1]
new={'007f4f40':'?GetSellersBanter@CTCStockItem@@QAEKXZ'}
for a in sorted(R):
    h=a in H; f.write('\t'.join([a,'RS4 HOME' if h else 'RS4 COPY','home' if h else 'copy','home' if h else 'caller','row_edit',new.get(a,ss.get(a) or leaf(a)),a,'-'])+'\n')
    m.write(a+'\t'+('RS4 HOME: explicit specialization on local stand-ins -> instance of the shared template (pick-any)' if h else ('names: the PDB names of the two CTCInventoryItem statics; shared headers' if a=='005d9320' else 'RS4 COPY: GetSubDef copies = the retail homes; shared headers'))+'\n')
    

P='?AIAction_SpeakAISpeechToTarget@CAIStateGroupBase@@'
X='V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$CIntelligentPointer@$$CBVCThing@@@@K_NJ@Z'
I='@CTCInventoryItem@@'
hand=[('0094bb20',P+'QAEJJ'+X,P+'IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@'+X,'009812c0'),
('00773e10','?SetStockState@CTCShop@@QAEXJ@Z','?SetStockState@CTCShop@@QAEXW4ESTOCK_STATE@1@@Z','00773c00'),
('005bf654','?GetCategoryIdentifier@CTCInventoryItem@@QBEJXZ','?GetInventoryCategory@CTCInventoryItem@@QBEJXZ','005d91f0'),
('005d94b0','?s_CachedDefIndex'+I+'2JA','?MostRecentDefIndexCached'+I+'0JA','013b8bc8'),
('005d94b0','?s_CachedThingDef'+I+'2V?$CDefPointer@$$CBVCThingBaseDef@@@@A','?MostRecentThingDef'+I+'0V?$CDefPointer@$$CBVCThingBaseDef@@@@A','013b8c14'),
('005d9320','?s_CachedDefIndex'+I+'2JA','?MostRecentDefIndexCached'+I+'0JA','013b8bc8'),
('005d9320','?s_CachedThingDef'+I+'2V?$CDefPointer@$$CBUCThingDef@@@@A','?MostRecentThingDef'+I+'0V?$CDefPointer@$$CBVCThingBaseDef@@@@A','013b8c14'),
('007f4f40','?GetSellersBanter@CTCStockItem_Methods@@QAEKXZ','?GetSellersBanter@CTCStockItem@@QAEKXZ','007f4f40')]
open(D+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in hand))
