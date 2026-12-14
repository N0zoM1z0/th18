#include "CardDescriptions.hpp"
#include "CardDefinition.hpp"
#include "ArchiveFile.hpp"
#include "TextLine.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

static inline const int* FindDescriptionId(const char* name)
{
    for (int i = 0; i < 58; ++i) {
        if (strcmp(g_CardDefinitions[i].name, name) == 0) {
            return &g_CardDefinitions[i].id;
        }
    }
    return &g_CardDefinitions[56].id;
}

// 0x004160B0
int CardDescriptions::Load()
{
    int remaining;
    char line[256];
    char* data = reinterpret_cast<char*>(ReadGameFile("ability.txt", reinterpret_cast<unsigned int*>(&remaining), 0));
    char* cursor = data;
    while (remaining > 0) {
        if (*cursor == '\\') {
            break;
        }
        if (*cursor != '#' && *cursor == '@') {
        nextCard:
            ++cursor;
            --remaining;
            cursor = ReadTextLine(line, cursor, &remaining);
            const int* id = FindDescriptionId(line);
            for (int row = 0; remaining > 0; ++row) {
                if (row >= 7) {
                    break;
                }
                while (*cursor == '#') {
                    while (*cursor != '\n' && *cursor != '\r' && *cursor != '\f') {
                        if (remaining == 0) goto done;
                        ++cursor;
                        --remaining;
                    }
                    if (remaining == 0) goto done;
                    while ((*cursor == '\n' || *cursor == '\r' || *cursor == '\f') && remaining != 0) {
                        ++cursor;
                        --remaining;
                    }
                    if (remaining <= 0) {
                        goto done;
                    }
                }
                if (*cursor == '@') {
                    goto nextCard;
                }
                cursor = ReadTextLine(line, cursor, &remaining);
                strcpy(cards[*id].text[row], line);
            }
        } else {
            cursor = SkipTextLine(cursor, &remaining);
        }
    }
done:
    if (data != NULL) {
        free(data);
    }
    return 0;
}

} // namespace th18
