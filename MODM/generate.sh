#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
set -euo pipefail
root="$(cd "$(dirname "$0")" && pwd)"
revision=4c0d1be07ea081bd05905cb7c054f66d6d58e130
if [[ ! -d "$root/upstream/.git" ]]; then
  git clone https://github.com/modm-io/modm.git "$root/upstream"
fi
git -C "$root/upstream" fetch origin "$revision"
git -C "$root/upstream" checkout --detach "$revision"
git -C "$root/upstream" submodule update --init --recursive
mkdir -p "$root/generated"
cp "$root/project.xml" "$root/generated/project.xml"
cd "$root/generated"
lbuild -r "$root/upstream/repo.lb" -c project.xml build
printf '%s\n' "$revision" > revision.txt
