"""mksrc.py : the unit 0x005A04F7 and the 50 thin rows of C_TRADE_1, out of min/final.cpp (code) and the comment heads of the landed rows"""
import os,re,glob,sys,textwrap,subprocess
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_TRADE_1/'; D=K+'st/rebuild/src/compiled/'; UH='00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp'
t=open(K+'min/final.cpp',encoding='latin1').read(); rd=lambda p: subprocess.run(['git','-C',W,'show','HEAD:rebuild/src/compiled/'+p],capture_output=True,check=True).stdout.decode('utf8','replace')
P={}
for f in glob.glob(W+'rebuild/src/compiled/0*/*/*.cpp'): P[f[-12:-4]]=f.split('/compiled/')[1]
parts=re.split(r'(?m)^// (00[0-9a-f]{6})\n',t); HEAD=parts[0]; B=dict(zip(parts[1::2],parts[2::2])); ORDER=parts[1::2]
SIZE=dict(x.split(':') for x in '005a04f7:9469 005a94bd:1482 0059c6b0:45 005a30a1:917 0059c6dd:51 0059c710:55 0059c747:29 0059b6f4:35 0059d9ad:21 005a3436:331 005a3581:435 005aecc0:2446 005af64e:2992 0059b79a:897 005a3734:1811 005ae972:108 005ac0ee:16 005ac0fe:16 005ac10e:3532 005a4cdd:3668 005a5b31:3128 005aceda:1067 005a6769:1336'.split())
LINE={a:l.split('\t')[0] for l in open(os.environ['KEEP']+'/trade/PLAN.tsv',encoding='latin1') for a in ORDER if len(l.split('\t'))>1 and a in l.split('\t')[1]}
exec(open(K+'texts.py').read())
def paras(a):
    """the landed head: [(key, lines)]"""
    r=[]
    for l in rd(P[a]).split('\n'):
        if l.startswith('#') or re.match(r'[A-Za-z]',l): break
        if not l.startswith('//'): continue
        m=re.match(r'// ?([A-Z][A-Za-z ]*?)(?: \([^)]*\))?:',l)
        if m or not r or not l.startswith('//  '): r.append([m[1] if m else '',[l]])
        else: r[-1][1].append(l)
    return r
def facts(a,keys=('Callees','Callers')):
    o=[]
    for k,ls in paras(a):
        if k in keys: o+=ls
    return o
STR='0121a935:01228f25 0121a952:01228f2f 0121a96f:01228f39 0121a98c:01228f43 0121a9a9:01228f4d 0121a9c6:01228f57 0121a9e3:01228f61 0121aa00:01228f6b 0121aa1d:01228f75 0121aa3a:01228f7f 0121aa57:01228f89 0121aa74:01228f93 0121aa91:01228f9d 0121aaae:01228fa7'.split()
def sdef(a):
    s=rd(P[a]); m=re.search(r'(?m)^CCharString (\w+)\("([^"]*)", -1\);\s*// 0x(\w+)',s); e=re.search(r'\(0x(0100E\w+)\)',s)[1]; f=re.search(r'FableWin\.pdb\s*(?://\s*)?\(0x(\w+)\)',s); return m[1],m[2],m[3],e,(f[1] if f else None)
