import io,contextlib
_o=io.StringIO()
with contextlib.redirect_stdout(_o):
    import os;_cw=os.path.dirname(os.path.abspath(__file__))
    os.chdir(_cw)
    from pk4 import *
    os.chdir(_cw)
    import vm3
os.chdir(_cw)
import json
from vm3 import tm,by,spell,ps,own
from lib import BIND
out={}
def add(a,v,p,k,e1,e2,t,n):
    assert a not in out,a;out[a]=[a,v,p,k,e1,e2,t,n]
extra={'0x4d2570':'Element size is 28 (float + 24-byte CCameraTag); Ego_r gives no size for CCameraTag.',
 '0xbefc20':'Weak point: elements are 28 bytes, Ego_r CEngineTextureDecal is 24 (would give 32), so the retail decal is probably 20 bytes; T rests on the caller and the mapped callees.',
 '0x8701d0':'0x0086F600, which calls the same sort, is CExpressionSet::Add by Ego_r object order (landed as a CLongMapValue8 stand-in; NAME_FIXES), which confirms T.'}
for c in tm:
    for a,m in by[c]:
        a='%08x'%a if isinstance(a,int) else a
        s,k=spell(m,c);dsc=s not in ps
        add(a,'DESCRIPTIVE' if dsc else 'PROVEN',s,'caller' if dsc else 'pdb',
          'body is the CVectorMap %s shape (%ssort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x%08X, which fixes T; T from %s'%(m,'' if m=='Sort' else 'if(Dirty) ',c,tm[c][1]),
          tm[c][2]+('' if dsc else '; exact spelling is in a PDB name set'),
          'same shape in every CVectorMap instance; the sort callee 0x%08X separates them, and a scan of all .text finds exactly one Sort and at most one Update that call it'%c,
          'Old label and lookalike lead refuted. '+('Not in any PDB (the sound module is absent there); class CSoundBankRecord is itself the landed descriptive spelling (Insert 0x009937D0). ' if dsc else '')+extra.get(hex(c),'')+' Editor: member of CVectorMap (engine/CVectorMap.h), void, no arguments.')
D={0:('IsEqual','returns a==b'),1:('IsLess','returns a<b'),2:('IsKeyEqual','compares the key pointed to by arg 1 with item arg 2'),3:('IsKeyLess','key below item key')}
for a in R:
    inf=info(a);sl={s for _,s in inf};assert len(sl)==1,a
    s=sl.pop();v=[x for x,_ in inf];o={k:(t,n) for k,t,n in owner(v[0])}
    cls=re.match(r'\?TransferAllFrom@(\w+)@@',o.get(16,('',''))[1] or '')
    sib=('; the landed slot-16 sibling 0x%s spells the class %s, itself made up (no PDB/RTTI), so it is not class evidence; candidate if that class is approved: ?%s@%s@@UBEHPBX0@Z'%(o[16][0].upper(),cls.group(1),D[s][0],cls.group(1))) if cls else '; no landed sibling gives a usable class'
    add(a,'GENERATE','PKCTRList_%s_%s'%(D[s][0],a),'-',
      'slot %d of the libpk list tables %s; slot order from the pure base 0x012B1AB0 (rebuild/include/libpk/PKCTRList.h: 0 IsEqual, 1 IsLess, 2 IsKeyEqual, 3 IsKeyLess); body %s'%(s,' and '.join('0x%08X'%x for x in v),D[s][1]),
      'module: the unkeyed lists\' slots 2/3 (0x00C0A250) report "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h"; searched and absent: Ego_r, FableWin, Ego_d, symbol map, RTTI, GameCODA SDK libs and headers',
      'many identical bodies in libpk; only the table slot separates them, and it does not name the concrete list',
      'CChecksum::Compare lead refuted: virtual list comparator, ret 8, no use of ecx. Generated stem = base class file + slot role'+sib)
