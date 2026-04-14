cd harness
make
cd ..
rm -rf build
CC=afl-clang-lto CXX=afl-clang-lto++ LD=afl-clang-lto cmake -G Ninja -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DENABLE_JIT=OFF -DENABLE_OGLRENDERER=OFF -DENABLE_GDBSTUB=OFF -DBUILD_QT_SDL=OFF -DBUILD_FUZZER=ON
cmake --build build
