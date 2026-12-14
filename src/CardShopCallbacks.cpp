#include "CardShop.hpp"

namespace th18 {

int __fastcall CardShopTick(void* argument)
{
    return static_cast<CardShop*>(argument)->Tick();
}

int __fastcall CardShopDraw(void* argument)
{
    return static_cast<CardShop*>(argument)->Draw();
}

} // namespace th18
