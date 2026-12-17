#include "Replay.hpp"
#include <string.h>

namespace th18 {

// 0x00463060
int ReplayChunk::AppendFrame(unsigned short input, unsigned short rising, unsigned short falling)
{
    nextFrame->input = input;
    nextFrame->rising = rising;
    nextFrame->falling = falling;
    ++nextFrame;
    return reinterpret_cast<char*>(nextFrame) - reinterpret_cast<char*>(this) >= (ptrdiff_t)offsetof(ReplayChunk, nextFrame);
}

// 0x004630E0
__declspec(noinline) ReplayChunkNode* ReplayManager::NewChunk(int stage)
{
    ReplayChunk* chunk = new ReplayChunk;
    memset(chunk, 0, sizeof(*chunk));
    chunk->nextFrame = chunk->frames;
    chunk->nextFps = chunk->fpsSamples;
    ReplayChunkNode* node = &chunk->node;
    node->Init(chunk);

    ReplayChunkNode* tail = &chunksByStage[stage];
    while (tail->next != NULL) {
        tail = tail->next;
    }
    if (tail->next != NULL) {
        node->next = tail->next;
        tail->next->previous = node;
    }
    if (tail->alternate != NULL) {
        tail->alternate = node;
    }
    tail->next = node;
    node->previous = tail;
    ++chunkCount;
    return node;
}

// 0x00463180
void ReplayManager::FreeChunks(int stage)
{
    ReplayChunkNode* node = chunksByStage[stage].next;
    while (node != NULL) {
        ReplayChunkNode* next = node->next;
        ReplayChunk* chunk = node->entry;
        if (chunk != NULL) {
            if (chunk->node.next != NULL) {
                chunk->node.next->previous = chunk->node.previous;
            }
            if (chunk->node.previous != NULL) {
                chunk->node.previous->next = chunk->node.next;
            }
            chunk->node.next = NULL;
            chunk->node.previous = NULL;
            delete chunk;
        }
        node = next;
    }
}

// 0x004630B0
void GameState::SetMode(unsigned int value)
{
    if (mode != 2) {
        run.spellId = -1;
    }
    mode = value;
}

} // namespace th18
