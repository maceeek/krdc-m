<!--
SPDX-FileCopyrightText: 2026 KRDC-M contributors
SPDX-License-Identifier: GPL-2.0-or-later
-->

# Several monitors

RDP sessions can use all monitors of your computer. This comes from KRDC 26.12;
KRDC-M shows it with AV1 as well and [fixes a few cases](#compared-with-krdc).

## Using all monitors

Set *Resolution* in the settings of an RDP connection to *Use All Screens
Resolution*. The server gets the size, position and scale of each monitor when
you connect, and KRDC turns on full screen on all of them.

- To get to your own desktop, move the pointer to the top edge of the monitor
  with the KRDC toolbar. *Minimize Full Screen Window* hides the session on all
  monitors, *Window Mode* leaves full screen.
- In a window, the whole remote desktop is shown at once. Scroll, or turn on
  *Scale*.
- After plugging in, unplugging or rearranging monitors, reconnect the session.

The server has to support several monitors.
[KRdp-M](https://github.com/maceeek/krdp-m/blob/main/docs/displays.md#multiple-monitors)
creates a virtual monitor for each of yours. When it is set to stream the
monitors of the computer instead, the session has their size, not the size of
yours. It is shown unscaled then, and monitors it does not reach stay black.

## Following the window

*Current Window Size*, the default, uses a single monitor of the size of the
KRDC window and changes it when you resize the window. In full screen it covers
the monitor KRDC is on. *Current Screen Resolution* and the fixed sizes do not
change during the session.

## Compared with KRDC

KRDC 26.12.0 has these problems with *Use All Screens Resolution*, which KRDC-M
fixes:

- The server did not get the scale of each monitor, only that of the primary one.
- With monitors of different scales, the picture on the primary one could have
  the wrong size when KRDC was started on another one.
- With three or more monitors, one between two others could be left out.
- Full screen turned on again while KRDC was on another monitor than the primary
  one left the primary monitor empty.
- Closing the window of one monitor and then leaving full screen crashed KRDC.
- When the server used a smaller desktop than asked for, the picture was
  stretched and the pointer was off.
