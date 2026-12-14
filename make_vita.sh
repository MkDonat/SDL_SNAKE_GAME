# Create folderrenderer
mkdir -p build/vita
# Configure
cmake -S. -B build/vita \
  -DCMAKE_TOOLCHAIN_FILE=${VITASDK}/share/vita.toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    -DVIDEO_VITA_PVR=ON \
    -DVIDEO_VITA_PIB=ON
# Build .elf
cmake --build build/vita
# ???
cmake --install build/vita
# Create param.sfo file
vita-mksfoex \
  -s TITLE_ID=SNKE00001 "snake" \
  build/vita/param.sfo
# Generate .velf
vita-elf-create \
  build/vita/exec \
  build/vita/snake.velf
# Generate .fself
vita-make-fself \
  -s build/vita/snake.velf \
  build/vita/eboot.bin
# Preparing sce_sys files
rsync \
  -avm \
  --include='*/' \
  --include='*.png' \
  --include='*.xml' \
  --exclude='*' \
  platform/ps_vita/sce_sys/ \
  build/vita/sce_sys/
# Preparing assets files
rsync \
  -avm \
  --include='*/' \
  --include='*.ttf' \
  --include='*.TTF' \
  --exclude='*' \
  assets/ \
  build/vita/assets/

# Create vpk
vita-pack-vpk \
  -s build/vita/param.sfo \
  -b build/vita/eboot.bin \
  -a build/vita/sce_sys=sce_sys \
  -a build/vita/assets=assets \
  build/vita/snake.vpk
