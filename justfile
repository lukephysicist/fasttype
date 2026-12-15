project := "fasttype"
db := "fasttype.db"


config target="debug":
    cmake -S . -B "build-{{target}}" \
    -G Ninja \
    -DCMAKE_BUILD_TYPE={{target}} \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DCMAKE_C_COMPILER="gcc-16" \
    -DCMAKE_CXX_COMPILER="g++-16" \

    ln -sfn "build-{{target}}/compile_commands.json" compile_commands.json

build target="debug":
    cmake --build "build-{{target}}"


run target="debug": (build target)
    "./build-{{target}}/fasttype"


query-db:
    sqlite3 "$HOME/.local/share/{{project}}/{{db}}"