for a,cl,t in(('0057a253','CTCInventoryExperience','0124F11C'),('00619f30','CTCInventoryMap','01257A9C'),('0072dd10','CTCInventoryMagic','012668EC')):
    add(a,'PROVEN','?OnItemSelected@%s@@UAEXJAA_N@Z'%cl,'pdb','slot 33 of the RTTI class table 0x%s of %s; the body `*arg2 = 0; ret 8` fits (long, bool&)'%(t,cl),
     'slot 33 is OnItemSelected in the kin tables: CTCInventoryStats 0x005D8797, CTCInventoryAbilities 0x005FA39C, CTCInventory 0x00583E26, CTCInventoryClothing 0x005B48A2 (all map P1); Ego_r and FableWin hold OnItemSelected@%s at slot 37 of the same table, and UpdateMenuScrollButtonsItem shows the same shift of 4 (PDB slot 33, retail slot 29)'%cl,
     'same body in 0x0057A253, 0x00619F30, 0x0072DD10; each is in one class table only, which separates them','The CAND map name UpdateMenuScrollButtonsItem for this address is wrong: that is slot 29. Editor: virtual void member (long, bool&).')
F=[]
def dist(b):
    e='ABUinput_iterator_tag@0@@Z';assert b.startswith('??$__distance@') and b.endswith('0@0'+e),b
    return b.replace('??$__distance@','??$distance@',1)[:-len(e)]+'@Z'
ref=[s for s in BIND['0042a8bd'] if '??$__distance@' in s]
print('control: landed 0042b44a reproduced:',any(dist(s)==SELF['0042b44a'] for s in ref))
if not any(dist(s)==SELF['0042b44a'] for s in ref):print(ref,SELF['0042b44a'])
for a,c,er in(('00580133','0057f906','0058119b'),('005b1975','005b155a','005b27d6'),('005baeac','005ba9f9','005bbb34'),('005cbfc1','005cbe5d','005cc31b'),('005d847a','005d8218','005d8730')):
    b=next(s for s in BIND[c] if s.startswith('??$__distance@'))
    add(a,'PROVEN',dist(b),'std','STLport distance(first,last): passes its two arguments and the address of an empty tag local to 0x%s, whose landed binding (from _Rb_tree::erase 0x%s) is __distance of this iterator'%(c.upper(),er.upper()),
     'same shape as the landed 0x0042B44A ??$distance@.., which calls __distance 0x0042A8BD the same way; the iterator type is fixed by erase 0x%s, whose key/value types are landed%s'%(er.upper(),' and mapped (STD)' if er!='0058119b' else ''),
     'same body in all five GetCellBoundingBox rows and 0x0042B44A; the __distance callee separates them','GetCellBoundingBox lead refuted. Editor: __cdecl function template returning int, two const iterator& arguments; bind the callee under its real name (NAME_FIXES).')
    F.append((c,SELF.get(c,''),b,'landed binding from erase 0x%s, whose types are landed; body counts tree increments between two iterators'%er.upper()))
add('007bed10','PROVEN','?IsToDie@CTCShotDefinitionBase@NThingShot@@QBE_NXZ','pdb','+0x60 is DieOnFrame: Ego_r has it at +0x64, and the landed setters of the class show the same 4-byte shift (SetDecapitate +0x67, SetCanBeDeflected +0x68; Ego_r +0x6B, +0x6C); callee 0x0049D870 is CWorld::GetFrame (P3)',
 'object order: between OnKill 0x007BED00 (P1) and SetDecapitate 0x007BED40 (P2), as in Ego_r (0x007BDBD0, 0x007BDBE0, 0x007BDC00..)','no identical copy: the prologue scan of the image finds only this and 0x00923CB0, which differs (+0x34, je instead of jle)','Unreferenced, but the body is unique and the member offset ties it, so PROVEN rather than PLACED. Editor: change the __fastcall free function to a const member returning bool.')
add('00923cb0','PROVEN','?IsReadyToRise@CTCKrakenTentacle@@QBE_NXZ','pdb','body is `TickToRise != 0 && CWorld::GetFrame() > TickToRise`; +0x34 is CTCKrakenTentacle::TickToRise (Ego_r layout, offset 52); callee 0x0049D870 is CWorld::GetFrame (P3)',
 'sits right before OnAnimationLoaded@CCreatureAction_KrakenLowAttackInto 0x00923CD0 (P2); FableWin holds IsReadyToRise 0x02C610D0 in that same Kraken object','no identical copy: 0x007BED10 is the only near match (+0x60, jle) and belongs to CTCShotDefinitionBase','CTCShotDefinitionBase::IsToDie lead refuted. FableWin only (one PDB). Unreferenced, but the body is unique and the member offset ties it. Editor: const member of CTCKrakenTentacle (engine/CTCKrakenTentacle.h has TickToRise), returns bool.')
