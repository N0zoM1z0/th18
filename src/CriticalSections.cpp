#include "CriticalSections.hpp"

namespace th18 {

// 0x00404F60
void __stdcall LeaveCriticalSectionById(int id)
{
    LeaveLock(id);
}

// 0x00404F90
void __stdcall EnterCriticalSectionById(int id)
{
    EnterLock(id);
}

} // namespace th18