SD=[(x[:8],x[9:])+sdef(x[:8]) for x in STR]
wrap=lambda s,ind='//   ': '\n'.join('//'+l for l in textwrap.fill(' '.join(s.split()),158,initial_indent=' ',subsequent_indent='   ').split('\n'))+'\n'
NAME={a:re.search(r'(CTCInventoryTrade::\w+)\(',B[a])[1] for a in ORDER}; LEAF={a:re.search(r'//\s*Leaf:\s*(\S+)',rd(P[a]))[1] if re.search(r'//\s*Leaf:\s*(\S+)',rd(P[a])) else '?OpenActualBuyInventoryPC@CTCInventoryTrade@@QAEXXZ' for a in ORDER}
TOP="""// tc_inventory_trade.cpp, part 1: 23 functions of the trade screens and the fourteen name strings of the file. The file starts with the head of its first function.
// CTCInventoryTrade::ConstructNormalShopList: see the comment at the function.
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A04F7, 9469 bytes; compiled for size.
// Unit: FableWin.pdb has these functions in one object, tc_inventory_trade.obj, with the line numbers that stand below behind each address; the order here is that
//   of the lines. The 23 functions stand between 0x0059B6F4 and 0x005B01FD in Fable.exe. Their rows, and the 28 rows of the start-up and exit functions of the
//   strings, include this file and have no code of their own. The other functions of the source file still have files of their own.
// The bodies matter to each other: InitialiseBuyableItems, GetMenuBranchFromDefIndex and GetCategoryIndexForTradeType are called by other functions of this file,
//   and VC7.1 uses what it knows of a body in the same file. What that decides stands at the functions.
// Names: every function has the name and class that Ego_r.pdb and FableWin.pdb give it. g_TradeTypeCategories 0x0137CCDC and its type are described, no PDB has them.
// Switches: each FABLE_RETAIL_ line below is needed; without it a function of this file is no longer equal to Fable.exe or the file does not compile.
"""%LEAF['005a04f7']
if __name__=='__main__' and 'facts' not in sys.argv:
    h=HEAD; h=h.replace('#include "fable_assert.h"\n','#include "fable_assert.h"      // not used here by name; the headers below look for its macros\n')
    a=h.index('namespace {\nCCharString'); b=h.index('}',a)+1
    s='// The names of the subtitles and entries. Ego_r.pdb, FableWin.pdb and the Test PDB of the 360 edition have them in this order, in an unnamed namespace; so do the\n// start-up functions 0x0121A935 to 0x0121AAAE, which make them, and the exit functions 0x01228F25 to 0x01228FA7.\nnamespace {\n'+''.join('CCharString %-34s // 0x%s\n'%('%s("%s", -1);'%(n,l),o) for _,_,n,l,o,_,_ in SD)+'}'
    u=TOP+h[:a]+s+h[b:].replace('extern CTradeTypeCategory g_TradeTypeCategories[2];','extern CTradeTypeCategory g_TradeTypeCategories[2];      // 0x0137CCDC: { 11, 0 }, { 12, 1 }')
    for r in ORDER:
        u+='\n'+wrap('0x%s, line %s: %s.'%(r.upper(),LINE[r],TITLE[r]))+(wrap('Shape: '+SHAPE[r]) if r in SHAPE else '')+B[r].strip('\n')+'\n'
    u=u.replace('    // Keep the wanted category totals tied to the inventory screen counters.\n','    // through references: with the members written out the function is not the one of Fable.exe\n')
    os.makedirs(D+'00/5a',exist_ok=True); open(D+UH,'w',encoding='utf8').write(u)
    INC='// Option S thin row: the function stands in the unit 0x005A04F7 of the same source file, included below; no code of its own.\n#include "../src/compiled/%s"\n'%UH
    CL=[(r' \(in this TU, below\)',''),(r' \(both emitted in\n//   this TU, below\)',''),(r' \(NF34: was spelled IsBuyable\)',''),(r'; was bound\n//   as the pointer form [^)]*\)',')'),(r' \(matched,\n//   this chunk\)',''),(r'(?<!un)landed ','')]
    for r in ORDER[1:]:
        f='\n'.join(facts(r,('Callees','Callers'))); 
        for x,y in CL: f=re.sub(x,y,f)
        if r in('005ac0ee','005ac0fe','0059c747','0059b79a','005ae972'): f=''
        o=wrap('%s() -- %s'%(NAME[r],TITLE[r]))+'// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes; compiled for size.\n// Name: Ego_r.pdb and FableWin.pdb, line %s of tc_inventory_trade.cpp.\n'%(LEAF[r],r.upper(),SIZE[r],LINE[r])+(f+'\n' if f else '')+INC
        os.makedirs(D+P[r][:5],exist_ok=True); open(D+P[r],'w',encoding='utf8').write(o)
    for k,(x,y,n,l,o,e,w) in enumerate(SD):
        for r,lf,tx in ((x,'_$E%d'%(3*k+1),'start-up function of %s: makes the string "%s" at 0x%s and registers the exit function 0x%s'%(n,l,o,y.upper())),(y,'_$E%d'%(3*k+2),'exit function of %s 0x%s, registered by the start-up function 0x%s: ends the string'%(n,o,x.upper()))):
            os.makedirs(D+P[r][:5],exist_ok=True)
            nm='dynamic initializer' if r==x else 'dynamic atexit destructor'
            open(D+P[r],'w',encoding='utf8').write(wrap(tx)+'// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n'%(lf,r.upper(),29 if r==x else 10)+"// Name: `%s for '`anonymous namespace'::%s'' in Ego_r.pdb and FableWin.pdb. The _$E number is the compiler's count in this file.\n"%(nm,n)+INC)
    print(len(ORDER),len(SD),'rows; unit',u.count('\n'),'lines')
if __name__=='__main__' and 'facts' in sys.argv:
    for a in ORDER: print('==',a); print('\n'.join(facts(a,('Callees','Callers','Layout','String'))))
