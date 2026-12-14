#!/bin/bash
# mkroot.sh <root> : symlink sandbox of the repo; real copies of the catalog, oracles, manifest; real bucket dirs created on demand by stage.py
set -e; R=/home/user/FableDecomp; D=$1; mkdir -p $D/rebuild
for f in $R/* $R/.gitattributes $R/.gitignore; do b=$(basename $f); [ "$b" = rebuild ] || ln -sfn $f $D/$b; done
for f in $R/rebuild/*; do b=$(basename $f); case $b in build_candidates.ps1|oracles|manifest|src|tests) ;; *) ln -sfn $f $D/rebuild/$b;; esac; done
cp $R/rebuild/build_candidates.ps1 $D/rebuild/; cp -r $R/rebuild/oracles $R/rebuild/manifest $D/rebuild/
mkdir -p $D/rebuild/src/compiled $D/rebuild/tests $D/rebuild/ovinc
for f in $R/rebuild/src/*; do b=$(basename $f); [ "$b" = compiled ] || ln -sfn $f $D/rebuild/src/$b; done
for f in $R/rebuild/src/compiled/*; do ln -sfn $f $D/rebuild/src/compiled/$(basename $f); done
for f in $R/rebuild/tests/*; do ln -sfn $f $D/rebuild/tests/$(basename $f); done
