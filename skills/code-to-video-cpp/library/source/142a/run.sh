#!/bin/bash
set -eu
cd "$(dirname "$0")"
exec python3 tools/print_study.py 142a "$@"
