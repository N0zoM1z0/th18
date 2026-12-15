#include "AnmManager.hpp"

namespace th18 {

// 0x00488F50
void AnmId::Delete()
{
    DeleteAnm(value);
    value = 0;
}

} // namespace th18
