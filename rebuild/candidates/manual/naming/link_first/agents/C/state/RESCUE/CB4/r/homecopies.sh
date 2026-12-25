S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; D=$L/r/cb1; mkdir -p $D; cat $L/in/{C_DEFTAB_6,C_DEFTAB_3F,C_DEFTAB_3G,C_DEFTAB_10,C_SHADERTAB_1,C_PRIMTAB_2,O_P4}/rows.txt > $D/rows.txt
{ printf 'owner\told\tnew\ttarget\n'; while read a n; do printf '%s\tx_%s\t%s\t%s\n' $a $a $n $a; done <<X
004e3cb3 ??1CContainerRewardHeroDef@@UAE@XZ
0044f81a ??1CHeroMarriageDef@@UAE@XZ
004573fd ??1CSpecialAbilitiesBerserkDef@@UAE@XZ
004575fc ??1CSpecialAbilitiesBulletTimeDef@@UAE@XZ
00457ca0 ??1CSpecialAbilitiesLightningSpellDef@@UAE@XZ
004d7fad ??1CTrophyDef@@UAE@XZ
0045641a ??1CAppearanceModifierDef@@UAE@XZ
004e2365 ??1CQuestCardDef@@UAE@XZ
004e3d4a ??1CWeaponDef@@UAE@XZ
0046fece ??0CAppearanceModifierGraphics@@QAE@XZ
00bb1db0 ??0CParticleSimulationRenderData@@QAE@XZ
00987f10 ??1CSimpleMemoryPool@@UAE@XZ
00987d50 ??0CShaderConstantRange@@QAE@XZ
X
} > $D/HAND.tsv
source $L/e.sh; export W=$S/wt_coord FABLE_ROOT=$S/wt_coord FABLE_EXE; cd $W; nice -n 19 python3 $S/research/copies_before.py $D/HAND.tsv $D/rows.txt $D names | cut -c1-260
for x in "C_DEFTAB_3F 004573fd 004575fc 00457ca0 004d7fad" "C_DEFTAB_10 00432c40" "C_SHADERTAB_1 00bb1db0" "C_PRIMTAB_2 00987f10"; do echo "== $x"; bash $L/r/qk.sh $x | cut -c1-200; done; echo HCDONE