add('009e2540','PROVEN','?GFGetCycleCount@@YI_JXZ','pdb','no arguments; xor eax/xor edx/rdtsc into an 8-byte local, returned in edx:eax; the block recorded for FableWin GFGetCycleCount 0x02CDB3E0 in engine/GFGetCycleCount.h',
 'the next function after GFRecalibrateFastSubFrameTimer 0x009E24B0 (P1), which expands the identical block at 0x009E24D5; GFGetFastSubFrameTimer 0x009E1C70 does so at 0x009E1C73','no identical copy known: 0x00C52A80 differs (no xor of eax/edx) and is a GameCODA function','CPUAheadCounterCallback lead refuted: that returns void and takes a ulong. FableWin only (one PDB). Editor: engine/GFGetCycleCount.h models it, but its comments "out of line only in the debug build" and "0x009E2543 (CEngineDebug::CPUAheadCounterCallback)" need correcting.')
add('00c52a80','DESCRIPTIVE','?QueryCpuPerformanceCounter@CPerformanceMonitor@@AAE_KXZ','sdk','all 23 bytes match GameCODA CODAApi.lib PerformanceMon.obj ?QueryCpuPerformanceCounter@CPerformanceMonitor@@AAE_KXZ, one copy in the image',
 'the next functions 0x00C52AA0..0x00C52DA0 match SalCpuInfo.obj of the same library in order; no PDB holds the name','0x009E2540 differs (it clears eax and edx first)','CPUAheadCounterCallback lead refuted. SDK is one source, so descriptive. Editor: private non-static member returning unsigned __int64; libpk/ReadTimeStampCounter.h keeps the asm.')
for a,q,m,o_,t in(('00c3a700','00C39D30','00C39290','0xC','CInstanceFinalMessage'),('00c3a720','00C39F10','00C39450','0x14','CInstanceFormatMessage')):
    add(a,'GENERATE','OneShotMailbox_Construct_%s'%a,'-','constructor of a pair object: builds the one-shot queue at +0 (0x%s stores the PKCOneShotQueue table of %s), then the mailbox at +%s with (this, 1) (0x%s), returns this'%(q,t,o_,m),
     'the constructor 0x00C39130 expands the same two calls for its members; the parts report libpk\\PKCOneShotQueue.h (0x012B3350) and libpk\\PKCMailbox.h (0x012B3054); searched and absent: PDB sets, symbol map, RTTI, GameCODA SDK',
     'five copies 0x00C3A700, 0x00C3A720, 0x00C3A740, 0x00C3A760, 0x00C3A780; the queue and mailbox callees separate them','CThingNoiseDef::Transfer lead refuted. The pair class has no name in any source and a ??0 spelling would need an invented class, so the stem is behaviour only.')
a='00993a30';r=out[a]
r[2]='?Update@?$CVectorMap@JVCRegisteredBank@CASoundManager@@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@@QAEXXZ'
r[5]='the landed LowerBound 0x00992290 of the same sound-manager map uses this value class; coordinator ruling 2026-12-21'
r[7]='Old label and lookalike lead refuted. Descriptive: CRegisteredBank is in no PDB name set, Ego_r layout or string. It replaces the stand-in CSoundBankRecord (Insert 0x009937D0 and kin); GEN5 respells that family in one kit and takes this row. Editor: member of CVectorMap, void, no arguments.'
out['00870250'][7]+=' GEN5 respells the CLongMapValue8 neighbours in one kit and takes this row.'
out['00befca0'][7]+=' Do not change the shared CEngineTextureDecal header to fit the size without a separate check.'
rows=[l.split('\t')[0] for l in open('ROWS.tsv').read().split('\n')[1:] if l]
print('diff',set(rows)^set(out))
with open('PROPOSALS.tsv','w',encoding='utf-8') as f:
    f.write('address\tverdict\tproposed\tkind\tevidence1\tevidence2\ttwins\tnote\n')
    for a in rows:
        assert not any('\t' in x or '\n' in x for x in out[a]);f.write('\t'.join(out[a])+'\n')
json.dump(F,open('dist_fix.json','w'));print(len(out))
