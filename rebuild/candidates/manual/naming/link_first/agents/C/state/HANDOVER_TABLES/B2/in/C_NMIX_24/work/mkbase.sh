# mkbase.sh : the own trees of C_NMIX_24, all in memory (tmpfs nm24/ov, no disk): ov/base = sparse checkout of $H with real files; ov/t (pre-check), ov/n (kit laid in), ov/s (6b, step 3d) = overlays over it; cs/census = own layer over the shared census (which is only read). `mkbase.sh down` takes all away
S=SCRATCH; X=$S/lanes/CD2/nm24; O=$X/ov; source $X/env.sh; mkdir -p $O $X/cs/census
if [ "$1" = down ]; then cd /; for m in $X/cs/census $O/t $O/n $O/s $O; do mountpoint -q $m && umount $m; done; mount | grep -c 'CD2/nm24'; exit; fi
mountpoint -q $O || mount -t tmpfs -o size=5g tmpfs $O || exit 1; mkdir -p $O/base; cd $O/base
if [ ! -d .git ]; then git init -q .; echo /home/user/FableDecomp/.git/objects > .git/objects/info/alternates; cp /home/user/FableDecomp/.git/shallow .git/shallow; git config core.autocrlf false; git config user.name x; git config user.email x@localhost; git config core.sparseCheckout true; git config core.sparseCheckoutCone false; git config index.version 4; git config core.checkStat minimal; git config core.trustctime false
printf '%s\n' /CLAUDE.md /.gitattributes /.gitignore '/rebuild/*' '!/rebuild/candidates/' /rebuild/candidates/manual/naming/status/NAMES.tsv '/rebuild/candidates/manual/naming/*.tsv' '/rebuild/candidates/manual/*.tsv' '/tools/*' /refs/ '/*.tsv' '/ghidra_out/*.tsv' '!/ghidra_out/_fablewin_api.tsv' > .git/info/sparse-checkout
git checkout -q --detach $H || exit 1; fi
for m in t n s; do mkdir -p $O/up_$m $O/wk_$m $O/$m; mountpoint -q $O/$m || mount -t overlay overlay -o lowerdir=$O/base,upperdir=$O/up_$m,workdir=$O/wk_$m $O/$m || exit 1; done
mkdir -p $O/up_c $O/wk_c; mountpoint -q $X/cs/census || mount -t overlay overlay -o lowerdir=$S/census,upperdir=$O/up_c,workdir=$O/wk_c $X/cs/census || exit 1
git -C $O/t log --oneline -1; git -C $O/t status --short | head -3; du -sm $O/base; echo MKBASEDONE
