#include "TrophyNotice.hpp"

namespace th18 {

// 0x00419360
unsigned int TrophyQueue::Pop()
{
    if (count > 0) {
        unsigned int value = entries[0];
        --count;
        for (int i = 0; i < 127; ++i) {
            entries[i] = entries[i + 1];
        }
        return value;
    }
    return 0;
}

// 0x00418D70
void TrophyNotice::SetState(int next)
{
    ChangeState(next);
}

} // namespace th18
