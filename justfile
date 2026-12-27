project := "fasttype"
db := "fasttype.db"


config target="Debug":
    cmake -S . -B "build-{{lowercase(target)}}" \
    -G Ninja \
    -DCMAKE_BUILD_TYPE={{target}} \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DCMAKE_CXX_FLAGS_DEBUG="-g" \
    -DCMAKE_C_COMPILER="gcc-16" \
    -DCMAKE_CXX_COMPILER="g++-16" \

    ln -sfn "build-{{lowercase(target)}}/compile_commands.json" compile_commands.json

build target="Debug":
    cmake --build "build-{{lowercase(target)}}"


run target="Debug": (build target)
    "./build-{{lowercase(target)}}/fasttype"


query-db:
    sqlite3 "$HOME/.local/share/{{project}}/{{db}}"

debug debugger="gdb": (build "Debug")
    {{debugger}} "./build-debug/fasttype"
