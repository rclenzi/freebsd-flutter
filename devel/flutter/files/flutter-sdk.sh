#!/bin/sh
#
# Assemble a Flutter SDK that works from a read-only directory: the framework,
# the engine artifacts and the packages of the flutter tool, with everything
# the tool would otherwise download or generate on its first run.
#
# usage: flutter-sdk.sh framework artifacts downloads sdk
#
#   framework	checkout of flutter/flutter
#   artifacts	engine artifacts in the layout of bin/cache
#   downloads	directory with fonts.zip and gradle-wrapper.tgz
#   sdk		directory to create
#
# PUB_CACHE must hold the packages of the flutter tool.

set -eu

if [ $# -ne 4 ]; then
	echo "usage: ${0##*/} framework artifacts downloads sdk" >&2
	exit 64
fi

framework=$(realpath "$1")
artifacts=$(realpath "$2")
downloads=$(realpath "$3")
sdk=$4
: "${PUB_CACHE:?must name the package cache of the flutter tool}"

if [ -e "${sdk}" ]; then
	echo "${0##*/}: ${sdk} already exists" >&2
	exit 1
fi

copy_framework() {
	mkdir -p "${sdk}/bin/internal"
	(cd "${framework}" && cp AUTHORS LICENSE README.md \
	    analysis_options.yaml pubspec.lock pubspec.yaml "${sdk}")
	cp "${framework}/bin/internal/"*.version "${sdk}/bin/internal"
	(cd "${framework}" && find packages \
	    \( -name .dart_tool -o -regex 'packages/[^/]*/test' \) \
	    -prune -o -type f -print) |
	    (cd "${framework}" && cpio -pdm --quiet "${sdk}")
}

copy_engine() {
	cache="${sdk}/bin/cache"
	# The tool opens its download directory even with nothing to download.
	mkdir -p "${cache}/downloads" "${cache}/artifacts/material_fonts"
	cp -R "${artifacts}/engine" "${cache}/artifacts/engine"
	cp -R "${artifacts}/pkg" "${artifacts}/dart-sdk" "${cache}"
	unzip -q "${downloads}/fonts.zip" -d "${cache}/artifacts/material_fonts"
	mkdir "${cache}/artifacts/gradle_wrapper"
	tar -xf "${downloads}/gradle-wrapper.tgz" \
	    -C "${cache}/artifacts/gradle_wrapper"
	# The project templates bring their own version of these.
	rm -f "${cache}/artifacts/gradle_wrapper/NOTICE" \
	    "${cache}/artifacts/gradle_wrapper/gradle/wrapper/gradle-wrapper.properties"
}

# Tell the flutter tool that its cache is up to date.
write_stamps() {
	internal="${sdk}/bin/internal"
	engine=$(cat "${internal}/engine.version")
	for name in engine engine-dart-sdk engine_stamp flutter_sdk \
	    font-subset linux-sdk; do
		printf '%s' "${engine}" > "${cache}/${name}.stamp"
	done
	: > "${cache}/engine.realm"
	for name in gradle_wrapper material_fonts; do
		tr -d '\n' < "${internal}/${name}.version" \
		    > "${cache}/${name}.stamp"
	done
	cp "${artifacts}/engine_stamp.json" "${cache}/engine_stamp.json"
	cp "${artifacts}/flutter.version.json" "${cache}/flutter.version.json"
}

# Copy the packages of the flutter tool into the SDK and make their locations
# relative, so that the SDK does not depend on where it was assembled.
vendor_tool_packages() {
	tool="${sdk}/packages/flutter_tools"
	mkdir -p "${tool}/.dart_tool" "${sdk}/bin/cache/tool-packages"
	python3 -I - \
	    "${framework}/packages/flutter_tools/.dart_tool/package_config.json" \
	    "${tool}/.dart_tool/package_config.json" \
	    "${framework}" "${sdk}/bin/cache/tool-packages" \
	    "$(realpath "${PUB_CACHE}")" <<'EOF'
import json
import pathlib
import shutil
import sys
import urllib.parse

source, target, framework, vendored, cache = map(pathlib.Path, sys.argv[1:])
config = json.loads(source.read_text())


def top_level_extras(path):
    """Leave out what is not needed to use the package."""
    return lambda directory, names: (
        {"doc", "example", "test", "tool"} & set(names)
        if pathlib.Path(directory) == path else ())


def relocate(package):
    root = urllib.parse.urljoin(source.as_uri(), package["rootUri"])
    path = pathlib.Path(urllib.parse.unquote(urllib.parse.urlsplit(root).path))
    # The package cache may be inside of the framework.
    if path.is_relative_to(framework) and not path.is_relative_to(cache):
        # .dart_tool, flutter_tools and packages are above the configuration.
        return "../../../" + path.relative_to(framework).as_posix()
    shutil.copytree(path, vendored / path.name, dirs_exist_ok=True,
                    ignore=top_level_extras(path))
    return "../../../bin/cache/tool-packages/" + path.name


packages = [{**p, "rootUri": relocate(p)} for p in config["packages"]]
kept = {key: config[key] for key in ("configVersion", "generator")
        if key in config}
target.write_text(json.dumps({**kept, "packages": packages}, indent=2) + "\n")
EOF
}

write_wrappers() {
	cat > "${sdk}/bin/flutter" <<'EOF'
#!/bin/sh
# There is nothing to update in the SDK, hence nothing to lock and no reason
# to look for new versions.
FLUTTER_ROOT=$(dirname "$(dirname "$(realpath "$0")")")
FLUTTER_ALREADY_LOCKED=true
export FLUTTER_ROOT FLUTTER_ALREADY_LOCKED

case ${1-} in
channel|downgrade|upgrade)
	echo "flutter: this SDK is a package, use pkg(8) to change its version" >&2
	exit 1
	;;
esac

exec "${FLUTTER_ROOT}/bin/cache/dart-sdk/bin/dart" \
    --packages="${FLUTTER_ROOT}/packages/flutter_tools/.dart_tool/package_config.json" \
    "${FLUTTER_ROOT}/bin/cache/flutter_tools.snapshot" \
    --no-version-check "$@"
EOF
	cat > "${sdk}/bin/dart" <<'EOF'
#!/bin/sh
FLUTTER_ROOT=$(dirname "$(dirname "$(realpath "$0")")")
export FLUTTER_ROOT
exec "${FLUTTER_ROOT}/bin/cache/dart-sdk/bin/dart" "$@"
EOF
	chmod +x "${sdk}/bin/flutter" "${sdk}/bin/dart"
}

