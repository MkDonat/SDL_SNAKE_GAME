# Configure
cmake -S. -B build -DCMAKE_TOOLCHAIN_FILE=${VITASDK}/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=Release -DVIDEO_VITA_PVR=ON -DVIDEO_VITA_PIB=ON
# Build .elf
cmake --build build
# ???
cmake --install build
# Create param.sfo file
vita-mksfoex -s TITLE_ID=SNAKE0001 "Snake" ./build/Release/param.sfo
# Generate .velf
vita-elf-create ./build/Release/exec ./build/Release/snake.velf
# Generate .fself
vita-make-fself ./build/Release/snake.velf ./build/Release/eboot.bin
# Create vpk
vita-pack-vpk -s ./build/Release/param.sfo -b ./build/Release/eboot.bin -a sce_sys=sce_sys ./build/Release/Snake.vpk