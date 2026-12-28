#!/bin/sh
#
# Make the source distfile of devel/flutter from a gclient checkout: every
# repository at the revision that upstream uses, without history and without
# prebuilt binaries, plus the packages of the flutter tool.
#
# usage: flutter-dist.sh checkout bases prune distfile
#
#   checkout	of flutter/flutter, with the dependencies of the engine
#   bases	file with "path revision" lines, for the repositories whose
#		checked out revision is not the one of upstream
#   prune	file with the paths that the port does not need, one per line
#   distfile	name of the .tar.xz file to create; it extracts to its name
#		without the suffix -src.tar.xz
#
# The result only depends on the input: names are sorted, owners and dates
# fixed.  Fetching the packages is the only step that uses the network.

set -eu

if [ $# -ne 4 ]; then
	echo "usage: ${0##*/} checkout bases prune distfile" >&2
	exit 64
fi

checkout=$(realpath "$1")
bases=$(realpath "$2")
prune=$(realpath "$3")
distfile=$(realpath "$(dirname "$4")")/$(basename "$4")
name=$(basename "$4" -src.tar.xz)

work=$(mktemp -d "$(dirname "${distfile}")/flutter-dist.XXXXXX")
trap 'rm -rf "${work}"' EXIT
tree="${work}/${name}"
mkdir "${tree}"

# The version of upstream, or what is checked out.
revision_of() {
	awk -v path="$1" '$1 == path { print $2; found = 1 }
	    END { exit !found }' "${bases}" || echo HEAD
}

export_repositories() {
	(cd "${checkout}" && find . -name .git -prune -print) | sort |
	while IFS= read -r git; do
		path=$(dirname "${git#./}")
		mkdir -p "${tree}/${path}"
		git -C "${checkout}/${path}" archive --format=tar \
		    "$(revision_of "${path}")" | tar -xf - -C "${tree}/${path}"
	done
}

# What gclient puts in the checkout and is not in a repository: DevTools, which
# is made of files for the browser, the arguments for GN, the version of the
# Dart language, and the locations of the Dart packages, without the one of the
# package cache of the user.
copy_hook_files() {
	dart=engine/src/flutter/third_party/dart
	mkdir -p "${tree}/${dart}/third_party/devtools" \
	    "${tree}/${dart}/.dart_tool"
	(cd "${checkout}/${dart}/third_party/devtools" && tar -cf - .) |
	    tar -xf - -C "${tree}/${dart}/third_party/devtools"
	cp "${checkout}/${dart}/build/config/gclient_args.gni" \
	    "${tree}/${dart}/build/config"
	cp "${checkout}/${dart}/sdk/version" "${tree}/${dart}/sdk"
	grep -v '"pubCache":' \
	    "${checkout}/${dart}/.dart_tool/package_config.json" |
	    python3 -I -c 'import re, sys
print(re.sub(r",(\s*})\s*$", r"\1", sys.stdin.read()))' \
	    > "${tree}/${dart}/.dart_tool/package_config.json"
}

remove_unneeded() {
	grep -v '^#' "${prune}" | while IFS= read -r path; do
		case ${path} in
		''|/*|*..*)
			;;
		*)
			rm -rf "${tree:?}/${path}"
			;;
		esac
	done
}

# Upstream does not lock the packages of the tool.  Use those of the checkout,
# which are the ones that were tested.
fetch_packages() {
	mkdir "${work}/home"
	cp "${checkout}/packages/flutter_tools/pubspec.lock" \
	    "${tree}/packages/flutter_tools"
	(cd "${tree}/packages/flutter_tools" &&
	    HOME="${work}/home" PUB_CACHE="${tree}/pub-cache" \
	    dart pub get --enforce-lockfile)
	# The lists of versions have the time of the download.  Without network
	# only the packages themselves are used.
	rm -rf "${tree}/packages/flutter_tools/.dart_tool" \
	    "${tree}/pub-cache/_temp" "${tree}/pub-cache/active_roots" \
	    "${tree}/pub-cache/log" "${tree}"/pub-cache/hosted/*/.cache
}

pack() {
	date=$(git -C "${checkout}" log --max-count=1 --format=%cd \
	    --date=format-local:%Y%m%d%H%M.%S "$(revision_of .)")
	find "${tree}" -exec touch -h -t "${date}" {} +
	(cd "${work}" && find "${name}" -print0 | sort -z |
	    tar --null --no-recursion --uid 0 --gid 0 --uname '' --gname '' \
	    --files-from - -cf -) | xz -T 0 -9 > "${distfile}"
}

export_repositories
copy_hook_files
remove_unneeded
fetch_packages
pack
