FROM ghcr.io/ledgerhq/ledger-app-builder/ledger-app-builder-lite@sha256:ca7b861e3ba8c1448ed7a4aeec115ef8c2fd866fc1521127363c15b4318c5391 AS LITE_BUILDER

# Base image with clang toolchain
FROM gcr.io/oss-fuzz-base/base-builder@sha256:25d3245343b692d753ab39593f019901966e06e8069bf7e1a08ca1346f3f2393

# Copy the project's source code.
COPY . $SRC/app-boilerplate
COPY --from=LITE_BUILDER /opt/ledger-secure-sdk $SRC/app-boilerplate/BOLOS_SDK

# Working directory for build.sh
WORKDIR $SRC/app-boilerplate

# Copy build.sh into $SRC dir.
COPY ./.clusterfuzzlite/build.sh $SRC/
