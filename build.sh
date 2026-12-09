
#!/bin/bash
set -euo pipefail

MODE="Debug"
CONFIGURE=0
RUN_EXEC=0

while [[ $# -gt 0 ]]; do
    case "$1" in
        debug)
            MODE="Debug"
            shift
            ;;
        release)
            MODE="Release"
            shift
            ;;
        configure)
            CONFIGURE=1
            shift
            ;;
        run)
            RUN_EXEC=1
            shift
            ;;
        *)
            echo "Unknown argument: $1"
            exit 1
            ;;
    esac
done

BUILD_DIR="build-${MODE,,}"

if [[ $CONFIGURE -eq 1 ]]; then
    cmake -S . -B "$BUILD_DIR" \
        -G Ninja \
        -DCMAKE_BUILD_TYPE="$MODE" \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

    ln -sf build-${MODE,,}/compile_commands.json compile_commands.json

fi

cmake --build "$BUILD_DIR"

if [[ $RUN_EXEC -eq 1 ]]; then
    EXECUTABLE=$(find "$BUILD_DIR" -maxdepth 1 -type f -executable | head -n1)
    if [[ -n "$EXECUTABLE" ]]; then
        "$EXECUTABLE"
    else
        echo "No executable found in $BUILD_DIR"
        exit 1
    fi
fi

