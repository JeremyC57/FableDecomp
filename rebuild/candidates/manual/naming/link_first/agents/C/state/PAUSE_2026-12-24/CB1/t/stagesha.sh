#!/bin/bash
# stagesha.sh KIT: sha1 over the sorted sha1sum list of the stage's files (paths relative to stage/)
cd "$KITS/$1/stage" && find . -type f | LC_ALL=C sort | xargs -d '\n' sha1sum | sha1sum | cut -c1-40
