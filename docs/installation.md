<!--
SPDX-FileCopyrightText: 2026 KRDC-M contributors
SPDX-License-Identifier: GPL-2.0-or-later
-->

# Installation

KRDC-M replaces the `krdc` package. It needs
[FreeRDP-M](https://github.com/maceeek/freerdp-m), which replaces `freerdp`.

## Installer

```bash
curl -fsSL https://raw.githubusercontent.com/maceeek/krdc-m/main/packaging/install.sh | bash
```

The installer needs Arch Linux or a distribution based on it, on x86-64. Run it
as your normal user, without `sudo`.

It builds FreeRDP-M and KRDC-M from their `main` branches with their PKGBUILDs
and installs them. pacman asks before it replaces the `freerdp` and `krdc`
packages. Answer `y`, the default is no.

Run the same command again to update. It skips what is up to date. After an
update, restart KRDC if it is running.

## Manual installation on Arch Linux

Install [FreeRDP-M](https://github.com/maceeek/freerdp-m#installation)
(`freerdp-m-git`) first. Then build and install KRDC-M:

```bash
git clone https://github.com/maceeek/krdc-m.git
cd krdc-m/packaging/archlinux
makepkg -si
```

This builds the `main` branch of this repository, not your local changes, and
replaces `krdc`.

## VNC and SPICE

VNC needs the optional package `libvncserver`, SPICE needs `spice-gtk`. Install
the ones you use:

```bash
sudo pacman -S libvncserver spice-gtk
```

## Building from source

There are no packages for other distributions. Build and install
[FreeRDP-M](https://github.com/maceeek/freerdp-m) with `-DWITH_GFX_AV1=ON`
first; KRDC-M does not build with the stock FreeRDP. The other dependencies are
listed in the [PKGBUILD](../packaging/archlinux/PKGBUILD), with the names of the
Arch Linux packages.

```bash
git clone https://github.com/maceeek/krdc-m.git
cd krdc-m
cmake -B build
cmake --build build
sudo cmake --install build
```