# The first run of the tool, which records the snapshot, must not leave
# anything in the home directory of the builder, nor take the repository that
# may hold the SDK, such as the ports tree, for the one of Flutter.
compile_tool() {
	home=$(mktemp -d)
	trap 'rm -rf "${home}"' EXIT
	HOME="${home}" XDG_CONFIG_HOME="${home}" \
	    FLUTTER_ROOT="${sdk}" FLUTTER_ALREADY_LOCKED=true \
	    FLUTTER_SUPPRESS_ANALYTICS=true \
	    GIT_CEILING_DIRECTORIES="$(dirname "${sdk}")" \
	    "${sdk}/bin/cache/dart-sdk/bin/dart" --verbosity=error \
	    --snapshot="${sdk}/bin/cache/flutter_tools.snapshot" \
	    --snapshot-kind=app-jit --no-enable-mirrors \
	    --packages="${sdk}/packages/flutter_tools/.dart_tool/package_config.json" \
	    "${sdk}/packages/flutter_tools/bin/flutter_tools.dart" > /dev/null
	rm -f "${sdk}/bin/cache/flutter_version_check.stamp"
}

# Some packages and fonts come with modes of their own.
set_modes() {
	chmod -R u=rwX,go=rX "${sdk}"
	find "${cache}/tool-packages" "${cache}/dart-sdk/bin/resources" -type f \
	    -exec chmod a-x {} +
}

mkdir -p "${sdk}"
sdk=$(realpath "${sdk}")
copy_framework
copy_engine
write_stamps
vendor_tool_packages
write_wrappers
compile_tool
set_modes
