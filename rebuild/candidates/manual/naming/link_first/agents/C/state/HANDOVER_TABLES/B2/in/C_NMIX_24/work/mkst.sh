# st = the staged tree with the texts of src and (when there) tests
S=SCRATCH; L=$S/lanes/CD2; cd $L/x24; rm -rf st; cp -r st.orig st; rm -f st/rebuild/src/compiled/00/8f/*_008f3020.cpp st/rebuild/src/compiled/00/47/*.cpp
for f in src/*.cpp; do r=$(basename $f .cpp); d=$(ls $L/tree/rebuild/src/compiled/${r:0:2}/${r:2:2}/*_$r.cpp | head -1); cp $f st/rebuild/src/compiled/${r:0:2}/${r:2:2}/$(basename $d); done
mkdir -p st/rebuild/include; cp -r hdr/. st/rebuild/include/
