# topatch.sh PATCH KIT: applies another lane's draft patch to copies of HEAD's files and puts the results into in/KIT/src and hdr
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; P=$1; K=$2; T=$(mktemp -d $L/tt/tp_XXXX); cd $S/wt_coord
mkdir -p $L/in/$K/src $L/in/$K/hdr $L/in/$K/tests
for f in $(grep '^+++ b/' $P | cut -c7-); do mkdir -p $T/$(dirname $f); [ -f $f ] && cp $f $T/$f; done
cd $T && patch -p1 --no-backup-if-mismatch < $P | grep -v "^patching file" 
for f in $(find . -name "*.cpp" -path "*src/compiled*"); do b=$(basename $f .cpp); cp $f $L/in/$K/src/${b: -8}.cpp; done
for f in $(find . -path "*include*" -name "*.h"); do cp $f $L/in/$K/hdr/; done
for f in $(find . -name "*_test.cpp"); do b=$(basename $f _test.cpp); d=${b: -8}; mkdir -p $L/in/$K/tests/${d:0:2}/${d:2:2}; cp $f $L/in/$K/tests/${d:0:2}/${d:2:2}/; done
ls $L/in/$K/src | wc -l; rm -rf $T
