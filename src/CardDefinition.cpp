#include "CardDefinition.hpp"

namespace th18 {

// 0x00407D70
const CardDefinition* __fastcall LookupCardDefinition(int id)
{
    return &FindCardDefinition(id);
}

} // namespace th18
