#pragma once

#include <stddef.h>

namespace th18 {

// ANM instruction records are variable-length. Length is measured in
// bytes, including the eight-byte header. Operand bits select VM variables.
union AnmArgument {
    int integer;
    float real;
};

struct AnmInstruction {
    short opcode;
    unsigned short length;
    short time;
    unsigned short variableMask;
    AnmArgument arguments[1];

    AnmInstruction* Next()
    {
        return reinterpret_cast<AnmInstruction*>(reinterpret_cast<unsigned char*>(this) + length);
    }
};

static_assert(sizeof(AnmArgument) == 4, "ANM operand width");
static_assert(offsetof(AnmInstruction, arguments) == 8, "ANM instruction header extent");

} // namespace th18
