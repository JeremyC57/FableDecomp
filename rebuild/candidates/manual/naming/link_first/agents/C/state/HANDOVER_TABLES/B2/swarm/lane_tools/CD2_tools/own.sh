# own.sh: `own PATH..` stops the script unless every path, with all links resolved, lies inside this lane (C, 2026-12-27)
own() { local r p; r=$(realpath SCRATCH/lanes/CD2); for p in "$@"; do case "$(realpath -m "$p")/" in "$r"/?*) ;; *) echo "STOP: $p leads to $(realpath -m "$p"), outside the lane"; exit 1;; esac; done; }
