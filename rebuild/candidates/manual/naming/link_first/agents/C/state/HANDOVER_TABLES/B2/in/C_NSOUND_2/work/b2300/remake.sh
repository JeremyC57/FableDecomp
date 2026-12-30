# remake.sh: n2/st from the prepared texts (st.orig), the headers (hdr) and the hand work (edit1.py ..); then src again
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; rm -rf $L/n2/st; cp -r st.orig st; cp -r hdr/. st/rebuild/include/; for e in edit*.py; do python3 $e || exit 1; done; cp -r st/rebuild/include/. hdr/; rm -rf $L/n2/src
cp names6.py $L/d4/n2_names6.py; cp fill.sh $L/d4/n2_fill.sh; cp fin.sh $L/d4/n2_fin.sh; cd $L; bash d4/mklane.sh n2 C_NSOUND_2 "the decoder thread and the wide string of the sound library stand on shared classes" nsound2 2>&1 | grep ^rows; cp d4/n2_names6.py n2/names6.py; cp d4/n2_fill.sh n2/fill.sh;  cp d4/n2_fin.sh n2/fin.sh; bash tools/refresh.sh n2 > n2/refresh.log 2>&1
# C_NTEXT_10 lands first: its libpk/PKCStaticQueue.h lies under this kit in the kit's header, which adds one switch to it
cp $S/swarm/prepared_C/C_NTEXT_10/PKCStaticQueue.h n2/x/rebuild/include/libpk/PKCStaticQueue.h; cp n2/hdr/libpk/PKCStaticQueue.h n2/t/rebuild/include/libpk/PKCStaticQueue.h
# C_NHEAD_3 lands first too: its libpk/CPKDecompressedStream.h, which 00c47f10 uses
for v in t x; do cp $S/lanes/CB3/in/C_NHEAD_3/hdr/CPKDecompressedStream.h n2/$v/rebuild/include/libpk/; done
cp $L/n2/keep/build1.sh $L/n2/build1.sh; cd $L/n2; python3 gent.py; bash $L/tools/ovsrc.sh $L/n2   # the tests, the kit's sources over the links
sed -i "s#t=open(os.environ.get('TD'#pat=r+'_TEST PASS' if r=='00c38a20' else pat; t=open(os.environ.get('TD'#" $L/n2/run7.sh   # CATALOG_EDITS.tsv changes the pass word of this row
