#!/bin/bash
# The one recipe for this kernel, used by CI and for local checks.
#   CLANG_DIR=<clang-r383902> BINUTILS_DIR=<aarch64-linux-android-4.9> ci/kmake.sh <source> <output> [make arguments]
# CLANG_TRIPLE must stay aarch64-linux-gnu-. With an Android target the stack canary
# is read from the user thread register and the kernel dies before it prints anything.
set -euo pipefail
: "${CLANG_DIR:?}" "${BINUTILS_DIR:?}"
src=$(realpath "$1"); out=$(realpath -m "$2"); shift 2
export PATH="$CLANG_DIR/bin:$BINUTILS_DIR/bin:$PATH"
case $("$CLANG_DIR/bin/clang" --version) in *"based on r383902)"*b397f81060ce*) ;; *) echo "kmake: not the stock compiler" >&2; exit 1;; esac
# Build details of the stock kernel. They end up in the banner and in the archive of the headers.
export KBUILD_BUILD_USER=nobody KBUILD_BUILD_HOST=android-build KHEADERS_MANIFEST="$src/ci/kheaders.manifest"
exec make -C "$src" O="$out" ARCH=arm64 CC="${CCACHE:+$CCACHE }clang" LD=ld.lld OBJCOPY=llvm-objcopy \
	CROSS_COMPILE=aarch64-linux-android- CLANG_TRIPLE=aarch64-linux-gnu- \
	HOSTCFLAGS="-fcommon -DOPENSSL_ENGINE_STUBS" "$@"
