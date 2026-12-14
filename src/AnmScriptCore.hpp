#pragma once

namespace th18 {

struct AnmVm;

// Staging interface for the recovered instruction loop of 0x00478580.
// This is not the original RunScript ABI or a production replacement.
// A caller must provide the original frame prelude/epilogue separately.
enum AnmScriptCoreResult {
    AnmCoreFrameReady,
    AnmCoreScriptEnded,
    AnmCoreRemoveVm,
    AnmCoreUnrecoveredInstruction
};

AnmScriptCoreResult RunRecoveredAnmInstructions(AnmVm& vm);

} // namespace th18
