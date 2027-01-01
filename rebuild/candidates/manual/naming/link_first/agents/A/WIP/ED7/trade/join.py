"""join.py OUT.cpp [+SWITCH|-SWITCH ..] : trial unit of tc_inventory_trade.cpp out of the landed rows (base: 005a94bd's head part)"""
import sys,re,glob,os
W=os.environ['W']+'/rebuild/src/compiled/00/'; o=sys.argv[1]; M=sys.argv[2:]
T={p[-12:-4]:open(p,encoding='latin1').read().replace('\r','') for p in glob.glob(W+'5[9a]/CTCInventoryTrade_*.cpp')}
def body(a,name):
    t=T[a]; m=[x for x in re.finditer(r'^(?!//|\s)[^\n;]*CTCInventoryTrade::%s\('%name,t,re.M) if '{' in t[x.start():x.start()+600]]
    assert m,(a,name); i=m[0].start(); j=t.index('\n}\n',i)+3 if '\n}\n' in t[i:] else t.index('\n}',i)+2
    t=t.replace('(EInventoryCategoryIdentifier)','(NInventory::EInventoryCategoryIdentifier)'); t=re.sub(r'(?<![\w:])(INVENTORY_CATEGORY_IDENTIFIER_\w+)',r'NInventory::\1',t); i=t.index('CTCInventoryTrade::'+re.search(r'\w+',name.replace('\\b','')).group(0)+('' if '\\w' in name else '('),0) if 0 else re.search(r'^(?!//|\s)[^\n;]*CTCInventoryTrade::%s\('%name,t[max(0,i-2000):],re.M).start()+max(0,i-2000); j=t.index('\n}\n',i)+3 if '\n}\n' in t[i:] else t.index('\n}',i)+2
    r='// '+a+'\n'+re.sub(r'^inline ','',t[i:j])
    return '#pragma optimize("y",on)\n'+r+'\n#pragma optimize("y",off)\n' if (a in('005a4cdd','005a5b31','005ac10e') or name=='ConstructNormalShopList') and not os.environ.get('NOY') else r
ORDER=[('005a04f7','GetMenuBranchFromDefIndex'),('0059d9ad',r'Reset\w+'),('005a04f7','ConstructNormalShopList'),('005aceda','InitialiseBuyableItems'),('005a4cdd','ConstructActualSellInventoryPC'),('005a5b31','ConstructActualWantedInventoryPC'),('005a6769','ConstructNormalShopListPC'),('005a94bd','OpenInventory'),('005ac10e','ConstructActualBuyInventoryPC'),('005aceda','ConstructActualInventoryPC'),('005ae972','OpenActualBuyInventoryPC')]
ORDER+=[tuple(x.split(':')) for x in os.environ.get('EXTRA','').split()]; ORDER.sort(key=lambda q:{'GetMenuBranchFromDefIndex':'0059b79a'}.get(q[1],q[0]) if q!=('005aceda','InitialiseBuyableItems') else '005a30a1')
b=T['005a94bd']; head=b[:b.index('void CTCInventoryTrade::OpenInventory()')]
head=head[:head.rindex('#pragma optimize("y",off)')]
D=set()
for a,_ in ORDER: D|=set(re.findall(r'^#define (FABLE_RETAIL_CTCINVENTORYTRADE\w*|FABLE_RETAIL_CTCSHOP\w*|FABLE_RETAIL_CTCINVENTORYITEM\w*|FABLE_RETAIL_CTCINVENTORYBASE\w*|FABLE_RETAIL_CPLAYER\w*|FABLE_RETAIL_NUI\w*)',T[a],re.M))
D|={x[1:] for x in M if x[0]=='+'}
for q in os.environ.get('EXTRA','').split() if os.environ.get('MORE') else []: D|={x for x in re.findall(r'^#define (FABLE_RETAIL_\w+)',T[q.split(':')[0]],re.M) if 'STLP' not in x}
have=set(re.findall(r'^#define (\w+)',head,re.M)); add=sorted(D-have)
head=''.join('#define %s\n'%x for x in add)+head
for x in M:
    if x[0]=='-': head=re.sub(r'^#define %s\b.*\n'%x[1:],'',head,flags=re.M)
inc=set(re.findall(r'#include "([^"]+)"',head)); more=[]
for a,_ in ORDER:
    for h in re.findall(r'^#include "([^"]+)"',T[a],re.M):
        if h not in inc and not h.startswith('..'): inc.add(h); more.append(h)
head+=''.join('#include "%s"\n'%h for h in more)
head+='''using namespace NUISystem;
using NGameText::CDataBank;
CWideString FABLE_FASTCALL GFIntToWideString(long value);
namespace { extern CCharString WEAPONS_SUBTITLE, CLOTHES_SUBTITLE, ITEMS_SUBTITLE, CATEGORY_CHILD_SELL_LIST_STRING, BUY_SUBTITLE, SELL_SUBTITLE, WANTED_SUBTITLE; }
'''
i=b.index('template<> inline bool CDefClassBase::GetSubDef<CHeroTitleDef>'); head+='#pragma optimize("s",on)\n'+b[i:b.index('\n}\n',i)+3]
i=b.index('template <class T> bool CBasicString<T>::operator==(const T* text) const'); head+=b[i:b.index('\n}\n',i)+3]
head+=('' if os.environ.get('ALLY') else '#pragma optimize("y",off)\n')+'#pragma optimize("s",on)\n'
open(o,'w').write(head+re.sub(r'(Get|Peek)TC\((?:NInventory::)?TCI_\w+, *',r'\1TC(','\n'.join(body(a,n) for a,n in ORDER))+'\n#pragma optimize("sy",on)\n')
print('added switches',add); print('added headers',more)
