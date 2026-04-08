# dto - Device Tree Overlay Tool

A userspace utility to apply Device Tree Overlays (DTBO) via the `of_overlay_ctl` kernel module.

## Features
- **apply**: Loads and applies a `.dtbo` file to the live system device tree.
- *Planned*: **list**, **remove**.

## Build Instructions

To build the tool for the target ARM platform:

```bash
# Set up cross-compiler environment
source ~/.scripts/setup-oe.sh

cd dto
make CROSS_COMPILE=arm-none-linux-gnueabihf- clean
make CROSS_COMPILE=arm-none-linux-gnueabihf-
```

This will produce a statically linked `dto` binary.

## Deployment

Copy the binary to the target device:

```bash
scp dto root@<target-ip>:/usr/bin/dto
```

## Usage

### Prerequisites
The `of_overlay_ctl` kernel module must be loaded first:

```bash
insmod of_overlay_ctl.ko
```

### Applying an Overlay
To apply a compiled overlay file:

```bash
dto apply /path/to/overlay.dtbo
```

## How it Works
The tool writes the binary content of the `.dtbo` file to `/dev/of-overlay-ctl`. The kernel module then uses the kernel's internal `of_overlay_fdt_apply()` API to resolve phandles and update the live device tree.
