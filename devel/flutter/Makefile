PORTNAME=	flutter
DISTVERSION=	3.50.4
PORTREVISION=	2
CATEGORIES=	devel
MASTER_SITES=	https://github.com/rclenzi/freebsd-flutter/releases/download/v${DISTVERSION}/:source \
		https://storage.googleapis.com/flutter_infra_release/flutter/fonts/${FONTS_VERSION}/:fonts \
		https://storage.googleapis.com/flutter_infra_release/gradle-wrapper/${GRADLE_VERSION}/:gradle
DISTFILES=	${SOURCE_DISTFILE}:source \
		fonts.zip:fonts \
		gradle-wrapper.tgz:gradle
DIST_SUBDIR=	flutter-${DISTVERSION}
EXTRACT_ONLY=	${SOURCE_DISTFILE}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	SDK for building desktop applications from a single codebase
WWW=		https://flutter.dev/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	only the names of the x64 artifacts are handled yet

BUILD_DEPENDS=	dart>=3.14:lang/dart \
		gn:devel/gn \
		zip:archivers/zip
LIB_DEPENDS=	libepoxy.so:graphics/libepoxy \
		libfontconfig.so:x11-fonts/fontconfig \
		libwayland-client.so:graphics/wayland
# flutter build linux runs CMake and Ninja on the runner of the application.
RUN_DEPENDS=	cmake:devel/cmake-core \
		git:devel/git

USES=		gnome ninja:build,run pkgconfig:both python:build tar:xz xorg
USE_GNOME=	atk cairo glib20 gtk30 pango
USE_XORG=	x11

SOURCE_DISTFILE=	flutter-${DISTVERSION}-src${EXTRACT_SUFX}

# From bin/internal/material_fonts.version and gradle_wrapper.version.
FONTS_VERSION=	3012db47f3130e62f7cc0beabff968a33cbec8d8
GRADLE_VERSION=	fd5c1f2c013565a3bea56ada6df9d2b8e96d56aa

# The build scripts ask git for revisions and cope with git failing, but not
# with it being absent.
BINARY_ALIAS=	git=false python3=${PYTHON_CMD}
MAKE_ENV=	HOME=${WRKDIR}

PLIST_FILES=	bin/flutter

ENGINE_SRC=	${WRKSRC}/engine/src
ARTIFACTS=	${WRKDIR}/artifacts
SDKDIR=		lib/flutter

# The SDK holds an engine for each runtime mode.  The Dart SDK and the host
# tools come with the one for debug.
ENGINE_MODES=	debug profile release
GN_ARGS=	host_cpu="x64" \
		target_cpu="x64" \
		dart_target_arch="x64" \
		concurrent_toolchain_jobs=${MAKE_JOBS_NUMBER} \
		freebsd_localbase="${LOCALBASE}"
GN_ARGS_debug=	full_dart_sdk=true \
		dart_runtime_mode="develop"
GN_ARGS_profile=	full_dart_sdk=false \
		dart_runtime_mode="profile"
GN_ARGS_release=	full_dart_sdk=false \
		dart_runtime_mode="release"
TARGETS_debug=	flutter/build/archives:artifacts \
		flutter/build/archives:flutter_patched_sdk \
		flutter/build/dart:dart_sdk \
		flutter/shell/platform/linux:flutter_gtk \
		flutter/sky/packages/sky_engine:sky_engine \
		flutter/tools/font_subset
TARGETS_profile=	flutter/shell/platform/linux:flutter_gtk
TARGETS_release=	flutter/build/archives:flutter_patched_sdk \
		flutter/shell/platform/linux:flutter_gtk

.if defined(WITH_CCACHE_BUILD) && !defined(NO_CCACHE)
GN_ARGS+=	use_ccache=true
.endif

# The Dart parts of the build run with the Dart SDK of the system.
post-patch:
	${MKDIR} ${ENGINE_SRC}/flutter/third_party/dart/tools/sdks
	${LN} -sfn ${LOCALBASE}/lib/dart \
		${ENGINE_SRC}/flutter/third_party/dart/tools/sdks/dart-sdk

do-configure:
.for mode in ${ENGINE_MODES}
	${MKDIR} ${ENGINE_SRC}/out/${mode}
	${CP} ${FILESDIR}/args.gn ${ENGINE_SRC}/out/${mode}/args.gn
	@${PRINTF} '%s\n' ${GN_ARGS:@arg@'${arg}'@} \
		'flutter_runtime_mode="${mode}"' \
		${GN_ARGS_${mode}:@arg@'${arg}'@} \
		>> ${ENGINE_SRC}/out/${mode}/args.gn
	@${PRINTF} 'engine_version="%s"\n' \
		$$(${CAT} ${WRKSRC}/bin/internal/engine.version) \
		>> ${ENGINE_SRC}/out/${mode}/args.gn
	cd ${ENGINE_SRC} && ${SETENV} ${MAKE_ENV} gn gen out/${mode}
.endfor

do-build:
.for mode in ${ENGINE_MODES}
	cd ${ENGINE_SRC} && ${SETENV} ${MAKE_ENV} \
		ninja -C out/${mode} -j ${MAKE_JOBS_NUMBER} ${TARGETS_${mode}}
	${SETENV} ${MAKE_ENV} ${SH} ${FILESDIR}/engine-artifacts.sh ${mode} \
		${ENGINE_SRC} ${ENGINE_SRC}/out/${mode} ${ARTIFACTS}
.endfor
	${CP} ${FILESDIR}/engine_stamp.json ${FILESDIR}/flutter.version.json \
		${ARTIFACTS}

# The packages of the flutter tool are in the source distfile.
post-build:
	cd ${WRKSRC}/packages/flutter_tools && ${SETENV} ${MAKE_ENV} \
		PUB_CACHE=${WRKSRC}/pub-cache CI=true \
		${LOCALBASE}/bin/dart pub get --offline --enforce-lockfile
	${RM} -r ${WRKDIR}/sdk
	${SETENV} ${MAKE_ENV} PUB_CACHE=${WRKSRC}/pub-cache \
		${SH} ${FILESDIR}/flutter-sdk.sh ${WRKSRC} ${ARTIFACTS} \
		${DISTDIR}/${DIST_SUBDIR} ${WRKDIR}/sdk

# flutter-sdk.sh sets the modes, which COPYTREE_SHARE would change in both
# places because it makes links.
do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/${SDKDIR}
	${CP} -Rl ${WRKDIR}/sdk/ ${STAGEDIR}${PREFIX}/${SDKDIR}
	${RLN} ${STAGEDIR}${PREFIX}/${SDKDIR}/bin/flutter \
		${STAGEDIR}${PREFIX}/bin/flutter

post-install:
	@cd ${STAGEDIR}${PREFIX} && ${FIND} -s ${SDKDIR} \
		\( -type d -empty -exec ${ECHO_CMD} @dir {} \; \) -o \
		\( -not -type d -print \) >> ${TMPPLIST}

.include <bsd.port.mk>
