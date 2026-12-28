#!/bin/sh
#
# Collect what the build of a runtime mode produced in the layout of the cache
# of the flutter tool:
#
#   engine/{common,linux-x64,linux-x64-profile,linux-x64-release}
#   pkg/{sky_engine,flutter_gpu}
#   dart-sdk
#
# The tool uses the names of Linux on FreeBSD.
#
# usage: engine-artifacts.sh debug|profile|release engine-source build artifacts

set -eu

if [ $# -ne 4 ]; then
	echo "usage: ${0##*/} mode engine-source build artifacts" >&2
	exit 64
fi

mode=$1
source=$2
build=$3
artifacts=$4

extract() {
	mkdir -p "${artifacts}/engine/$2"
	unzip -q -o "${build}/zip_archives/$1" -d "${artifacts}/engine/$2"
}

case ${mode} in
debug)
	extract flutter_patched_sdk.zip common
	extract freebsd-x64/artifacts.zip linux-x64
	extract freebsd-x64/font-subset.zip linux-x64
	extract freebsd-x64-debug/freebsd-x64-flutter-gtk.zip linux-x64
	rm -rf "${artifacts}/pkg" "${artifacts}/dart-sdk"
	mkdir -p "${artifacts}/pkg/flutter_gpu"
	cp -R "${build}/gen/dart-pkg/sky_engine" "${artifacts}/pkg/sky_engine"
	cp -R "${source}/flutter/lib/gpu/lib" \
	    "${source}/flutter/lib/gpu/pubspec.yaml" \
	    "${artifacts}/pkg/flutter_gpu"
	cp -R "${build}/dart-sdk" "${artifacts}/dart-sdk"
	;;
profile)
	extract freebsd-x64-profile/freebsd-x64-flutter-gtk.zip linux-x64-profile
	;;
release)
	extract flutter_patched_sdk_product.zip common
	extract freebsd-x64-release/freebsd-x64-flutter-gtk.zip linux-x64-release
	;;
*)
	echo "${0##*/}: unknown runtime mode ${mode}" >&2
	exit 64
	;;
esac
