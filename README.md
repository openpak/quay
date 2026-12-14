# Quay Emulator

OpenPak's Quay Emulator — an independent firmware-first Wii U emulator fork based on Cemu,
replacing OpenPak's retired Cemu fork.

Quay is maintained by OpenPak and is not an official Cemu release. Report OpenPak Quay issues to
[`openpak/quay`](https://github.com/openpak/quay/issues), not upstream Cemu.

| | |
| --- | --- |
| Console | Wii U |
| Kind | Emulator (early development track — not part of public alpha) |
| Based on | [Cemu](https://github.com/cemu-project/Cemu) (MPL-2.0 as upstream) |
| Licence | MPL-2.0 (as upstream), see [LICENSE.txt](LICENSE.txt) |

## Build

```
git clone --recursive https://github.com/openpak/quay
cd quay
cmake -S . -B build -DCMAKE_BUILD_TYPE=release -G Ninja
cmake --build build
```

See [deploy](docs/deploy.md) for the full build notes.

## Docs

- [Protocol](docs/protocol.md)
- [Evidence](docs/evidence.md)
- [Deploy](docs/deploy.md)
- [Notes](docs/notes.md)
- [Upstream README](docs/upstream.md)

## Licence

Mozilla Public License 2.0, see [LICENSE.txt](LICENSE.txt).

## Splatoon upload transport test

Quay has an experimental local BOSS RawUl path for the European Wii U title
`00050000-10176a00` in OpenPak mode. It is off by default. For development only,
`QUAY_JUDD_LOOPBACK_PORT` selects a port from 1024 through 65535 on 127.0.0.1.
Only the title's multipart Judd POST is supported, up to 1 MiB. Redirects and proxies
are disabled. A missing listener or a response other than HTTP 200 fails the task.
Use only a trusted local listener and a disposable profile. Game reports can include
player IDs, names and images. Leave this variable unset for normal play.

To exercise just the transport with synthetic data, compile the helper with C++20,
libcurl and OpenSSL. Set `TMPDIR` to a writable scratch directory.

```sh
c++ -std=c++20 tests/judd_upload.cpp -lcurl -lcrypto -o "$TMPDIR/judd-upload"
export QUAY_UPLOAD_TEST="$TMPDIR/judd-upload"
```

In a checkout of [Judd](https://github.com/openpak/judd), run `npm test` with that
environment. Judd starts a temporary local listener and supplies its port to each helper.
This test covers binary data and digest handling. It does not establish in-game
multiplayer, live uploads or PlayReport support.
