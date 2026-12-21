#!/bin/bash
# Build userspace daemon

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
DAEMON_DIR="$REPO_ROOT/userspace/daemon"

echo "Building userspace daemon..."
echo "Daemon directory: $DAEMON_DIR"

if [[ ! -f "$DAEMON_DIR/CMakeLists.txt" ]]; then
    echo "ERROR: CMakeLists.txt not found in $DAEMON_DIR"
    exit 1
fi

BUILD_DIR="$DAEMON_DIR/build"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)

echo "Daemon built: $BUILD_DIR/edgelinkd"
echo ""
echo "To install as systemd service:"
echo "  sudo cp $DAEMON_DIR/edgelinkd.service /etc/systemd/system/"
echo "  sudo systemctl daemon-reload"
echo "  sudo systemctl enable edgelinkd"