import sys,struct,re,subprocess
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r'); sys.dont_write_bytecode=True; sys.argv=['x']
import vt
T='''00459102 CThingObjectDef 01234e94
00454d9e CThingHolySiteDef 012331fc
00454df4 CThingMarkerDef 01233264
00454f32 CThingVillageDef 01233334
00454f7c CThingPhysicalSwitchDef 0123339c
00670f70 CThingCreatureDef 0125b2dc
004550ac CInventoryDef 01233404
00455da3 CCombatTypeDef 01233744
004560e1 CHeroStatsDef 012339dc
00456964 CExpressionDef 01233d1c
00456f09 CVillagerInteractionsDef 01233f24
004570d3 CSpecialAbilitiesBattleChargeDef 012340c4
00457178 CSpecialAbilitiesMultiStrikeDef 0123412c
00457776 CSpecialAbilitiesPhysicalShieldDef 0123439c
004578de CSpecialAbilitiesDrainLifeDef 01234404
00457973 CSpecialAbilitiesHealLifeDef 0123446c
00457a83 CSpecialAbilitiesTurncoatSpellDef 0123453c
00458033 CSpecialAbilitiesDivineWrathDef 0123487c
004581f8 CSpecialAbilitiesUnholyPowerDef 012348e4
00458413 CSoundDef 012349b4
00458573 CArmourDef 01234aec
00471f60 COpinionDeedReactionDef 012361dc
00459a6f CBrainDef 0123520c
00459537 CThingGroupDef 01234f8c
00f29d00 CCutsceneDef 012fb6e0
00456f71 COpinionPersonalityDef 01233f8c
00459bb6 CPlayerGuiDef 012352dc'''
self={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
P=[set(x for l in open('ghidra_out/'+f,errors='replace') for x in l.rstrip('\n').split('\t')) for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv')]
def by(a,n):
    o=b''
    while len(o)<n: o+=struct.pack('<I',vt.rd(a+len(o)))
    return o[:n]
for l in T.split('\n'):
    r,c,t=l.split(); g=vt.rd(int(t,16)); b=by(g,8); d=(g+8+struct.unpack('<i',b[4:8])[0])&0xffffffff if b[3]==0xe8 else 0
    n='??1%s@@UAE@XZ'%c
    print(r,c,t,'slots',vt.size(int(t,16)),'s0 %08x'%g,(self.get('%08x'%g) or '-')[:70],'| dtor %08x'%d,(self.get('%08x'%d) or '-')[:60],'| PDB',''.join('RWD'[i] for i in range(3) if n in P[i]),'| s18-20',' '.join((self.get('%08x'%vt.rd(int(t,16)+4*i)) or 'none')[:50] if c+'@@UAE' not in (self.get('%08x'%vt.rd(int(t,16)+4*i)) or '') else 'ok' for i in (18,19,20)))
