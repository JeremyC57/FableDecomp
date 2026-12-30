awk -F'\t' -v r=$1 '$1==r&&$2=="CompilerFlags"{print $4}' SCRATCH/lanes/CB3/in/C_NCURE_6/CATALOG_EDITS.tsv | sed 's#/O2 /Oy /W3##'
