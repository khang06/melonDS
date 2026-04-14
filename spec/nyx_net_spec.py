import os
import sys

sys.path.insert(1, os.getenv("NYX_INTERPRETER_BUILD_PATH"))

from spec_lib.data_spec import *
from spec_lib.generators import flags, limits, opts, regex
from spec_lib.graph_builder import *
from spec_lib.graph_spec import *

s = Spec()
s.use_std_lib = False
s.includes.append('"custom_includes.h"')
s.includes.append('"nyx.h"')
s.interpreter_user_data_type = "fd_state_t*"

d_u32 = s.data_u32("u32")
d_u16 = s.data_u16("u16")
d_u8 = s.data_u8("u8")

base_read = """
    if (vm->user_data->len > 0){
        uint32_t* data32 = (uint32_t*)vm->user_data->data;
        data32[0] = 0x%x;
        data32[1] = 0x%x;
        data32[2] = 0;
        vm->user_data->len = sizeof(uint32_t) * 3;
    }
    """

base_write = """
    if (vm->user_data->len > 0){
        uint32_t* data32 = (uint32_t*)vm->user_data->data;
        data32[0] = 0x%x;
        data32[1] = 0x%x;
        data32[2] = *data_%s;
        vm->user_data->len = sizeof(uint32_t) * 3;
    }
    """

addrs32 = [
    0x04000004,
    0x04000060,
    0x04000064,
    0x04000068,
    0x0400006C,
    0x0400106C,
    0x040000B0,
    0x040000B4,
    0x040000B8,
    0x040000BC,
    0x040000C0,
    0x040000C4,
    0x040000C8,
    0x040000CC,
    0x040000D0,
    0x040000D4,
    0x040000D8,
    0x040000DC,
    0x040000E0,
    0x040000E4,
    0x040000E8,
    0x040000EC,
    0x04000100,
    0x04000104,
    0x04000108,
    0x0400010C,
    0x04000130,
    0x04000180,
    0x04000184,
    0x04000188,
    0x040001A0,
    0x040001A4,
    0x040001A8,
    0x040001AC,
    0x040001B0,
    0x040001B4,
    0x04000208,
    0x04000210,
    0x04000214,
    0x04000240,
    0x04000244,
    0x04000248,
    0x04000280,
    0x040002B0,
    0x04000290,
    0x04000294,
    0x04000298,
    0x0400029C,
    0x040002B8,
    0x040002BC,
    0x04000304,
    0x04100010,
]
for i in range(0x04000000, 0x04000060):
    addrs32.append(i)
for i in range(0x04001000, 0x04001060):
    addrs32.append(i)
for i in range(0x04000320, 0x040006A4):
    addrs32.append(i)

addrs32 = sorted(set(addrs32))

for addr in addrs32:
    name = "read32_%x" % addr
    code = base_read % (5, addr)
    s.node_type(name, interact=True, code=code)

for addr in addrs32:
    name = "write32_%x" % addr
    code = base_write % (6, addr, "u32")
    s.node_type(name, interact=True, data=d_u32, code=code)

addrs16 = [
    0x04000004,
    0x04000006,
    0x04000060,
    0x04000064,
    0x04000066,
    0x04000068,
    0x0400006A,
    0x0400006C,
    0x0400106C,
    0x040000B8,
    0x040000BA,
    0x040000C4,
    0x040000C6,
    0x040000D0,
    0x040000D2,
    0x040000DC,
    0x040000DE,
    0x040000E0,
    0x040000E2,
    0x040000E4,
    0x040000E6,
    0x040000E8,
    0x040000EA,
    0x040000EC,
    0x040000EE,
    0x04000100,
    0x04000102,
    0x04000104,
    0x04000106,
    0x04000108,
    0x0400010A,
    0x0400010C,
    0x0400010E,
    0x04000132,
    0x04000180,
    0x04000184,
    0x04000188,
    0x040001A0,
    0x040001A2,
    0x040001A4,
    0x040001A6,
    0x040001A8,
    0x040001AA,
    0x040001AC,
    0x040001AE,
    0x040001B8,
    0x040001BA,
    0x04000204,
    0x04000208,
    0x04000210,
    0x04000212,
    0x04000214,
    0x04000216,
    0x04000240,
    0x04000242,
    0x04000244,
    0x04000246,
    0x04000248,
    0x04000280,
    0x040002B0,
    0x04000300,
    0x04000304,
]

addrs16 = sorted(set(addrs16))

for addr in addrs16:
    name = "read16_%x" % addr
    code = base_read % (3, addr)
    s.node_type(name, interact=True, code=code)

for addr in addrs16:
    name = "write16_%x" % addr
    code = base_write % (4, addr, "u16")
    s.node_type(name, interact=True, data=d_u16, code=code)

addrs8 = [
    0x04000004,
    0x04000005,
    0x04000006,
    0x04000007,
    0x04000060,
    0x04000061,
    0x04000064,
    0x04000065,
    0x04000066,
    0x04000067,
    0x04000068,
    0x04000069,
    0x0400006A,
    0x0400006B,
    0x0400006C,
    0x0400006D,
    0x0400106C,
    0x0400106D,
    0x04000132,
    0x04000133,
    0x04000181,
    0x04000188,
    0x040001A0,
    0x040001A1,
    0x040001A2,
    0x040001A4,
    0x040001A5,
    0x040001A6,
    0x040001A7,
    0x040001A8,
    0x040001A9,
    0x040001AA,
    0x040001AB,
    0x040001AC,
    0x040001AD,
    0x040001AE,
    0x040001AF,
    0x04000208,
    0x04000240,
    0x04000241,
    0x04000242,
    0x04000243,
    0x04000244,
    0x04000245,
    0x04000246,
    0x04000247,
    0x04000248,
    0x04000249,
    0x04000300,
]

addrs8 = sorted(set(addrs8))

for addr in addrs8:
    name = "read8_%x" % addr
    code = base_read % (1, addr)
    s.node_type(name, interact=True, code=code)

for addr in addrs8:
    name = "write8_%x" % addr
    code = base_write % (2, addr, "u8")
    s.node_type(name, interact=True, data=d_u8, code=code)

s.build_interpreter()

import msgpack

serialized_spec = s.build_msgpack()
with open("nyx_net_spec.msgp", "wb") as f:
    f.write(msgpack.packb(serialized_spec))
