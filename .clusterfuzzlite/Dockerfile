FROM ghcr.io/ledgerhq/ledger-app-builder/ledger-app-builder-lite@sha256:a1004ba31f4eaf6b0d757534c840f60c0a1c4d54a54ddaf2b6a9a40d90befb50 AS lite_builder

# Base image with clang toolchain
FROM gcr.io/oss-fuzz-base/base-builder@sha256:ea5306822b4d2cb1981372838767e831cd9d7ea399473c135952adcf06303a27

# Copy the project's source code.
COPY . $SRC/app-boilerplate
COPY --from=lite_builder /opt/ledger-secure-sdk $SRC/app-boilerplate/BOLOS_SDK

# Working directory for build.sh
WORKDIR $SRC/app-boilerplate

# Copy build.sh into $SRC dir.
COPY ./.clusterfuzzlite/build.sh $SRC/
