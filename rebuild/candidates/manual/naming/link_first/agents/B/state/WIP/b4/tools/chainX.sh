# chainX.sh : SHADERSTATS gate (its pre-gate checks passed), then the other kits
source /opt/fable_lane/p9_b4.env; T=/opt/fable_lane/p9_b4/tools; D=/opt/fable_lane/p9_b4
bash $T/gate.sh B_SHADERSTATS_1 > $D/k_ss/gate2.out 2>&1
exec bash $T/chainN.sh k_cam:B_CAMERATAG_1 k_bi:B_BINARYIN_1
