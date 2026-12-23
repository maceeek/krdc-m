# KRDC-M

KRDC-M is a remote desktop client for RDP, VNC and SPICE, a fork of
[KRDC](https://invent.kde.org/network/krdc) from KDE. It runs on the computer
you connect from; the matching server is
[KRdp-M](https://github.com/maceeek/krdp-m).

Compared with KRDC, it adds:

- AV1 video for RDP, when the server supports it.
- AV1 decoding on NVIDIA, AMD and Intel GPUs, in software otherwise.
- One change of the remote resolution when you finish resizing the window, not
  one every half second while you drag it.
- Only complete frames on the screen and in screenshots of RDP sessions.

AV1 needs a server that supports it, such as KRdp-M. With other servers, such
as Windows, KRDC-M uses H.264 or RemoteFX like KRDC.

## Installation

On Arch Linux, CachyOS and other distributions based on Arch:

```bash
curl -fsSL https://raw.githubusercontent.com/maceeek/krdc-m/main/packaging/install.sh | bash
```

Run it again to update. It also installs
[FreeRDP-M](https://github.com/maceeek/freerdp-m); answer `y` when pacman asks
to replace `freerdp` and `krdc`.

Other ways to install: [docs/installation.md](docs/installation.md).

## Usage

1. Start KRDC from the application menu, or run `krdc`.
2. Choose `rdp`, `vnc` or `spice`, type the address of the computer and press
   Enter.
3. Check the settings of the connection and confirm them.

AV1 is on by default. It is used when *Acceleration* in the settings of an RDP
connection is *Use Best Available*. To change the settings later, right-click
the connection in the list and choose *Settings*.

To use all monitors of your computer for an RDP session, set *Resolution* to
*Use All Screens Resolution*, see [Several monitors](docs/monitors.md).

VNC needs the optional package `libvncserver`, SPICE needs `spice-gtk`.

## Documentation

- [Installation](docs/installation.md): what the installer does, manual installation, VNC and SPICE, building from source
- [AV1](docs/av1.md): when it is used and how to check it
- [Several monitors](docs/monitors.md): a session across all monitors, or one that follows the window
- [Development](docs/development.md): frame delivery, render statistics, updating from upstream
- [KRDC handbook](https://docs.kde.org/stable_kf6/en/krdc/krdc/index.html): using KRDC, from KDE
- [KRdp-M](https://github.com/maceeek/krdp-m): the matching server
- [FreeRDP-M](https://github.com/maceeek/freerdp-m): the RDP library with AV1

## License

[GPL-2.0-or-later](LICENSE), like most of KRDC; the licenses of the other files
are in [LICENSES](LICENSES). KRDC is developed by the KDE community.
