# Build the supplemental fixture from the production type declarations and native harness.
from pathlib import Path
import sys
source, body, out = map(Path, sys.argv[1:])
prefix = source.read_text().split("void CMainGameComponent::Render()\n{")
assert len(prefix) == 2
out.write_text(prefix[0] + body.read_text())
