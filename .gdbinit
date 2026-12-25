add-symbol-file ./build/firmware.elf
set architecture arm
target extended-remote :3333
source ./PyCortexMDebug/scripts/gdb.py
svd_load ./STM32F103.svd