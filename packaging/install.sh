#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 KRDC-M contributors
# SPDX-License-Identifier: CC0-1.0

# Installs KRDC-M, the remote desktop client, together with the FreeRDP-M library it needs,
# on Arch Linux and distributions based on it. Safe to run again to update.
set -euo pipefail

# When piped from curl, do nothing until Bash has received the complete body.
main() {
name='KRDC-M (client)'
repositories=(freerdp-m krdc-m)
base_url=https://github.com/maceeek

die() { printf '%s installer: %s\n' "$name" "$*" >&2; exit 1; }

case "${1:-}" in
    '') ;;
    -h|--help)
        printf 'Usage: bash install.sh\n\nInstalls or updates %s and FreeRDP-M on Arch Linux based systems.\n' "$name"
        printf 'pacman shows what it installs and replaces, and asks before doing so.\n'
        exit 0 ;;
    *) die "Unknown option: $1 (see --help)" ;;
esac

is_arch() {
    local ID='' ID_LIKE=''
    # shellcheck disable=SC1091
    . /etc/os-release 2>/dev/null || true
    [[ " $ID $ID_LIKE " == *' arch '* ]] && command -v pacman >/dev/null
}
is_arch || die "Only Arch Linux and distributions based on it have packages. Elsewhere build it from source: $base_url/${repositories[-1]}"
[[ $(uname -m) == x86_64 ]] || die 'x86-64 is required.'
((EUID != 0)) || die 'Run this installer as your normal user, without sudo.'

# Standard input is this script when it is piped from curl, pacman asks on the terminal.
{ exec 3</dev/tty; } 2>/dev/null || die 'There is no terminal to ask on.'

if ! pacman -Qq base-devel git >/dev/null 2>&1; then
    sudo pacman -S --needed base-devel git <&3
fi

cache_dir=${XDG_CACHE_HOME:-$HOME/.cache}
mkdir -p "$cache_dir"
build_dir=$(mktemp -d "$cache_dir/${repositories[-1]}-install.XXXXXXXX")
trap 'rm -rf -- "$build_dir"' EXIT

# The version of a package ends with the commit it was built from, e.g. 6.8.4.r925.g8e37d43-1.
is_current() {
    local head version commit
    head=$(git ls-remote "$base_url/$1.git" HEAD) || die "Could not reach $base_url/$1"
    version=$(pacman -Q "$1-git" 2>/dev/null) || return 1
    commit=${version##*.g}
    [[ "$head" == "${commit%%-*}"* ]]
}

for repository in "${repositories[@]}"; do
    if is_current "$repository"; then
        printf '==> %s is up to date\n' "$repository"
        continue
    fi
    printf '==> Building and installing %s\n' "$repository"
    printf '    If pacman asks whether to remove %s, answer yes, the default is no.\n' "${repository%-m}"
    git clone --quiet --depth 1 "$base_url/$repository.git" "$build_dir/$repository"
    (cd "$build_dir/$repository/packaging/archlinux" && makepkg -si <&3)
done

cat <<'EOF'

KRDC-M, the remote desktop client, is installed. Start KRDC from the application
menu, or restart it if it was running.

AV1 needs a server that supports it, such as KRdp-M (https://github.com/maceeek/krdp-m).
Other servers use H.264 or RemoteFX. VNC needs the optional package libvncserver.
EOF
}
main "$@"
