#！/bin/bash

BUILD_TYPE="Release"
TARGET="all"
CLEAN_HISTORY=false
VERBOSE=false

show_help()
{
    cat << EOF
Usage: ./build.sh [option] [target]
option:
    -h, --help          show help info
    -v, --verbose       show detail information
    -r, --release       Release build type
    -d, --debug         Debug build tpe
    -t, --target NAME   build target
example:
    $0                  # Release build all target
    $0 -d               # Debug build all target
    $0 -t program_0201  # onl build program_0201
EOF
}

# get parameters
while [[ $# -gt 0 ]]; do
    case $1 in
        -h|--help)
            show_help
            exit 0
            ;;
        -v|--verbose)
            VERBOSE=true
            shift
            ;;
        -rm|--remove)
            CLEAN_HISTORY=true
            shift
            ;;
        -r|--release)
            BUILD_TYPE="Release"
            shift
            ;;
        -d|--debug)
            BUILD_TYPE="Debug"
            shift
            ;;
        -t|--target)
            TARGET="$2"
            shift 2
            ;;
        *)
            TARGET="$1"
            shift
            ;;
    esac
done

# build command
echo "BUILD_CONFIG:"
echo "  BUILD_TYPE: $BUILD_TYPE"
echo "  TARGET: $TARGET"
echo "  VERBOSE: $VERBOSE"

if [ "$CLEAN_HISTORY" = true ]; then
    rm -rf build
    rm -rf execute_files
fi
mkdir -p build
cd build

CMAKE_CMD="cmake .. -DCMAKE_BUILD_TYPE=$BUILD_TYPE"
if [ "$VERBOSE" = true ]; then
    CMAKE_CMD="$CMAKE_CMD -DCMAKE_VERBOSE_MAKEFILE=ON"
fi

eval $CMAKE_CMD

if [ "$TARGET" = "all" ]; then
    make -j$(nproc)
else
    make $TARGET
fi
