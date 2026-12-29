A=@S@/lanes/ahead; H=${1:?full sha}; rm -rf ${A:?}/t; mkdir $A/t; cd $A/t; git init -q .; echo /home/user/FableDecomp/.git/objects > .git/objects/info/alternates; cp /home/user/FableDecomp/.git/shallow .git/shallow 2>/dev/null
git config core.sparseCheckout true; git config core.autocrlf false; git config user.name x; git config user.email x@localhost
cat > .git/info/sparse-checkout <<X
/CLAUDE.md
/rebuild/*
!/rebuild/candidates/
/rebuild/candidates/manual/naming/status/NAMES.tsv
/rebuild/candidates/manual/naming/*.tsv
/rebuild/candidates/manual/*.tsv
/tools/decomp_pipeline/
/ghidra_out/*.tsv
!/ghidra_out/_fablewin_api.tsv
X
git checkout -q --detach ${1:?full sha of the head}; echo rc $?; du -sm .; echo TREEDONE
