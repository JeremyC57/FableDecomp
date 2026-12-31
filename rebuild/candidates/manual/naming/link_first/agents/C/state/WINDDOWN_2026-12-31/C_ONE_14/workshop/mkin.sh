# mkin.sh : chk, tables, copyhome, input folder in/C_ONE_14 from the stage (own helper)
cd ${SCRATCH:?}/lanes/CB2/names14; . ./env1.sh; cd ${SCRATCH:?}/lanes/CB2/names14; export NAMES1_T=t_14; K=C_ONE_14
cp t/all.lst w/$K/rows; python3 -B t/hdrmin2.py w/$K t/hdrmy t/hdr | cut -c1-200; python3 -B chk.py w/$K @t/all.lst > t/chkall.out 2>&1; grep CHK t/chkall.out; grep -E "^[0-9a-f]{8} 2" t/chkall.out | cut -c1-8 > w/$K/g2; sort -u -o w/$K/g2 w/$K/g2
python3 -B tables.py $K w/$K/rows w/$K w/$K/tab 2>&1 | tail -4 | cut -c1-300; touch w/$K/tab/TABLE_ADD.tsv
python3 -B copyhome.py w/$K w/$K/g2 w/$K/tab t/tests.tsv | cut -c1-300; mkdir -p in/$K t/od; cp t/tests.tsv t/od/; python3 -B mkinput.py $K w/$K t/od in/$K
