#!/bin/sh
# Purpose: Put the goil OIL compiler in build/tools/goil when make check needs Trampoline.
# Rationale: link_runtime.sh runs goil from that folder. The Trampoline README publishes the
#            zip URL and MD5; this script reads those lines the same way dkGoilFetch.m does.
# Assumptions: Linux x86_64 host with curl or wget, unzip, and md5sum. DK_GOIL skips the fetch.
# Constraints: A missing README line or a wrong MD5 is an error. No source build fallback.
# Reference: Req: DP-012-9, plans/20261225_014957_library-tofix-closeout.md
set -e
if [ -n "$DK_GOIL" ] && [ -x "$DK_GOIL" ]; then
  exit 0
fi
here=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
root=$(CDPATH= cd -- "$here/../../../.." && pwd)
dest="$root/build/tools/goil"
exe="$dest/goil"
if [ -x "$exe" ]; then
  exit 0
fi
readme="$root/third_party/trampoline-e200/README.md"
if [ ! -f "$readme" ]; then
  echo "fetch_goil: missing $readme" >&2
  exit 1
fi
url=$(sed -n 's/.*\[goil-linux-64\.zip\](\([^)]*\)).*/\1/p' "$readme" | head -n 1)
md5=$(sed -n 's/.*MD5 (goil-linux-64\.zip) = \([0-9a-f]\{32\}\).*/\1/p' "$readme" | head -n 1)
if [ -z "$url" ] || [ -z "$md5" ]; then
  echo "fetch_goil: Trampoline README has no link or MD5 line for goil-linux-64.zip" >&2
  exit 1
fi
url="$url/download"
mkdir -p "$dest"
zip="$dest/goil-linux-64.zip"
if command -v curl >/dev/null 2>&1; then
  curl -fsSL -o "$zip" "$url"
elif command -v wget >/dev/null 2>&1; then
  wget -q -O "$zip" "$url"
else
  echo "fetch_goil: curl or wget is required" >&2
  exit 1
fi
got=$(md5sum "$zip" | awk '{print $1}')
if [ "$got" != "$md5" ]; then
  rm -f "$zip"
  echo "fetch_goil: goil-linux-64.zip MD5 $got does not match $md5 in $readme" >&2
  exit 1
fi
unzip -o -q "$zip" -d "$dest"
found=$(find "$dest" -type f -name goil | head -n 1)
if [ -z "$found" ]; then
  echo "fetch_goil: no goil executable inside $zip" >&2
  exit 1
fi
if [ "$found" != "$exe" ]; then
  mv "$found" "$exe"
fi
chmod u+x "$exe"
