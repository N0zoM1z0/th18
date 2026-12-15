#include "AnmScriptMath.hpp"
#include <math.h>

namespace th18 {

__declspec(noinline) float ScriptRemainder(float dividend, float divisor)
{
    return (float)fmod((double)dividend, (double)divisor);
}

__declspec(noinline) float ScriptArcCos(float angle)
{
    return (float)acos((double)angle);
}

__declspec(noinline) float ScriptArcTan(float angle)
{
    return (float)atan((double)angle);
}

} // namespace th18
