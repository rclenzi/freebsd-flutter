# freebsd-flutter

FreeBSD port of the Flutter SDK, for desktop applications.

Each branch is named after the Flutter version it packages.  This branch
packages `3.50.4`: the framework, the `flutter` command and the engine for
debug, profile and release builds, all built from source.

## Layout

| Path | Contents |
|---|---|
| `devel/flutter` | The port |
| `devel/flutter/files/patch-*` | Changes to the sources, one patch for each file |
| `devel/flutter/files/args.gn` | Arguments of the build of the engine |
| `devel/flutter/files/engine-artifacts.sh` | Collects what an engine build makes, in the layout of the cache of Flutter |
| `devel/flutter/files/flutter-sdk.sh` | Assembles an SDK that works from a read-only directory |
| `tools` | Makes the file with the sources and the patches |

## Requirements

- FreeBSD on amd64.  Only 15.2 was tested.
- `lang/dart` 3.14 or later, which is in the ports tree.  It compiles the Dart
  parts of the engine; there are no prebuilt programs in the sources.  Only
  DevTools, which is a web application, comes compiled by upstream.
- About 20 GB of disk space and 8 GB of memory for the build.

## Building

Copy `devel/flutter` to a ports tree, or use this repository as an overlay:

```sh
cd devel/flutter
make PORTSDIR=/usr/ports OVERLAYS=$(realpath ../..) package
```

The sources are an asset of the release `v3.50.4` of this repository.  Upstream
does not publish them as one file: this one holds the repositories that
`DEPS` names, at the revisions of upstream, without the parts that the port
does not use.  Set `WITH_CCACHE_BUILD=yes` and `CCACHE_DIR` to build again in
minutes.

## Using it

```sh
flutter create --platforms=linux hello
cd hello
flutter run -d linux
```

## Making the sources

`tools/flutter-dist.sh` makes the file with the sources from a checkout of
upstream.  With the same versions of tar(1), xz(1) and Dart the result is
always the same, so anybody can compare it with `distinfo`.  Put `engine/scripts/standard.gclient` in
an empty directory as `.gclient`, set `download_dart_sdk` and `setup_githooks`
to `False`, and get the version 3.50.4 with `gclient sync`.  Then:

```sh
tools/flutter-dist.sh checkout tools/flutter.bases tools/flutter.prune \
    flutter-3.50.4-src.tar.xz
```

`tools/port-patches.py` writes `devel/flutter/files/patch-*` from commits on top
of the revisions in `tools/flutter.bases`.

## How it works on FreeBSD

- FreeBSD is a variant of Linux for the build and for Dart, as in `lang/dart`:
  applications have a `linux` directory, are built with `flutter build linux`
  and see `Platform.isLinux`.  The sources test for FreeBSD where the two
  differ, mostly to use kqueue(2), sysctl(3) and the C++ library of the base
  system.
- The SDK is read-only and never updates itself.  `flutter upgrade`,
  `flutter downgrade` and `flutter channel` say to use pkg(8).
- Building for the web, Android and iOS is not supported.

## Tested

Debug, profile and release builds, hot reload, plugins, and applications with
one or more windows, on Wayland and on X11.  RustDesk 1.5.5 was built with this
SDK and works.

Not tested: other versions of FreeBSD, arm64 and graphics cards that are not
from Intel.

## Credits

The changes to the Dart sources inside the engine come from `lang/dart`, which
the [BSD Dartboard](https://github.com/bsd-dartboard/dart-sdk-freebsd) project
maintains.
So do the choice of the compiler in `build/toolchain/linux/BUILD.gn` and the
setting of BoringSSL for the engine.

Some patches are changes of upstream that came after 3.50.4.  Their number is in
the first lines of each patch.

## License

The files of this repository have the license in `LICENSE`.  The patches have the
license of the files that they change.
