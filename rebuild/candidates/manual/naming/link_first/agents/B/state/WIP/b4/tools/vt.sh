#!/bin/bash
# vt.sh KDIR : vtgate2 with the kit's tables applied (p9_b6's vtacc.sh) in w2, from the build in KDIR/out
cd /opt/fable_lane/p9_b4; D=$PWD/$1; [ -n "$HAVE_W2" ] || { exec 8>w2.lock; flock 8; }
rm -rf $D/vtk; mkdir -p $D/vtk; ln -s $D/out $D/vtk/KIT; mkdir -p $D/out/logs
(cat ../p9_b4.env; echo "export W=$PWD/w2 FABLE_ROOT=$PWD/w2 FABLE_KITS_OUT=$D/vtk") > $D/vt.env
[ -z "$(git -C w2 status --short rebuild | head -1)" ] || { echo "$1 W2_NOT_CLEAN"; exit 3; }
echo "== $1 vtacc at $(git -C w2 log -1 --format=%h)"; nice -n 10 bash /opt/fable_lane/p9_b6/tools/vtacc.sh $D/vt.env $D KIT
git -C w2 checkout -q -- rebuild
