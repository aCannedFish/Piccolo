#!/bin/bash
set -euo pipefail

# Resolve the deployed editor relative to this script, even when called from another directory.
project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
editor="$project_dir/bin/Debug/PiccoloEditor"

if [[ ! -f "$editor" || ! -x "$editor" ]]; then
    "$project_dir/build_macos.sh" debug
fi

cd "$project_dir/bin/Debug"
exec "$editor"
