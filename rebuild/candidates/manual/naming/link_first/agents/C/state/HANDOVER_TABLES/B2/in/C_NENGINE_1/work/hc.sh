S=SCRATCH; L=$S/lanes/CB3
for h in CEngineTextureMorph CTCInventoryAbilities CTCHeroAttachableAppearanceModifiers CTCVillage; do echo "== $h"; bash $L/tools/offcheck_ht.sh $L/sh2/ne1h/$h.h.diff engine/$h.h; rm -rf $L/nv/off_$h/new; done
echo HDONE
