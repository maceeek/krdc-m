<!--
SPDX-FileCopyrightText: 2026 KRDC-M contributors
SPDX-License-Identifier: GPL-2.0-or-later
-->

# AV1

AV1 is an extension of FreeRDP to the RDP graphics pipeline. KRDC-M uses it
through [FreeRDP-M](https://github.com/maceeek/freerdp-m).

## When it is used

*Acceleration* in the settings of an RDP connection decides which codecs KRDC-M
offers to the server:

| Acceleration | AV1 |
|---|---|
| *Use Best Available* (default) | Used when the server supports it, H.264 or RemoteFX otherwise |
| *Force H.264* | Never |
| *Force RemoteFX* | Never |
| *Disable All Acceleration* | Never |

Servers that support it use FreeRDP-M and have a GPU that encodes AV1, e.g.
[KRdp-M](https://github.com/maceeek/krdp-m), the RDP server for KDE Plasma.
Every other server, e.g. Windows, uses H.264 or RemoteFX as with KRDC.

## Decoding

| GPU | Decoder |
|---|---|
| NVIDIA | NVDEC |
| AMD (e.g. Ryzen AI 300 with Radeon 860M) and Intel | VAAPI |
| None that decodes AV1 | dav1d, in software |

The GPU generations that decode AV1 are listed in
[FreeRDP-M](https://github.com/maceeek/freerdp-m/blob/main/docs/av1-gpu.md#supported-gpus).

## Checking which codec is used

The log of FreeRDP shows it:

```bash
WLOG_FILTER="com.freerdp.channels.rdpgfx.client:DEBUG,com.freerdp.codec.av1:DEBUG" krdc
```

- `RecvCapsConfirmPdu: version: RDPGFX_CAPVERSION_FRDP_1` means AV1.
- `AV1 decoder: NVDEC (GPU), first picture ...` (or `VAAPI`) confirms that the
  GPU decoded a picture.
- `AV1 decoder: dav1d ...` means software decoding.

CUDA probe failures on AMD alone do not show which decoder was selected.
