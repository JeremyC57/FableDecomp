# mnt.sh up|down : ov/t = own tree of HEAD4 for the pre-check and 6b (own .git), ov/n = the same with the kit laid in (objects). Both overlays over wt_cd2 (read only, never written) and ov/base (HEAD4 minus wt_cd2's commit)
S=SCRATCH; O=$S/lanes/CD2/ne1/ov; cd $O || exit 1
if [ "$1" = up ]; then for m in t n s; do mkdir -p up_$m wk_$m $m; mountpoint -q $O/$m || mount -t overlay overlay -o lowerdir=$O/base:$S/wt_cd2,upperdir=$O/up_$m,workdir=$O/wk_$m $O/$m || exit 1; done
mkdir -p ../cs/census up_c wk_c; mountpoint -q $O/../cs/census || mount -t overlay overlay -o lowerdir=$S/census,upperdir=$O/up_c,workdir=$O/wk_c $O/../cs/census   # own census: what is missing at HEAD4 is written to ov/up_c only
else umount $O/../cs/census; for m in t n s; do mountpoint -q $O/$m && umount $O/$m; done; fi; mount | grep -c "ne1/ov"
