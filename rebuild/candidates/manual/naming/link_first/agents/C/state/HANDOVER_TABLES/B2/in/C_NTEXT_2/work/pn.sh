# pn.sh TEXT..: which PDB name set has the symbol (fixed string)
G=/home/user/FableDecomp/ghidra_out
for n in "$@"; do for f in egor_pdb_names fablewin_pdb_names egod_carved_names; do grep -aoF -m1 -- "$n" $G/$f.tsv | sed "s/^/$f /"; done; done
