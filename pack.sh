#!/bin/bash
PACKER="../nyx/packer/packer/nyx_packer.py"
CONFIG_GEN="../nyx/packer/packer/nyx_config_gen.py"
SHAREDIR="packed"

python3 $PACKER build/melonfuzz $SHAREDIR spec instrumentation \
    --purge \
    -spec spec \
    --delayed_init \
    --fast_reload_mode \
    --debug_stdin_stderr
python3 $CONFIG_GEN $SHAREDIR -m 1024 -n 4294967295 Kernel
