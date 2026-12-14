#include "Rng.hpp"

namespace th18 {

unsigned int Rng::NextBounded(unsigned int limit)
{
    if (limit != 0) {
        return Next32() % limit;
    }
    return 0;
}

} // namespace th18
