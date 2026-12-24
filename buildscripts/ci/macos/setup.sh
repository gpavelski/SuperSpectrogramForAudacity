#!/usr/bin/env bash
set -euo pipefail

echo "Setup macOS build environment"

BUILD_TOOLS="$HOME/build_tools"
ENV_FILE="$BUILD_TOOLS/environment.sh"

mkdir -p "$BUILD_TOOLS"

# Recreate the environment file.
rm -f "$ENV_FILE"

# Set the minimum macOS deployment target.
MACOSX_DEPLOYMENT_TARGET=13.0

echo "export MACOSX_DEPLOYMENT_TARGET=$MACOSX_DEPLOYMENT_TARGET" \
    >> "$ENV_FILE"

# Persist the variable across GitHub Actions steps.
if [[ -n "${GITHUB_ENV:-}" ]]; then
    echo "MACOSX_DEPLOYMENT_TARGET=$MACOSX_DEPLOYMENT_TARGET" \
        >> "$GITHUB_ENV"
fi

# Install required build tools.
brew install cmake ninja pkg-config --formula --quiet

echo "CMake: $(cmake --version | head -n 1)"
echo "Ninja: $(ninja --version)"
echo "macOS deployment target: $MACOSX_DEPLOYMENT_TARGET"

echo "Setup script done"
