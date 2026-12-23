<!--
SPDX-FileCopyrightText: 2026 KRDC-M contributors
SPDX-License-Identifier: GPL-2.0-or-later
-->

# Development

KRDC-M is based on KRDC 26.12.0. To build it, see
[Building from source](installation.md#building-from-source).

## Frame delivery

The decoding thread publishes owned, completed frame snapshots. GUI painting
and screenshots never read the buffer GDI is writing, and retained snapshots
remain valid across resize. On little-endian systems, the GDI image uses BGRX
like the graphics surfaces and Qt RGB32, avoiding a full-frame channel swap.
Scaling is drawn directly into the widget backing store without allocating a
scaled QImage or detaching a shared image just to change its DPR.

A session across [several monitors](monitors.md) has one frame for all of them.
The main window (`RdpView`) paints the part of the monitor it is on, a
`RdpMonitorView` paints each of the others. Each takes its own snapshot of the
frame when it paints. A server that sends one surface per monitor, like KRdp-M,
ends a paint for each surface, so only the parts that changed are copied into
the published frame. The whole frame is copied when a window is painting the
previous one at that moment.

Resize requests are debounced on an owned worker that is cancelled and joined
when the display closes. Only *Current Window Size* sends them, they describe a
single monitor. The RDP loop waits on all FreeRDP events; it does not
poll with a 1 ms timer. Session-lock prevention retains an idle timeout.

## Render statistics

`Render stats` in the log periodically reports, for each window, paint FPS, mean
paint CPU time, source and target size, and DPR. Compare it with the server's
`Video stats` and the AV1 decoder and readback messages of FreeRDP-M. Paint FPS
is not a compositor presentation or vsync measurement; a static desktop does not
produce 60 paints per second.

## Updating from upstream

The fork follows the release tags of KRDC. Merge the new tag:

```bash
git remote add upstream https://invent.kde.org/network/krdc.git
git fetch upstream --tags
git merge <new tag>
```
