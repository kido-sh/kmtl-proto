# kmtl-proto

Standalone, dual-licensed (`Apache-2.0 OR MIT`) C11 wire protocol specification
and BAR4 shared-memory helper library for **VirtIO-Metal (`kmtl` v1)**.

`kmtl-proto` is the canonical single source of truth shared between:
- Guest drivers (`kido-sh/darwin` `VirtioMetal.kext` and `Metal.framework`)
- Hypervisors and Vulkan workers (`kido-sh/kido` `vmm`, `vmm-linux`, `kido-vk-worker`)
- Independent drop-in VirtIO-Metal workers

## Contents

- `include/kmtl_proto.h`: Authoritative little-endian v1 wire ABI (`KMTL_MAGIC = 0x4B4D544C`,
  `KMTL_PROTO_VERSION = 1`, compute, graphics, display, lockless BAR4
  completion page, multi-device hotplug, and IOUserClient structs). Byte-identical to
  `kido/vmm/kmtl_proto.h` and `darwin/darwin/src/Frameworks/Metal/kmtl_proto.h`.
- `include/kmtl_shm.h` + `src/kmtl_shm.c`: Coalescing 64-bit BAR4 shared-memory span
  allocator (`kmtl_shm_init`, `kmtl_shm_alloc`, `kmtl_shm_reserve`, `kmtl_shm_free`,
  `kmtl_shm_destroy`) plus Metal function-constant and language-version allowlists.
- `tests/kmtl_proto_abi_test.c`: C11 `_Static_assert` wire layout, offset, opcode,
  status, and capability-bit test suite.
- `tests/kmtl_shm_test.c`: Unit tests covering span coalescing, reservation, double-free
  rejection, PB-scale 64-bit offsets, and constant validation.

## Worker Discovery Contract (`metal-workers.d`)

Independent workers integrate with `kido-vmm` via drop-in JSON manifests installed in:
- `$XDG_CONFIG_HOME/kido/metal-workers.d/*.json`
- `/etc/kido/metal-workers.d/*.json`
- `/usr/local/share/kido/metal-workers.d/*.json`
- `/usr/share/kido/metal-workers.d/*.json`

Schema (`api_version: 1`):
```json
{
  "api_version": 1,
  "name": "example-worker",
  "exec": "/usr/libexec/example/metal-worker",
  "priority": 10,
  "capabilities": ["compute"]
}
```

Each worker must support `<exec> --probe` (exit `0` if usable hardware is present, non-zero
otherwise, within 2 seconds) and `<exec> --sock-fd FD --shm-fd FD --shm-bytes N`.

## Build and Test

Using Make:
```sh
make test
make install PREFIX=/usr/local
pkg-config --cflags --libs kmtl-proto
```

Using CMake:
```sh
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## License

Dual-licensed under either of:
- Apache License, Version 2.0 ([LICENSE-APACHE](LICENSE-APACHE))
- MIT License ([LICENSE-MIT](LICENSE-MIT))

at your option.
