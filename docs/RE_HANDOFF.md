# TH18 reconstruction handoff

Read [AGENTS.md](../AGENTS.md), then this brief and the relevant source.
[PROGRESS.md](PROGRESS.md) is generated from the ledgers;
[matches.csv](../config/matches.csv) is the exact-count authority.

## State

Bootstrapped 2026-12-14: target identity, pinned MSVC 19.28.29336 / link
14.28.29336 under Wine, the linked-PE LTCG Oracle with negative controls, an
analyzed Ghidra project and ledgers for 2283 candidates (2271 from Ghidra plus
12 dynamic initializers). The 861 static-library functions from 0x0048DC48 are
excluded; 1421 game-region candidates await origin review. The repository is
public at https://github.com/N0zoM1z0/th18 and registered in the Factory
`main-games` deployment (repository `th18`, provider `th18-ghidra`).

| Unit | Function | Target | Size | Fields |
| --- | --- | --- | ---: | ---: |
| `file-stream-close` | `th18::CloseFileStream` | 0x00402500 | 46 | 6 DIR32 |
| `anm-flush-sprites` | `th18::AnmManager::FlushSprites` | 0x0047E730 | 205 | 8 DIR32 |
| `anm-queue-sprite` | `th18::AnmManager::QueueSprite` | 0x0047E800 | 229 | 0 |
| `worker-wait` | `th18::WorkerThread::Wait` | 0x00402B30 | 126 | 3 DIR32 |
| `lock-enter` | `th18::EnterCriticalSectionById` | 0x00404F90 | 44 | 4 DIR32 |
| `lock-leave` | `th18::LeaveCriticalSectionById` | 0x00404F60 | 44 | 4 DIR32 |
| `anm-get-rotation` | `th18::AnmVm::GetRotation` | 0x004097D0 | 305 | 3 DIR32 |
| `anm-inherited-position` | `th18::AnmVm::SetInheritedPosition` | 0x00406730 | 31 | 0 |
| `anm-set-sprite` | `th18::AnmLoaded::SetSprite` | 0x00477B00 | 606 | 2 DIR32 |
| `anm-vm-set-sprite` | `th18::AnmVm::SetSprite` | 0x00488FA0 | 37 | 1 DIR32, 1 REL32 |
| `interp-easing` | `th18::InterpolationFactor` | 0x00402FB0 | 1700 | 132 |
| `float-interp-reset` | `th18::FloatInterpolator::Reset` | 0x0041F5D0 | 42 | 0 |
| `float-interp-duration` | `th18::FloatInterpolator::SetDuration` | 0x0041F600 | 13 | 0 |
| `float-interp-goal` | `th18::FloatInterpolator::SetGoal` | 0x0041F610 | 15 | 0 |
| `float-interp-initial` | `th18::FloatInterpolator::SetInitial` | 0x0041F620 | 14 | 0 |
| `float-interp-mode` | `th18::FloatInterpolator::SetMode` | 0x0041F630 | 13 | 0 |
| `float-interp-tangent-end` | `th18::FloatInterpolator::SetTangentEnd` | 0x00429A60 | 15 | 0 |
| `float-interp-tangent-start` | `th18::FloatInterpolator::SetTangentStart` | 0x00429A70 | 15 | 0 |
| `anm-get-time-slowdown` | `th18::AnmVm::GetTimeSlowdown` | 0x00405BB0 | 49 | 0 |
| `angle-reset` | `th18::AngleInterpolator::Reset` | 0x0047CBC0 | 42 | 0 |
| `angle-duration` | `th18::AngleInterpolator::SetDuration` | 0x0047CBF0 | 13 | 0 |
| `angle-tangent-end` | `th18::AngleInterpolator::SetTangentEnd` | 0x0047CC00 | 15 | 0 |
| `angle-tangent-start` | `th18::AngleInterpolator::SetTangentStart` | 0x0047CC10 | 15 | 0 |
| `angle-goal` | `th18::AngleInterpolator::SetGoal` | 0x0047CC20 | 15 | 0 |
| `angle-initial` | `th18::AngleInterpolator::SetInitial` | 0x0047CC30 | 14 | 0 |
| `angle-mode` | `th18::AngleInterpolator::SetMode` | 0x0047CC40 | 13 | 0 |
| `angle-add` | `th18::Angle::operator+` | 0x0045E2A0 | 95 | 3 |
| `anm-alpha-interpolation` | `th18::AnmVm::StartAlphaInterpolation` | 0x00406630 | 124 | 0 |
| `angle-multiply` | `th18::Angle::operator*` | 0x00461540 | 92 | 3 |
| `timer-tick` | `th18::FrameTimer::Tick` | 0x00402A80 | 104 | 4 DIR32 |
| `text-invert-alpha` | `th18::InvertTextAlpha` | 0x004703A0 | 193 | 3 DIR32 |
| `text-release-buffer` | `th18::TextHelper::ReleaseBuffer` | 0x0046FE00 | 128 | 3 DIR32 |
| `text-find-meiryo` | `th18::FindMeiryo` | 0x00470470 | 80 | 2 DIR32 |
| `rng-next16` | `th18::Rng::Next16` | 0x004026D0 | 101 | 8 DIR32 |
| `rng-next32` | `th18::Rng::Next32` | 0x00402740 | 139 | 8 DIR32 |

| `anm-hierarchy-enable` | `th18::AnmVm::EnableHierarchy` | 0x00488EF0 | 34 | 0 |
| `anm-hierarchy-disable` | `th18::AnmVm::DisableHierarchy` | 0x00488F20 | 34 | 0 |
| `anm-delete-vm` | `th18::AnmManager::DeleteVm` | 0x00488D50 | 75 | 0 |
| `anm-resolve-id` | `th18::AnmId::Resolve` | 0x00488E30 | 24 | 2 |
| `anm-id-position` | `th18::AnmId::SetInheritedPosition` | 0x00488F70 | 48 | 2 |
| `anm-interrupt` | `th18::InterruptAnm` | 0x00488BE0 | 113 | 4 |
| `anm-vm-reset` | `th18::AnmVm::Reset` | 0x0041B430 | 704 | 1 |
| `update-run-tick` | `th18::UpdateRegistry::RunTick` | 0x004012E0 | 316 | 28 |
| `update-run-draw` | `th18::RunDraw` | 0x00401420 | 268 | 25 |
| `update-unregister` | `th18::UpdateRegistry::Unregister` | 0x004015A0 | 162 | 1 |
| `anm-id-enable` | `th18::AnmId::EnableHierarchy` | 0x00488E70 | 49 | 3 |
| `anm-id-disable` | `th18::AnmId::DisableHierarchy` | 0x00488EB0 | 49 | 3 |

| `input-repeat` | `th18::InputState::UpdateRepeats` | 0x00404E90 | 129 | 0 |
| `anm-load-prototype` | `th18::AnmLoaded::LoadPrototype` | 0x00407420 | 355 | 1 |
| `gui-update-lives` | `th18::Gui::UpdateLives` | 0x00441F10 | 463 | 6 |
| `gui-hide-overlay` | `th18::HideGuiOverlay` | 0x00442330 | 63 | 4 |
| `gui-show-overlay` | `th18::ShowGuiOverlay` | 0x00442370 | 63 | 4 |
| `gui-update-bombs` | `th18::Gui::UpdateBombs` | 0x004420E0 | 477 | 6 |
| `gui-stage-logo` | `th18::ShowStageLogo` | 0x00441ED0 | 53 | 4 |

| `gui-dialogue-hide` | `th18::GuiDialogue::Hide` | 0x004412B0 | 514 | 21 |
| `gui-dialogue-show` | `th18::GuiDialogue::Show` | 0x004414C0 | 514 | 21 |
| `score-character-init` | `th18::CharacterScores::Initialize` | 0x00463350 | 800 | 22 |
| `score-status-init` | `th18::ScoreStatus::Initialize` | 0x00463670 | 340 | 20 |

| `replay-append-frame` | `th18::ReplayChunk::AppendFrame` | 0x00463060 | 78 | 0 |
| `game-set-mode` | `th18::GameState::SetMode` | 0x004630B0 | 41 | 0 |
| `replay-free-chunks` | `th18::ReplayManager::FreeChunks` | 0x00463180 | 111 | 1 |
| `laser-beam-init` | `th18::LaserBeamInf::Initialize` | 0x004527D0 | 916 | 1 |
| `game-run-copy` | `th18::GameRunState::operator=` | 0x00417A60 | 601 | 0 |

| `card-refresh` | `th18::RefreshAbilityCards` | 0x00408AD0 | 38 | 1 |
| `card-save-states` | `th18::SaveAbilityCardStates` | 0x00408BA0 | 70 | 1 |
| `card-select` | `th18::AbilityCardManager::Select` | 0x00408B00 | 153 | 1 |
| `anm-delete-file-vms` | `th18::AnmManager::DeleteFileVms` | 0x00488DA0 | 131 | 0 |
| `trophy-pop` | `th18::TrophyQueue::Pop` | 0x00419360 | 40 | 0 |
| `trophy-state` | `th18::TrophyNotice::SetState` | 0x00418D70 | 97 | 0 |
| `trophy-destroy` | `th18::TrophyNotice::Destroy` | 0x00419090 | 214 | 24 |
| `card-lookup` | `th18::LookupCardDefinition` | 0x00407D70 | 37 | 4 |
| `anm-release-vm` | `th18::AnmManager::ReleaseVm` | 0x004885D0 | 403 | 4 |
| `anm-release-data` | `th18::AnmVm::ReleaseCustomData` | 0x0041B6F0 | 82 | 1 |
| `input-aux-reset` | `th18::InputState::ResetAuxiliary` | 0x00418CE0 | 116 | 2 |
| `player-option-reset` | `th18::Player::ResetOptionAnimations` | 0x00416D50 | 120 | 4 |

## Resume

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/replay-exact-units.py --unit file-stream-close
```

Run `scripts/repo-python scripts/verify-toolchain.py --check --execute` after
any toolchain or Wine change.

The VM sprite dispatcher is exact in its isolated canonical graph. Linking the actual loaded-sprite callee into the dispatcher graph currently inlines it (620 vs 37 bytes), so the composed graph is not exact.

## Source present, not exact

| Function | Target | Source | Blocking difference |
| --- | --- | --- | --- |
| `th18::FileExists` | 0x00402220 | `src/FileStream.cpp` | Needs a real caller as entry; masked-exact under a probe caller |
| `th18::LogBuffer::Print` | 0x00402530 | `src/DebugLog.cpp` | Harness inlines `_vsprintf_l`; frame 4 bytes short |
| `th18::LogBuffer::PrintError` | 0x00402600 | `src/DebugLog.cpp` | Same as Print |
| `th18::GameWindow::ProcessCaptures` | 0x004731B0 | `src/GameWindow.cpp` | Harness inlines FileExists and vsprintf (+ stack realignment) |
| `th18::ResetSpriteBatches` | 0x0047E6E0 | `src/AnmManager.cpp` | Operational sequence matches; target adds seven frame bytes |
| `th18::OpenFileStream` | 0x004023E0 | `src/FileStream.cpp` | Inlined into small writer graph |
| `th18::WorkerThread::Start` | 0x00402BB0 | `src/WorkerThread.cpp` | Wait inlined (167 vs 61 bytes) |
| `th18::SaveScreenshot` | 0x00453F40 | `src/Screenshot.cpp` | 537 vs 589 bytes; frame, header and other codegen |
| `th18::WriteScreenshot` | 0x00454190 | `src/Screenshot.cpp` | 508 vs 520 isolated; inlining and pixel-loop codegen |
| `th18::CalculateQuadCorners` | 0x0047E8F0 | `src/AnmVm.cpp` | 1024 vs 1120 in composed graph; global-load CSE and FP scheduling |
| `th18::AnmVm::TransformPosition` | 0x004063D0 | `src/AnmVm.cpp` | 427 vs 463; stack frame, branch layout and trig call lowering |
| `th18::AnmVm::GetPosition` | 0x004065A0 | `src/AnmVm.cpp` | 503 vs 103; TransformPosition inlined |
| `th18::AnmVm::SetRenderMode` | 0x004066B0 | `src/AnmVm.cpp` | Range-check lowering and bitfield addressing |
| `th18::Vec2::SetPolar` | 0x0047D890 | `src/Vector2Polar.cpp` | 81 vs 32; target uses x87 FSINCOS |
| `th18::AnmVm::UpdateStripVertices` | 0x0047BEF0 | `src/AnmStripVertices.cpp` | 2153 vs 2098; stack, radii helper and vertex-loop scheduling |
| `th18::AnmVm::UpdateMotion` | 0x0047BCE0 | `src/AnmVm.cpp` | 492 vs 514; global-load CSE |
| `th18::AnmVm::RunScript` | 0x00478580 | `src/AnmRunScript.cpp` | 14144 vs 14162; 12000 masked differences, opcode dispatch and body codegen |
| `th18::CalculateRotatedQuadCorners` | 0x0047ED50 | `src/AnmGeometry.cpp` | x87 sincos and SIMD/stack layout |
| `th18::GameWindow::ConfigureDisplay` | 0x004734E0 | `src/Display.cpp` | 912 vs 937; branch scheduling and registers |

| `th18::FrameTimer::operator++` | 0x00405990 | `src/FrameTimer.cpp` | 108 vs 104; scheduling |
| `th18::FrameTimer::operator--` | 0x00409750 | `src/FrameTimer.cpp` | 111 vs 119; multiply and branch lowering |
| `th18::IntInterpolator::Step` | 0x0047CF40 | `src/Interpolation.cpp` | 472 vs 478; timing and scheduling |
| `th18::Angle::operator-` | 0x00404C70 | `src/Angle.cpp` | Same 142-byte extent; 12 XMM operand bytes differ |
| `th18::AngleInterpolator::Step` | 0x0047CC50 | `src/AngleInterpolator.cpp` | Real combined graph 879 vs 739; inlining |
| `th18::Vec2Interpolator::Step` | 0x0047C960 | `src/VectorInterpolation.cpp` | 625 vs 604; scheduling and return |
| `th18::Vec3Interpolator::Step` | 0x00406750 | `src/VectorInterpolation.cpp` | 768 vs 823; scheduling and return |
| `th18::Int3Interpolator::Step` | 0x0047D120 | `src/VectorInterpolation.cpp` | 804 vs 845; integer/vector scheduling |
| `th18::FloatInterpolator::Step` | 0x0041F640 | `src/FloatInterpolator.cpp` | 489 vs 496; real ANM caller graph |
| `th18::AnmVm::UpdateInterpolators` | 0x0047C750 | `src/AnmInterpolation.cpp` | 571 vs 517; stack, cookie, copies |
| `th18::BleedTextColor` | 0x00470010 | `src/TextPixels.cpp` | 834 vs 902; locals and registers |
| `th18::AllocateTextBuffer` | 0x0046FE80 | `src/TextBuffer.cpp` | 474 vs 396 in real font setup graph; release inlined and unused argument slots removed |
| `th18::DrawTextToTexture` | 0x00470A40 | `src/TextDraw.cpp` | 1232 vs 1308 with switch table; private ABI now matches, stack layout differs |
| `th18::AnmManager::DrawFormattedText` | 0x00487140 | `src/AnmText.cpp` | 316 vs 299; CRT inlining |
| `th18::AnmManager::DrawTextRight` | 0x00487270 | `src/AnmText.cpp` | 402 vs 384; CRT and float lowering |
| `th18::AnmManager::DrawTextCentered` | 0x004873F0 | `src/AnmText.cpp` | 425 vs 396; CRT and float lowering |
| `th18::InitializeTextFonts` | 0x004704C0 | `src/TextFonts.cpp` | 1384 vs 1397; DIB call slots and scheduling |
| `th18::SegmentIntersection` | 0x004038A0 | `src/CollisionGeometry.cpp` | 781 vs 786; private ABI matches, registers differ |
| `th18::LineIntersection` | 0x00403BC0 | `src/CollisionGeometry.cpp` | 994 vs 870; polar-vector lowering |
| `th18::RayCircleIntersection` | 0x00403F30 | `src/CollisionGeometry.cpp` | 335 vs 334; trig inlining and private ABI |
| `th18::LineRectangleIntersection` | 0x00404080 | `src/CollisionGeometry.cpp` | 966 vs 959; FP and frame |
| `th18::PointsInsideRectangle` | 0x00403660 | `src/CollisionGeometry.cpp` | 433 vs 567; unrolled 553-byte trial changes caller inlining |
| `th18::RectanglesIntersect` | 0x00404440 | `src/CollisionGeometry.cpp` | 1790 vs 1763; preserves point-test calls |
| `th18::PolarVector`, `Cos`, `Sin` | 0x00404DD0/DF0/E10 | `src/Trig.cpp` | x87 and LTCG frame/lowering differences |

| `th18::AnmManager::FindVm` | 0x00488B40 | `src/AnmHandles.cpp` | 132 vs 149 in actual dispatch graph; register and branch layout |
| `th18::AnmVm::FindChild` | 0x004890B0 | `src/AnmHandles.cpp` | 136 vs 142; register scheduling |
| `th18::DeleteAnm` | 0x00488CF0 | `src/AnmHandleDispatch.cpp` | 89 vs 90 isolated; 141 with actual callee |
| `th18::AnmId::Delete` | 0x00488F50 | `src/AnmHandleDispatch.cpp` | DeleteAnm inlined |
| `th18::RegisterTick` | 0x00401180 | `src/UpdateRegistration.cpp` | 171 vs 171; 12 register operand bytes |
| `th18::RegisterDraw` | 0x00401230 | `src/UpdateRegistration.cpp` | 171 vs 171; 12 register operand bytes |
| `th18::CreateUpdateFunction` | 0x00401530 | `src/UpdateRegistration.cpp` | Constructor store scheduling |

| `th18::ReadDirectInput` | 0x00401650 | `src/InputDevices.cpp` | 469 vs 513; stack and input writebacks |
| `th18::ReadXInput` | 0x00401860 | `src/InputDevices.cpp` | 403 vs 385; stack alignment |
| `th18::ReadBindingState` | 0x004019F0 | `src/InputDevices.cpp` | 643 vs 599; frame and branches |
| `th18::ReadHardwareInput` | 0x00401C50 | `src/InputHardware.cpp` | Initial 534 vs 491; keyboard masks and frame |
| `th18::AllocateAnmVm` | 0x00489320 | `src/AnmVmCreate.cpp` | 308 vs 420; heap constructor stores |
| `th18::InsertWorldVm` | 0x00488350 | `src/AnmVmCreate.cpp` | 172 vs 167 isolated; counter and frame |
| `th18::AnmLoaded::CreateScript` | 0x00405BF0 | `src/AnmScriptCreate.cpp` | 225 vs 236; frame and unresolved interpreter |
| `th18::ShowGuiNotice` | 0x00441A50 | `src/GuiNotice.cpp` | 1172 vs 1144 with switch table; inlined lookup and frame |
| `th18::Gui::ShowBossMarker` | 0x004422C0 | `src/GuiStage.cpp` | 103 vs 103; 8 differing instruction bytes |

| `th18::AnmId::FindChild` | 0x00489230 | `src/AnmChildHandle.cpp` | 174 vs 170; repeated lookup inlining and registers |
| `th18::UpdateTextboxCallout` | 0x00441130 | `src/GuiTextbox.cpp` | 374 vs 371; stack and FP scheduling |
| `th18::GuiDialogue::SetTextbox` | 0x004416D0 | `src/GuiTextbox.cpp` | 524 vs 558; private float ABI needs actual dialogue interpreter |
| `th18::GuiDialogue::SetTextboxWidth` | 0x00441900 | `src/GuiTextbox.cpp` | 254 vs 240; private ABI and lookup inlining |
| `th18::ScoreSectionHeader::ComputeChecksum` | 0x00463250 | `src/ScoreFile.cpp` | 254 vs 254; 80 differing bytes, vectorized loop |

| `th18::ReplayManager::NewChunk` | 0x004630E0 | `src/ReplayChunks.cpp` | 154 vs 160; allocation stack home and store order |

| `th18::SaveAbilityCardIds` | 0x00418C70 | `src/AbilityCards.cpp` | 92 vs 97; frame scheduling |
| `th18::AbilityCardManager::RefreshSelectedIcon` | 0x00408C30 | `src/AbilityCardIcon.cpp` | 206 vs 206; six bytes differ |
| `th18::ResetAbilityCardsForStage` | 0x004080E0 | `src/AbilityCardStage.cpp` | 440 vs 461 in real hierarchy graph |
| `th18::AbilityCardManager::UpdateGauge` | 0x00408890 | `src/AbilityCardGauge.cpp` | 515 vs 502; FP scheduling and trig ABI |
| `th18::NotifyCardUnlock` | 0x00418DE0 | `src/TrophyCreate.cpp` | 647 vs 684; constructor and callback allocation |
| `th18::TrophyNotice::Run` | 0x00419170 | `src/TrophyRun.cpp` | 453 vs 463; frame and stack slots |
| `th18::AnmLoaded::CreateOverlayScript` | 0x00416A10 | `src/AnmOverlayCreate.cpp` | 188 vs 193; vector stores and frame |
| `th18::InsertOverlayVm` | 0x00488490 | `src/AnmListInsert.cpp` | 168 vs 167; generation and frame |
| `th18::InsertWorldVmFront` | 0x00488400 | `src/AnmListInsert.cpp` | 142 vs 135; generation and frame |
| `th18::AnmVm::UpdateRing` | 0x00483560 | `src/AnmRing.cpp` | 650 vs 631 isolated; 744 with natural polar callee |
| `th18::RingVertex::SetPolarPosition` | 0x00483800 | `src/AnmRingPolar.cpp` | 81 vs 32; original x87 fsincos |
| `th18::Vec2Interpolator::StepInto` | 0x004396A0 | `src/InterpolationOutput.cpp` | 617 vs 604; timer registers and local alignment |

The ability-card lookup and state traversal, trophy queue/state/destruction,
and VM release are exact. The card definition table now has its true
containing-record base at 0x004C53C0. Trophy creation/tick, overlay
creation/insertion and ring update remain candidates. The shared free-list
sentinel is at manager+0x3120718. The custom-data release owner is exact,
including the original nonprogressing branch on an unmapped field.
Input auxiliary reset and option-animation reset are exact.

The replay chunk append/free and game mode setter are exact. The beam
initialization owner (916 bytes) naturally inlines the real VM reset
source. The game run snapshot assignment (601 bytes) is a defaulted C++
assignment, with a by-value timer assignment that restores integer frames.
The live GameState begins at 0x004CCCC0 and its run snapshot at +0x1C.
The beam base-class interface and several run-state scalar meanings remain
provisional. The score checksum and larger file I/O owners remain open.

Dialogue visibility and both score section initializers now replay exactly.
The dialogue geometry candidates need the actual interpreter at 0x0043E550
to establish its LTCG float argument convention; the ANM interpreter remains
unresolved as well. The score initializer probes verify the actual name
literals, spell difficulty table address, and card definition table bounds.

Input repeat, prototype copying, and the life/bomb HUD counters are exact.
The HUD counters naturally inline the actual SetInheritedPosition method
in their canonical graphs. The complete ANM interpreter at 0x00478580
remains a declared dependency, not reconstructed source.

The VM reset and the tick/draw dispatchers now replay exactly. The latter
include their complete compiler switch tables (9 and 6 entries) and link
the real Unregister source, rather than using a callee anchor. The ANM
dispatch units likewise link the actual lookup/tree source; FindVm itself
is still a candidate. These are linked function comparisons, not full
product closure.

The 1700-byte easing contribution includes the target's compiler-generated
alignment and 31-entry switch table; no handwritten padding is used. Alpha
initialization is exact with the typed IntInterpolator and shared FrameTimer.
The ANM update and the Step methods above are source-present candidates, not
byte-exact. Prefer refining their actual caller graphs and timer/return codegen.

Reproduce a frontier:

```sh
scripts/repo-python scripts/probe-linked.py src/GameWindow.cpp \
  --support src/FileStream.cpp --name captures \
  --entry '?ProcessCaptures@GameWindow@th18@@QAEXXZ' \
  --symbol '?ProcessCaptures@GameWindow@th18@@QAEXXZ' \
  --target 0x004731B0 --size 474 --disasm
```

## Latest reconstruction checkpoint (round 12)

- Stage fog initialization (161 bytes) and axis interpolation Stop (8)
  are exact. The separate 1128-byte per-axis vector StepInto owner at
  0x00439A10 now has natural C++ source (1095-byte candidate) linked to
  the real easing implementation; shared and independent axis modes
  are recovered, but instruction scheduling is not exact.
- MenuCursor Push/Pop/Select (65/66/98 bytes) and player option
  activation (120) are exact. Move remains a 127-byte candidate
  against 121 target bytes.
- SetChapter (24 bytes) is exact. CardShop Finish/Destroy and
  AbilityCardManager Clear now have source (449/443/369 bytes against
  476/411/368). Replay snapshots carry the real run state and card
  arrays; the unresolved AddCard and option Rebuild dependencies
  prevent product closure. The score status and existing replay
  canonical units still match.
- LZSS InsertLzssString, RemoveLzssString, ContractLzssNode and
  ReplaceLzssNode are exact (568/117/83/121 bytes, 60 resolved fields).
  The removal owner's original inventory span combined three callable
  contributions; it is now split at 0x0046FCF0 and 0x0046FD50, excluding
  24 bytes of native alignment. DecompressLzss is a source-present
  628/486-byte candidate and retains trusted-stream assumptions.
  The compression entry at 0x0046F5B0 is still unreconstructed.
  Prefer connecting it to these real tree owners and refining the
  decoder bit-reader lowering rather than inserting artificial code.

## Latest archive reconstruction checkpoint

The starting checkpoint for this pass was 052fc6a (486-byte LZSS
decompression already exact). The compression entry remains a
634-byte candidate against 646 target bytes. Eight natural source
variants changed register allocation and dictionary initialization but
did not improve the retained candidate enough to replace it.

- All eight Pbg::File virtual operations now have exact owners:
  Open/Close/Read/Write/Tell/Size/Seek/ReadWhole (420/34/58/64/25/21/38/122).
  The append-mode assignment order resolves the last 14 bytes in Open.
- Archive::ReadEntry (370), DuplicateArchiveString (68), and
  ArchiveEntry destructor (26) are exact. ReadEntry now includes actual
  LzssDecode.cpp support in its canonical graph; adding ResourceBlock.cpp
  causes over-inlining, so product-level closure remains open.
- The two resource block transforms at 0x00401E40 and 0x00401F50 are
  exact at 272 and 271 bytes. Compute tail with a separate conditional
  before allocation and retain the block-end pointer. No volatile,
  assembly, synthetic frame or padding is required.
- Archive::Close (187/182), ReadArchiveDirectory (708/704), and
  OpenGameArchive (208/195) remain source-present candidates. Array
  delete lowering, exception frame layout and unused argument slots
  are the main observed codegen differences. ArchiveLog and the full
  vtable/global definition graph are still unresolved. The current
  archive routines mirror original trusted-input assumptions, not a
  hardened general-purpose parser. ReadEntry's uncompressed/no-dest
  ownership behavior and failure cleanup must not be treated as a
  validated safe API.

## Latest card shop and description checkpoint

The starting checkpoint for this pass was 8398ff7 (100 exact owners).
Recovered the outstanding CardShopInit source and recorded its actual
replay evidence: Init 1328 bytes (52 fields), SetState 75 bytes.
This pass also matched CardDescriptions::UpdateCategoryVisibility
(195 bytes, 11 fields) with the actual hierarchy source. All three
owners have canonical entries and pass scoped replay.

- The shop has two 0xD8-byte cursor records at +0xC/+0xE4,
  state timer at +0x1BC, position at +0x1D0, offer count at +0xA2C,
  and 256 offer pointers at +0xA30. The initialization reproduces
  the original duplicate-filter indexing. The callback bodies,
  full shop update interpreter, and product runtime are still open.
- The seven description text handles are an array at +0x63C0.
  Category handle is +0x63DC, and card category is definition+0xC.
  CreateCardDescription (664/647), UpdateCardDescription (1023/863),
  ShowCardDescription (108/110), SetCardCategory (133/148) and
  HideCardIcons (191/194) are source-present candidates.
- The positioned overlay creators at 0x00409590/0x00409670 are
  each 217-byte candidates against 217 target bytes. The best
  front-creation probe differs in five bytes, the append probe
  in 33. Both use the actual SetInheritedPosition source; the
  last differences are return-handle writeback, unlock-test and
  stack scheduling. Both preserve the original unused fourth
  ABI stack argument (including the hidden result pointer).
  InsertOverlayVmFront is a 142/135-byte candidate.
- AbilityCardManager::CreateIconRow (608/582) and RebuildIcons
  (247/213 isolated) are candidates. Rows at y=0/130/260, category
  filtering, icon spacing, active-card associations and script
  creation are implemented. The embedded fallback VM at
  AnmManager+0xE4 ends at +0x6F0. InterruptAndRunAnm (132/134)
  propagates the immediate script execution as well as interrupt.
  The ANM interpreter and full runtime graph are unresolved.
- Additional normal source variants of ReadTextLine and overlay
  insertion did not yield exact matches. Preserve the best
  candidates; no assembly or artificial padding was used.

## Shop state machine and sound queue checkpoint

- CardPrice, MenuPressed, GameRunState::SpendPower, and
  AnmVm::InterruptSelf match 57, 37, 69 and 57 bytes, respectively.
  The price tier table is at 0x004B35C4; card 39 halves prices.
  Power deduction keeps one power level and returns an integer
  indicating a change in level. The input test uses rising and
  repeat masks, not the held-input mask.
- CardShop::Tick at 0x00417CC0 now has a complete ten-state natural
  C++ candidate. Its target contribution is 3280 bytes (3238
  instruction bytes, two alignment bytes and ten jump-table
  entries); the 3276-byte trial still differs substantially.
  CardShop::Draw at 0x00418990 is a 679/654-byte candidate. The
  missing draw owner and both registered callback entries were
  recovered from the callback destinations. Both five-byte
  callback wrappers are exact, even with their real bodies linked;
  the bodies themselves remain non-exact.
- CreateShopOfferIcon, CreateWorldAt, DeleteCardDescription,
  HideCardDescription and FrameTimer::SetFrame have compiled
  candidates. The shop's locked-icons array starts at +0x62C,
  and the description position is +0x1DC. The full purchase,
  cancel, power-payment and lock-icon synchronization paths are
  present. No product/runtime equivalence is asserted.
- Sound queue: 12 slots, counts at queue+0x30, 128 pans per slot
  at +0x60; up to 60 requests are appended. Sound effect rows
  are 20 bytes, buffer records 24 bytes. PlaySound has a 143/140
  candidate; PlaySoundAtPosition is 166/163 in the public ABI.
  Actual target pan argument is in XMM2. Several normal
  loop/array organization trials did not improve the retained
  centered owner; no assembly or artificial padding was used.

## Sound wave and command checkpoint

- FindWaveChunk (0x00476830, 88 bytes, one field) and
  SoundManager::QueueCommand (0x00477A50, 153 bytes, eight fields)
  pass two explicit scoped cold replays.
- SoundManager::FindBgmEntry (0x00476890, 217 bytes, four fields)
  now passes two explicit scoped cold replays. The global sound manager
  has a typed partial layout; BGM records and the DirectSound buffer
  table have observed strides and offsets.
- SoundBufferEntry::LoadWave (0x004776F0) has a full natural C++
  candidate, 673/673 bytes with 45 masked-comparison differences.
  The actual chunk-helper graph gives 676/673. Buffer duplication,
  RIFF parsing, lock/copy/unlock, error cleanup and file data lifetime
  are implemented; stack and descriptor-store scheduling remain open.
  Do not promote this owner without a complete strict replay.

## BGM cache and streaming checkpoint

- BgmStream::Reset (0x0048A620, 128 bytes, one field) and
  SoundManager::StopBgmThread (0x00476B40, 150 bytes, four fields)
  pass two scoped canonical replays. Reset inlines in the combined
  graph; the 242/150-byte combined stop owner is not exact.
- LoadBgmFile (0x00476970) has a 474/463-byte compiled candidate.
  BgmThreadProc (0x004779A0) has a 180/172-byte compiled candidate.
  Cache metadata, filenames, archive reads, message pumping, stream
  lifetime, DirectSound calls and error paths are implemented.
- The exact sound owners affected by SoundWave.hpp changes were all
  rechecked: wave-chunk, sound-queue-command, sound-bgm-entry,
  sound-bgm-reset, sound-bgm-stop (5/5).
- Next: recover more streaming owners, especially the 900-byte
  BgmStream::Update at 0x0048A730 and the 2473-byte sound manager tick
  at 0x00476D20. The composed LTCG graphs and product runtime remain open.

## Streaming seek and refill checkpoint

- BgmWaveReader::Seek (0x0048ACC0, 244 bytes, four fields)
  passes two scoped canonical replays. The six affected sound
  owners replay exactly after the typed reader and stream layout changes.
- BgmStream::Update (0x0048A730, target 900 bytes) now has complete
  914-byte natural C++ source, including both inline PCM read paths,
  looping, lost-buffer restore, silence, ring arithmetic and the
  original early return. It is not exact.
- The shared inline reader in SoundBgmRead.hpp also supports the
  next 668-byte initial-fill owner at 0x0048A1A0.

## Initial fill, rewind and volume checkpoint

- BgmStream::Rewind (0x0048AAC0, 224 bytes, three fields) passes two
  scoped canonical replays. The real fill/seek graph is five masked
  bytes away, not composed-exact.
- BgmStream::FillBuffer (0x0048A1A0, 670/668-byte candidate) and
  SetVolume (0x0048A5A0, 111/114-byte candidate) have complete
  natural source. The former shares both inline PCM read paths with
  Update and preserves restore, initial seek, loop, silence and unlock.
- All seven affected exact sound units passed scoped replay.

## Streaming open and track checkpoint

- BgmWaveReader::Open (0x0048ABA0, 281 bytes, nine fields) is exact.
  The initial unsigned offset comparison must retain the same form
  as Seek. Two scoped canonical replays passed; all eight affected
  exact sound units replay exactly.
- BgmStream::ChangeTrack (0x0048ADC0) has a 124/137-byte compiled
  candidate. The two failure epilogues and original unused Open
  argument schedule are unresolved. Actual Open/Seek support
  inlines to 484 bytes.
- Next streaming owners: Play at 0x0048A440 (344 bytes), the
  constructor and destruction paths, and the 2473-byte sound tick.

## Next useful work

1. **Whole-program inlining.** Read "Inlining depends on the whole program" in
   the knowledge base. Test whether a larger support graph of real callers
   (for example several reconstructed `LogBuffer::Print` callers) keeps
   `_vsprintf_l` and `FileExists` out of line. If it does, the four owners above
   become exact quickly; if not, look for the profile or header difference.
2. **Owners without shared inline helpers.** Meanwhile prefer authored owners
   that call no small header-inline or shared helper (leaf methods, constructors,
   update functions on game objects). Their codegen does not depend on the
   rest of the program. Start from the backlog in `config/functions.csv`
   (origin `review`, below 0x0048DC48).
3. **Origin review.** 1421 candidates below 0x0048DC48 await review. Header
   code compiled into game objects (std:: templates, UCRT stdio inlines such as
   0x00404E30/0x00404E40/0x0041B310, `<lambda>` helpers) should be marked
   `exclude` or `indeterminate` so authored progress has a clean denominator.
4. **Globals.** Decide whether the critical-section table, the save/game
   directory buffers and the 0x004CA21C flags belong to larger objects before
   many units bind names to them; renaming a symbol later means updating
   every unit that uses it.

## Sound command tick and playback checkpoint

- SoundManager::Tick (0x00476D20) now has a natural C++ candidate covering
  all nine BGM commands, cache/file track transitions, fade, pause/resume,
  queue compaction and SFX processing. Original linked extent is 2512
  bytes (2473 instructions, 3 alignment bytes, 36 jump-table bytes).
  The isolated probe produces 2620 bytes, not exact; real clock and
  seconds-seek support expands it to 2844 bytes through LTCG.
- BgmStream::Play (0x0048A440), GetSoundTime (0x00473390) and
  BgmStream::SeekSeconds (0x0048AF10) also have compiled candidates
  (334/344, 298/332, 233/241 bytes respectively). The original clock
  returns in XMM0 and SeekSeconds takes its double in XMM1, so public
  ABI probes cannot yet establish exactness. PrepareTrack and
  CreateMemoryStream are still external declarations, including
  provisional unused parameters. No runtime closure claimed.
- Recovered stream timing fields at 0x38..0x57, pause flag at 0x5C,
  cache slot/name fields and pending filename. Four-byte member packing
  keeps the actual 0xA8 stream layout with its double fields.
  All eight existing exact sound units passed scoped cold replay
  after the shared header change.

## BGM recreation checkpoint

- BgmStream::PrepareTrack (0x00489E90, 577 bytes, nine fields)
  is exact after separating notification success/failure cleanup.
  Two scoped replays passed, including all nine affected sound units.
- The stream's saved DirectSound descriptor at +0x60, device at
  +0x84 and notification event at +0xA0 are now typed. Next recover
  CreateMemoryStream and the constructors/destructor using these fields.

## Buffer group lifetime checkpoint

- BgmStream's constructor (0x0048A6A0, 90 bytes) and the three
  naturally generated scalar deleting destructors (0x004898B0,
  0x00489E60, 0x0048A700; 51/38/44 bytes) pass two canonical
  replays of a shared build graph. The wrappers are explicitly
  compiler-generated, not independent authored C++ functions.
- Natural inheritance now models the 0x88 base and 0xA8 derived
  stream; the base constructor and destructor remain non-exact.
- CreateMemoryStream (0x004898F0) is a 794/771-byte compiled
  candidate, with the actual lifetime/seek graph producing 868
  bytes. The next owner is the parallel file-backed creation path.
- All ten affected exact sound units passed the first scoped
  regression, and the four lifetime entries passed twice.

## File stream and loader checkpoint

- CreateFileStream (0x004895A0) has a 790/769-byte compiled candidate;
  actual Open/Seek/lifetime support produces 1072 bytes. The file
  and memory stream creation paths now both have natural source.
- StopLoaders (0x00476320, 170 bytes, 13 fields) is exact in two
  scoped replays. All fourteen affected canonical sound owners
  passed across eleven cold graphs.
- SoundManager::Initialize at 0x00476410 is the next loader owner.
  Loader window is +0x5728, completion flag +0x572C.

## DirectSound startup checkpoint

- SoundInitThreadProc (0x004763D0, 61 bytes, seven fields) is
  exact with actual Initialize support; the callback was missing
  from the initial function inventory. The CreateThread reference
  and return extent are documented. Both scoped replays passed.
- SoundManager::Initialize (0x00476410) has a 911/908-byte natural
  candidate, covering sound table setup, COM device/PCM buffers,
  timer, volume and WAV loading. Register scheduling, allocation
  and EH layout remain unresolved.
- All fifteen affected sound units passed the final scoped replay
  across twelve build graphs. No global replay was run.

## Wave reader callback checkpoint

- SoundWaveReaderThreadProc (0x004767B0, 117 bytes, eleven fields)
  is exact after two scoped replays. It was missing from the original
  inventory. The actual archive-read graph expands to 344 bytes.
- LoadBgmFile now has a 469/463-byte isolated candidate retaining its
  metadata pointer. LoadWave's previous 673-byte candidate is retained;
  introducing a lock-region aggregate worsened the comparison.

## ANM script entry checkpoint

- RestartPrototype (0x004894E0, 171 bytes) and AnmId::SetColor
  (0x004892F0, 46 bytes) passed two scoped strict replays.
- InitializeScript (0x00477D60) is a 306/310-byte compiled
  candidate, with script availability checks, VM timer reset,
  first execution and freeze-mode transition represented.
- FindChildId (0x00489140) is a 230/226-byte candidate with the
  real AnmHandles graph. The target's second lookup is inlined;
  register allocation remains open.
- Eleven selected ANM exact units passed regression; all changed
  layouts preserve member offsets. No full replay was run.

## ANM operand checkpoint

- ReadIntOperand, ResolveFloatOperand and ResolveIntOperand
  now match their full 348-, 316- and 178-byte contributions.
  The canonical sizes include the compiler-generated switch tables.
- Rng::NextBounded (31 bytes) is exact. All four new units passed
  two scoped strict cold replays.
- ReadFloatOperand is a 720/824-byte candidate covering all 36
  operand cases. Private LTCG floating argument/return conventions,
  engine vector ownership and the RNG float implementations remain open.
- RunScript still needs reconstruction; these resolvers provide
  verified building blocks rather than an exact interpreter.

## ANM UV and RNG checkpoint

- NormalizeTexturePoint (0x00478540, 61 bytes, two constant
  fields) passes two scoped strict cold replays.
- NextUnitFloat and NextSignedFloat have natural C++ candidates
  with the original unsigned conversion/scaling. The CRT _fpreset
  call is not the target inline x87 reset, so these remain non-exact.

## Procedural strip and ring checkpoint

- UpdateStripVertices (0x0047BEF0, 2098-byte body / 2133-byte
  linked extent) now has a full natural candidate for five modes.
  Best isolated size 2277 bytes; real polar/angle graph 2481 bytes.
- InitializeRing (0x004832F0) has a 646/620-byte candidate,
  including replay RNG initialization and callbacks 4 and 6.
- Vec2 polar and both RGB interpolation setup functions have
  compiled candidates, not exact. Float reset/polar codegen and
  register preservation remain open. Six related exact units
  passed scoped regression.

## ANM instruction and vector interpolation checkpoint

- Typed the eight-byte ANM instruction header and four-byte operands.
- Both script resource accessors and all seven Vec3 interpolation
  setup methods now pass two scoped exact replays (nine entries).
- These entry points are used directly by RunScript's interrupt
  scan and position/rotation interpolation cases.

## ANM native interpreter checkpoint

- RunScript (0x00478580) now has the actual C++ member owner
  in src/AnmRunScript.cpp; the old staged API is removed.
  All 136 nondefault opcode values and the frame paths are represented.
- The 13086-byte instruction body and both dispatch tables extend
  through 0x0047BCD1 (14162-byte comparison extent). The current
  isolated candidate is 13248 bytes, not exact. Previous composed
  operands/access/interpolation support produced 10388 bytes.
- Current corrections use direct script-table loads in the frame loop
  and perform position interpolation setup before reading its goal.
  All eleven selected existing exact units passed scoped replay.
- Runtime equivalence, operand evaluation order, float ABI and the
  remaining native codegen differences are still open.

## Timer and color interpolation refinement

- FrameTimer integer assignment and timer-copy assignment are both
  exact (48 bytes each); the latter is now a real out-of-line owner.
- The three-byte AnmRgb constructor is exact (26 bytes). Both RGB
  interpolation call sites now use that type and native read order.
- UpdateInterpolators improved from 571 to 556 bytes (517 target)
  with real scalar and easing support. GS/temporary scheduling is open.
- The native RunScript entry is committed; current actual timer
  support probe is 13344/14162 bytes, not exact. Explicit switch
  splitting was tested and discarded.
- CreateFromVm still has eight masked differences; several equivalent
  source forms did not improve it. Keep the best candidate.

## Render state and quad submission checkpoint

- ApplyRenderState (0x0047D910) is exact, 964 bytes including
  the ten-entry switch table, 46 fields and two strict cold replays.
- SubmitQuad (0x0047DCE0, 2552-byte complete comparison extent)
  is a compiled 2004-byte candidate; real render-state/batch
  support produces 2256 bytes. Full viewport rejection, texture
  binding, color modulation and quad queue path represented.
  Current-rounding-mode pixel snapping, color local scheduling
  and render-context ownership still need work. No exact credit.
- The newly typed manager caches/offsets/tint and VM drawn corners
  preserve the existing offsets. Six related exact units passed.

## Immediate primitive and line effect checkpoint

- DrawTriangleStrip (0x00480F70) now compiles to 351/351 bytes
  with 22 masked differences, improved from 281. Texture binding
  register allocation is the remaining blocker.
- DrawTriangleFan (0x004810D0) has a 305/313-byte candidate.
- DrawCustomLines and InitializeCustomLines have 501/510 and
  285/282-byte candidates; the latter establishes the typed
  0x318 custom line state including its FrameTimer. Five related
  existing exact units passed regression.
- All four remain non-exact. Continue the actual render caller
  chain and refine SubmitQuad rather than claiming equal size
  as a match.

## World matrix and strip checkpoint

- Four Supervisor fog and depth-write state transitions at
  0x00454760..0x00454820 are exact, 55 bytes each, and each
  passed two scoped strict replays.
- PrepareWorldMatrix (0x0047FEB0) is a 707/679-byte compiled
  candidate. DrawWorldStrip (0x00480A50) is 1302/1302 bytes
  with 57 masked differences; real composed graph is 1367 bytes.
- Manager prepared matrix and cached sprite pointer are typed,
  with seven related exact units passing regression.
- Next continue projected quads and the complete draw dispatcher.

## Projected quad and circle checkpoint

- CalculateProjectedQuad (0x0047F090) has a 1051/1174-byte candidate
  and a shared, partially typed camera/render-context layout.
- Circle fan, outline and band paths (0x00482C10/0x00482E70/
  0x00483060) and the actual polar owner (0x004832D0) have natural
  compiled candidates. Private LTCG float ABI and fsincos remain open.
- The five new owners are non-exact; five existing exact units passed
  related regression. The main draw dispatcher at 0x00481210 can
  now use these entries directly.

## Native draw dispatcher checkpoint

- DrawVm (0x00481210) is now a compiled native member candidate
  with 27 nondefault modes. Full linked comparison 2824 bytes;
  isolated candidate 2856 bytes, selected real support 3468 bytes.
  Six true underlying geometry/render owners remain declarations
  only (0x0047F530, 0x00480160, 0x00481D90, 0x00482170,
  0x00482590, 0x00482810); finish those next.
- DrawShadowedQuad (0x00482B40) is a 225/194-byte candidate.
  Private float ABI and DrawColoredQuad remain open.
- Six selected rendering exact units passed regression. No full
  replay or runtime-equivalence claim.

## Draw dispatcher direct-callee checkpoint

- SetAnmCameraTransforms (0x004548E0, 106 bytes) is exact after
  two strict scoped replays.
- DrawProjectedFogQuad and DrawWorldQuad have 2248/2428 and
  2244/2284-byte natural compiled candidates.
- DrawColoredQuad/Outline/Line/Triangle have natural compiled
  candidates; all six previously missing direct draw dependencies
  now have implementations. DrawVm's actual direct-source graph
  produces 3580/2824 bytes, not exact. The full transitive graph
  and runtime semantics still need verification.
- Private LTCG floats, x87 sin/cos and scheduling remain the main
  blockers for the colored geometry owners.

## Camera initialization checkpoint

- Supervisor's four camera contexts are now typed at +0x25C
  with 0x164 stride. InitializeCameras (0x00454B20) has a
  992/1059-byte isolated candidate; BuildAnmCameraMatrices
  (0x00454950) has a 465/457-byte isolated and 451-byte actual
  tangent graph candidate.
- CameraTangent (0x00456240) is non-exact, with the native
  private floating ABI unresolved. All eight existing exact
  units directly using Supervisor.hpp passed regression.
- DrawVm's six previously missing direct draw callees are
  implemented (see direct-callee checkpoint above); the older
  declarations-only frontier is superseded. Next refine the
  1302-byte world strip and private float call graph; no global
  replay or full runtime acceptance has been established.

## ANM texture/resource lifecycle checkpoint

- Exact: AnmTexture::Clear (117), CreateRenderTargetTexture
  (68), AnmId::Interrupt (17), ReplaceScript (92), UnloadFile
  (373), AdvanceFileLoad (666). All six passed two scoped
  strict cold replays. AdvanceFileLoad uses real LoadFileEntry,
  VM reset, RunScript and FrameTimerSet sources.
- Texture edge color (1930/2006), UpdateTextureImage (105/117),
  external image texture (598/584), embedded texture (448/454)
  are compiled, non-exact candidates.
- Preload (555/546) and LoadFileEntry (894/1018, 926 with actual
  texture support) have natural source implementations.
  AnmLoaded is 0x13C bytes; +0x128 is the incremental load step,
  +0x130 texture byte count. Continue matching these and the
  asynchronous preload/load callers at 0x004867E0/0x00486880.
- The earlier DrawWorldStrip 1302-byte/57-difference frontier
  and CreateFromVm 246-byte/8-difference frontier remain open.

## ANM frame traversal and generic load checkpoint

- QueueVmRelease (0x00488110, 265 bytes) and TickOverlay
  (0x00487FE0, 301 bytes) are exact after two scoped replays.
  TickOverlay uses real recursive release, interpreter and
  ReleaseVm support. TickWorld is 237/267 bytes; the larger GS
  frame is unresolved. DrawLayer is 236/238 isolated, not exact.
- PreloadFile and LoadFile have 151/157 and 150/147-byte isolated
  candidates. The native disabled trace behavior is represented
  without exact credit. The Supervisor wait flags are +0x834.
- General CreateVm at 0x00488770 has a 364/383-byte candidate;
  actual allocation/list/script graph expands to 1375 bytes.
- The 1018-byte LoadFileEntry aggregate-copy experiments did not
  improve the prior candidate. Continue the resource/VM graph and
  the large ANM draw/interpreter candidates with scoped replay.

## Camera draw phases and world vertex buffer checkpoint

- The inherited uncommitted world buffer owner at 0x00485110
  has a compiled 1984/1985-byte natural candidate (1568 masked
  differences). The typed 80-byte world quad and 24-byte colored
  scratch vertex layouts preserve offsets. A subsequent type
  spelling correction was recompiled before committing.
- SetGameAreaCamera and five camera draw callbacks are exact
  (1104 bytes total, 100 linkage fields). Nine previously missing
  draw callback entries were inventoried using constructor
  registration references, with full native RET boundaries.
  Four additional game-area callbacks are 138/138 with three
  masked differences, not exact.
- Supervisor+0x7EC/+0x7F0 owns the active camera pointer/mode;
  camera+0x104/+0x108 are signed clip offsets. The game viewport
  begins at +0x124. All eight directly affected exact
  render/Supervisor units passed the selected regression.
- CopyAnmSurface at 0x00487580 is a 239/239-byte natural
  candidate with 112 differences; real batch support inlines
  and expands it. No runtime equivalence is claimed.
- Continue the 5587-byte manager constructor and its real
  registration callbacks, and the DrawVm/RunScript owners.
  FindVm source/real-caller experiments did not improve the
  previous candidate. No full cold replay was performed.

## Native ANM manager lifetime checkpoint

- The optimized VM constructor (0x0041B760, 37 bytes) and implicit
  pool constructor (0x00484E00, 159 bytes) match. The latter is
  compiler-generated, verified with the actual manager constructor
  and VM lifetime support. The registered world/overlay tick
  callbacks (43 and 5 bytes) also match.
- The actual manager constructor at 0x00483820 now initializes the
  complete object, pool, scratch vertices and all 44 registrations.
  Its local /Zc:throwingNew probe is 5587/5587 bytes with 46 masked
  differences in two callback-constructor store schedules.
  This is not exact; no global compiler profile change.
- The destructor at 0x00484EB0 has a natural lifetime candidate.
  Original inlining and exception-state differences remain.
- FrameTimer flags, WorkerThread virtual destructor, 46-entry
  scratch array and auxiliary VM are represented by real C++
  layouts. Existing selected exact lifetime/timer/update-registry/
  worker/render/laser units passed regression. Continue the
  remaining manager initialization schedules and rendering paths.

## Dynamic allocation checkpoint

- AllocateAnmVm (0x00489320, 420 bytes) is exact with the actual
  constructor and per-unit /Zc:throwingNew profile. C++ id(0)
  member initialization fixes the last 21 mismatches. Both VM
  constructors and the existing LoadPrototype replayed.
- The 5587-byte manager constructor remains 46 differences away
  in two UpdateFunction initializations. The current source
  initializes all 44 registrations. Continue natural compiler
  scheduling investigation; the native first-loop destructor
  inlining and generated destructor tail calls remain open.

## Complete manager constructor checkpoint

- AnmManager::AnmManager (0x00483820, 5587 bytes, 170 fields)
  is now exact in the actual VM lifetime /Zc:throwingNew graph.
  UpdateFunction's callback member initializers fix the last
  46 masked differences; corrected scratch vertex write order
  and public template callback names establish real linkages.
- The EH handler is a static label inside the manager object's
  executable PDB contribution. The narrow static_source DIR32
  linkage check verifies its MAP identity, producer and PDB
  containment. Positive and negative tests passed; existing
  exact pool construction remains unchanged.
- CreateUpdateFunction (106 bytes) is exact. RegisterTick and
  RegisterDraw remain 171 bytes with one register operand
  difference at +0x5E each.
- Next refine manager destruction and the actual callback graph.
  No full replay or runtime equivalence claim.

## Registered layer and destructor checkpoint

- All 33 ordinary layer callback entries of the verified manager
  constructor now match eight bytes each, from one natural C++
  template. Each actual target is independently bound to DrawLayer.
- WorkerThread destructor (11), compiler-generated scalar deleting
  destructor (41), and AnmVm destructor (5) match in the same graph.
  All 36 owners passed twice; the first pass also matched manager
  and pool constructors. The manager destructor remains 632/593
  with actual ReleaseVm support, pool destructor 16/5.
- The original 33 omitted layer callbacks are inventoried through
  constructor linkage, not new source-only functions. No full replay.

## Child search, preload and manager destructor checkpoint

- AnmVm::FindChild (0x004890B0, 142 bytes) is exact. Reload the
  terminal node's VM after recursive search in the scriptId=-2
  fallback. Two cold replays and eight related exact entries passed.
- Preload (0x004865B0) now has a 530/546-byte candidate, 293
  masked differences versus 401 previously. The original direct
  checked-offset traversal and external texture name lifetime
  are represented. Real ArchiveReadAll support gives the same
  candidate. Still non-exact.
- AnmManager::~AnmManager's native EHFlags=5 and maxState=0
  establish its noexcept semantics. With the actual ReleaseVm
  and VM lifetime graph all 593 instruction bytes match after
  reviewing the 15 linkage fields, but the complete compiler
  contribution is 598 bytes (five trailing INT3). Keep the
  reviewed 593-byte boundary and non-exact status. No oracle
  relaxation, artificial padding or ASM.
- The 38 existing exact manager lifetime/callback entries and
  five selected resource/lifetime owners passed regression.
  DrawLayer, TickWorld, register insertion (one operand byte
  each), and pool destructor remain unresolved. Attempts on
  child handle calls and the large texture/color loops did not
  improve their existing candidates.

## Replay and file-stream checkpoint

- WorkerThread::Start (61 bytes) is exact in its independent LTCG
  source owner; Wait (126 bytes) still matches. Combined small
  LTCG graph inlines Wait. No production profile change.
- WriteFileBuffer (310), ReadFileStream (87), FileExists (128)
  are exact. The real LoadPlayback caller establishes FileExists'
  private ECX ABI, with its FileStream support-object producer
  explicitly qualified. All three replayed twice.
- ReplayManager::LoadPlayback (0x00462680, 691 bytes) has a
  compiled 696-byte isolated source candidate. The native replay
  file, data and stage record layouts are typed (0x24/0xC8/0x126C).
- SaveReplay (0x00461E90) now has a full natural serialization
  candidate, 2035/2032 bytes with actual frame/codec support,
  1584 masked differences. Continue actual save/load convergence.
- CreateReplayInspector (191) and ReplayStageData destructor
  (41) are exact, including the real inspector static EH label.
  ReplayManager destructor is 532/527 bytes (five compiler tail
  INT3; no exact credit), stage constructor 68/48.
- ANM manager destructor still has the five-byte contribution
  length discrepancy even after separating the source. Selected
  existing replay, file, and worker owners passed. No full replay.

## Replay initialization, input and settings checkpoint

- DrawReplayFps (193 bytes), SaveGameSettings (90) and
  ReplayAuxiliaryTick (29) are exact after two scoped cold
  replays each. FPS draw uses a per-unit /GS- profile matching
  the native lack of a stack cookie; no global option change.
- UpdateGameInputRepeats (0x0042ABC0) is 163/163 bytes with three
  tail XOR operand differences. RecordReplayFrame and
  PlayReplayFrame have actual 259/258 and 458/468-byte source
  candidates. EndReplayPlayback at 0x004588F0 remains a declaration.
- GameSettings at 0x004CCFC4 is the actual 0x88 configuration
  object, including the option word at +0x50. Default initialization
  is 141/138 bytes. Sound option accesses now use this owner;
  both affected non-exact sound candidates recompiled.
- Corrected replay timestamps to int64_t / _time64 / _gmtime64.
  FinishReplayMetadata is 68/76 bytes. Replay initialization
  (0x004615E0) has a complete 1044-byte isolated candidate and
  1326/1259-byte actual chunk/settings/load/registration graph.
  Native initial/second run snapshots at +0x68/+0x968 and settings
  at dataHeader+0x1C are typed. All three frame registrations
  now reference real source functions.
- ReplayFastForward is 128/139 bytes, with private double ABI
  and inlining unresolved. Continue matching LoadPlayback,
  SaveReplay and Initialize, and recover the playback-end
  transition. Both manager destructors' extra five compiler
  tail bytes remain unresolved; no extent change or full replay.

## Pause and replay-end checkpoint

- PauseController::SetState (0x00457740, 130 bytes) and
  SuspendSoundEffects (0x00444D80, 76 bytes) match after two
  scoped cold replays. The latter uses the native signed
  address loop bound over the actual SoundManager buffers.
- The previously absent EndReplayPlayback (0x004588F0)
  definition is now a compiled 309/306-byte candidate.
  CaptureBackground (0x00458480) is 488/502 bytes with the
  actual FindVm support. Supervisor+0x1B0 is the capture
  surface, distinct from the back buffer at +0x1B4.
  PlayReplayFrame now has its real end-transition callee.
- EnterPause (0x00458680) is a 598/624-byte candidate; real
  time/capture/state support gives 1209 bytes. AccumulatePlayTime
  (0x00443DC0) is 166/147 in isolation, 158 with SoundClock.
  ScoreData's five character records and centisecond counters
  are now typed at their confirmed offsets. HidePauseGui is
  86/88 bytes; the recursive callee's private register
  preservation and inlining remain open.
- Selected existing Replay, ANM, GUI, sound, score and card
  shop owners passed scoped regression. No full replay,
  runtime equivalence or independent Factory acceptance.
  Continue the pause update state machine at 0x00458E40
  (5615 bytes), the ordinary transition call graph, and
  Replay save/load/initialization convergence.

## Pause menu state-machine checkpoint

- SetSubstate (57), MenuCursor::IsDisabled (61), Disable (121),
  GameRunState::SetPower (36) and SetBombs (80) are exact, each
  after two scoped strict cold replays. The two pause MenuCursor
  members are +0x34 and +0x10C; the SetState store at +0x108
  clears the disabled count.
- UpdateMenu (0x00458E40) now has a natural 19-state C++ switch
  candidate in src/PauseMenu.cpp. Native instruction extent
  5615 bytes, complete comparison including both tables 5720.
  Actual support graph is 5636 bytes with 3783 masked differences.
  Continue recovering three subsidiary-menu factories, the
  first submenu's destruction entry and PlayerOptionController::
  Rebuild. The state dispatch is non-exact and not runtime tested.
- FormatText (25/24) and FormatTextV (44/51) are natural
  formatting candidates; actual wrapper calls improve the
  menu graph without artificial stack padding. Score insertion
  214/235, AddPower 140/144 and sound resume 47/47 (14 masked
  differences) remain candidates. The sound resume interior
  member experiment gives one branch opcode difference but the
  simpler record traversal is retained.
- Eleven selected existing exact entries passed the final
  scoped regression. One interrupted run was repeated.
  No global replay, runtime or independent Factory acceptance.

## Pause subsidiary menu checkpoint

- The first submenu is the help menu: the worker loads `help.anm`
  into slot 19 and activates the two callbacks after loading. Its
  draw callback at 0x004456A0 is exact (6 bytes); its factory, resource
  loader and deleting entry are compiled non-exact candidates.
- The second and third submenu factories are now natural C++.
  The third submenu initializer at 0x00413650 is exact in its
  isolated graph (434 bytes and all 10 fields, two cold replays).
  Reversing the equivalent mode-2 condition yields the native
  conditional-move orientation. Its factory and cleanup are not exact.
- PauseController::UpdateMenu now rechecks the timer after opening
  the third submenu and only returns to the command list after frame
  20. With actual submenu sources linked it is 5812/5720 bytes,
  with 3881 masked differences, down from 6068/5720 in the earlier
  composed experiment. The earlier 5636-byte build left these calls
  unresolved and is not a like-for-like improvement claim.
- Scoped strict replays also passed PauseState, PauseSubstate and
  the help draw callback. No full replay or runtime validation.
  Continue the help tick at 0x004451C0, the submenu loading worker
  and the inlining boundaries before revisiting UpdateMenu codegen.

## Help menu state-machine checkpoint

- PauseSubmenuA::Tick at 0x004451C0 now represents list navigation,
  asynchronous PNG loading, the texture upload, page turns and the
  close delay. Its 1200-byte body and six-entry dispatch table form a
  1224-byte comparison extent. The isolated candidate is 960 bytes
  with 926 masked differences; it is not exact or runtime-validated.
- The real tick callback at 0x00445690 is exact in two scoped cold
  replays: a five-byte tail jump with one resolved field. The callback
  proof does not count the underlying Tick body as exact.
- The page worker at 0x00444EC0 reads `help_%.2d.png` through the
  archive reader and publishes the buffer before completing the
  worker flag. Its 68/67-byte candidate retains the native store
  ordering; the initial pointer load and address formation differ.
  The thread launcher and original graph inlining remain open.

## Player option rebuild entry points

- Player::RequestOptionRefresh (0x0045A600) sets option+0xD4 on
  four main and twelve extra records. Indexed loops reproduce the
  native four unrolled stores and twelve-record loop. Two scoped
  strict replays matched 84 bytes; existing ActivateOptionAnimations
  and ResetOptionAnimations also passed scoped regression.
- Its caller PlayerOptionController::Rebuild (0x0045D5E0,
  1838 bytes) is the remaining option edge from UpdateMenu. It
  derives the count from power / powerPerLevel, unconditionally
  updates secondary ANM handles based on the threshold at
  GameRunState+0x60, and recreates main handles only when the cached
  count at Player+0x476F8 changes. It then clears transient state
  across the twelve extra records and calls the cards' virtual
  slot +0x18. Use the typed ANM list insertion and ID resolution
  owners rather than duplicating raw storage reads. The table
  pointed to by Player+0x47940 and the character-2 update callback
  at 0x0045DD10 still need their layouts recovered.

## Player option rebuild candidate

- PlayerOptionController::Rebuild now implements both ANM tracks,
  formation changes, extra-record resets and ability-card callbacks
  in C++. It is 1196/1838 bytes in isolation and 1447/1838 with
  the real ANM handle helpers and option refresh linked (1548
  masked differences). Specializing the two ANM factory branches
  preserved the size and did not improve the comparison. Current
  blockers are the native inlined VM handle/lookup paths, the stack
  frame and register allocation. No runtime validation or exact
  credit for Rebuild.
- The option table at Player+0x47940 has normal/focused ten-entry
  Vec2 slices starting at +0x40/+0x90, indexed by a character row
  and the triangular formation start for the current option count.
  The character-2 orbit update matches 199-byte extent but differs
  at eight byte offsets. The separate natural polar helper still
  differs from the native x87 code generation.
- ActivateOptionAnimations, ResetOptionAnimations and
  RequestOptionRefresh passed their scoped cold regression after
  the Player and PlayerOption layouts were extended.

## Adjacent player and ANM boundaries

- Player::EnterBombPhase is exact at 0x0045D590 (70 bytes).
  The native timer writes current, fraction, then previous;
  FrameTimer::Set uses a different order. Both the regular bomb
  path and the card-triggered path call this entry.
- The card option callback at 0x0045DDE0 is installed at
  0x0040B3A3 in the ability card's setup. It updates relative
  offsets while unfocused and reuses them while focused. The
  current candidate is 98/91 bytes; the native stores and reloads
  of the offset pair are not yet reproduced.
- AnmId::Delete is exact at its separate 18-byte boundary, with
  one REL32 field to DeleteAnm. This does not prove the inlined
  deletion path in PlayerOptionController::Rebuild. Five existing
  ANM handle units passed their scoped regression.

## Continue-path linked comparison

- With the three submenu sources and the new player option graph
  linked, PauseController::UpdateMenu in
  `build/probe/dots-pause-menu-player-options` is 6260/5720 bytes
  with 4675 masked differences. It still calls the actual Rebuild
  candidate out of line. The older 5812-byte graph lacks that
  support, so size alone is not progress.
- In the candidate continue branch LTCG folds SetBombs, SetPower and
  AddPower into UpdateMenu; the original calls all three at
  0x0045A2FA, 0x0045A310 and 0x0045A31E. SeekSeconds also still
  uses a stack double instead of the native XMM1 call.
- The standalone AddPower variants that named the power result and
  changed the return structure only improved 122 to 121 masked
  differences and kept the wrong early-return frame. The original
  maintained source was retained. Next compare the continue-call
  boundaries without whole-suite replays, then return to RunScript
  once this caller graph has yielded its remaining useful evidence.

## Genuine callers of AddPower

- The real pause-menu caller plus only GameContinueResources still
  inlines the continue resource calls; the standalone AddPower
  contribution stays 140/144 bytes, with 122 masked differences.
- Two more direct callers now have natural source. MSVC RTTI ties
  0x0040A0B0 to AbilityCardDangoInf slot 0 and 0x0040D390 to
  AbilityCardPowerMaxInf slot 4. They grant 50 and 100 power
  respectively, then use the actual option Rebuild edge. Isolated
  candidates are 110/103 and 107/100 bytes; the target sound pan
  is passed through XMM2. Linking SoundQueue makes the Dango entry
  smaller by moving the action below a helper, not by matching it.
- Compiling with the actual Dango caller and GameContinueResources
  preserves the same 140/144-byte AddPower contribution, so that
  genuine caller does not solve its frame. The player layout's
  Vec3 at +0x620 is now typed; four scoped player owners still pass.
  None of the card or AddPower candidates earns exact credit.

## Preserve the continue-call boundaries

- In a focused UpdateMenu graph using GameContinueResources as the
  only support source, ordinary LTCG inlines all three resource
  routines. Marking AddPower out of line restores one call. Keeping
  SetBombs and SetPower out of line as well restores their native
  order before AddPower, with ECX holding the run object and the
  integer arguments on the stack.
- The focused bodies are 5312 bytes before, 5236 with just
  AddPower retained and 5184 with all three boundaries retained.
  The last body is not exact (4110 masked differences against
  5720); do not compare these focused sizes with the much larger
  graph that also links submenus and Rebuild.
- The standalone exact SetBombs and SetPower units both still pass.
  Repeating the same composed pause graph used for the 6260-byte
  baseline gives 6132/5720 bytes and 4515 masked differences (down
  from 4675). All three direct resource calls and the direct Rebuild
  call survive in that graph. The non-exact probe's draft target
  bindings are not evidence of exactness. Next examine the original
  XMM1 SeekSeconds edge rather than changing the global profile.

## Private BGM seek call from PauseMenu

- With UpdateMenu as the genuine entry and SoundBgmSeekSeconds as
  its only support, LTCG compiles a 241/241-byte private SeekSeconds
  contribution, with 13 resolved-field candidates and nine masked
  differences at the unlock epilogue. Keeping the seek out of line
  preserves a real caller edge that loads seconds into XMM1 and the
  stream into ECX. Without the boundary the caller inlines the seek
  even though the private contribution is emitted.
- The composed pause graph with SeekSeconds linked also calls it
  directly with XMM1/ECX. UpdateMenu is 6124/5720 bytes with 4506
  masked differences; the three resource calls and Rebuild still
  survive. For the 241-byte seek owner, the register pops still move
  ahead of the critical-section leave test instead of following the
  native unlock path. This is not an exact unit. A genuine sound
  caller is the next useful context for the epilogue; do not add
  inert locals or stack padding.

## ANM interpreter UV paths

- Both native UV paths (opcode 418 and the per-frame update) pass
  pointers to the original Vec3 corners directly. The normalizer
  uses x and y; it does not receive a separate Vec2 temporary.
  The C++ helper signature now reflects both native callers, and
  its exact unit still matches all 61 bytes and both fields in two
  scoped cold replays.
- The interpreter now emits four normalizer calls in each path,
  as in the native dispatch. In the same focused Vector2Polar
  graph, the direct-pointer loop produced 13504 bytes and 11854
  masked differences; expanding the two native call sequences
  produced 13536/14162 bytes and 11834 masked differences. The
  full interpreter is not exact. These sizes are not comparable to
  earlier probes using different supporting sources.

## ANM game-speed setter

- The RunScript's two exits now call the native speed setter.
  The real caller supplies the game-speed state, and LTCG lowers
  the float to XMM1 and specializes the reference to the absolute
  game-speed global. SetAnmGameSpeed at 0x0043A200 is exact:
  nine bytes with one DIR32 field in two scoped cold replays.
  This verifies the setter only, not RunScript or the ECL caller.

## Shared native ANM interrupt scan

- Frame-entry interrupts and the interrupt-wait opcode now converge
  on one label scanner inside RunScript, as at the original
  0x00478806. The scanner tracks the current byte offset and the
  fallback -1 label's offset while walking the same stream. It
  resumes after the winning marker or follows the existing wait
  path if no marker is available.
- With Vector2Polar and the actual speed setter linked, the former
  helper graph was 13560/14162 bytes and 11867 masked differences.
  The early shared block is 13600/14162 and 11880; the alternate
  late block was 14568/14162 and 11939. Retained the early
  shared block for the native control-flow shape, not as a byte
  match or a reduction in differences.
- Scoped regressions still pass the speed setter, UV normalization
  and both script accessors. No full replay or runtime validation.
- The genuine SoundManager::Tick entry gives the same 241-byte
  SeekSeconds candidate and nine unlock-epilogue differences as
  PauseMenu. Do not repeat that caller probe without a new
  hypothesis about the unlock ordering.

## ANM UV boundary in the composed graph

- Adding the real UV and script-access sources to the interpreter
  initially inlined all eight normalizer calls, producing a
  15012-byte candidate with 12579 masked differences. Preserving
  the native out-of-line normalizer retains all eight calls and
  reduces that same graph to 14544/14162 bytes and 11874 masked
  differences. The 61-byte standalone UV owner and 9-byte
  real-caller speed setter still pass scoped strict regression.
- The native interrupt scan calls GetLoadedFile and GetScript
  out of line. Retaining those boundaries in the same composed
  graph restores the two calls in the shared scanner and brings
  RunScript to 14504/14162 bytes with 11873 masked differences.
  Both script-accessor units and the speed setter still pass.
  The interpreter is non-exact; its two dispatch tables and
  operand operation code generation are still open.

## Open questions

- Is the critical-section table at 0x00521660 standalone or part of a larger
  global object?
- Which production flags beyond `/O2 /Oy- /GL /GS /MT /EHsc` were used, and
  why is the log buffers' frame 4 bytes larger than their arrays?

### RunScript dispatch destination audit

- Grouping opcodes by dispatch destination (rather than absolute address or
  remap-byte value) shows that the low bank already agrees: all 52
  nondefault destinations and all defaults for -1 through 299 match as
  partitions. The previous build used three indirect tables rather than
  two and merged six groups in the high bank.
- Constant render-mode cases 600–610 and 612–614 now enter separately and
  share the original width, size or allocation tails. Case 611 already
  entered separately. Cases 600–602 allocate 56 bytes per element;
  609–610 allocate 48. The composed probe restores a single upper
  indirect table, with 78 of the original 83 nondefault high-bank
  destinations after including explicit comparison paths. Defaults still
  agree. The three remaining merged source groups are 300/301,
  500/501/502/503 and 505/506.
- Distinct render cases with shared tails measured 14,673/14,162 bytes
  (12,050 masked differences); duplicating their full bodies measured
  15,217 bytes. The 14,504-byte predecessor was smaller but had an extra
  dispatch bank and eleven fewer distinct destination groups. These
  counts describe control flow, not byte or relocation exactness.

- The separate 300/301 sprite paths now give both banks the native opcode
  ranges (-1..213 and 301..614, with 300 on a separate equality branch).
  Decode/randomize in the original callback branches, then share the
  fallback-sprite selection and frame stamp. The native regular path
  indexes the manager's loaded-file array at the call site; it does not
  call GetLoadedFile here. Partition comparison leaves only the two
  merged groups in the child-spawn family. The composed candidate is
  14,854/14,162 bytes; it is not exact.

- Cases 500–504 now decode their own script ID and pass their native
  constant to the original factory, indexing the loaded-file array
  directly. 505/506 use their own factory and handle lookup before the
  shared position writes. The original also dereferences that result
  without a null check; no new policy was added.
- The resulting probe has identical opcode-to-destination partitions in
  both banks: 52 low-bank and 83 upper-path nondefault destinations
  (including 300), with identical default coverage. All 215 low-bank and 314 upper-bank
  selector bytes also match individually. This proves dispatch reachability only, not source-order placement or case-body equality.
  The composed candidate is 14,954/14,162 bytes with 12,351 masked
  differences. Scoped SetSprite, Next32 and GetLoadedFile regressions
  still pass.

### Exact float operands in the real interpreter graph

- The older isolated stack/x87 measurement above is historical.
  ReadFloatOperand (0x00477EA0) now passes two scoped strict replays of
  all 824 bytes and 62 fields using the actual RunScript entry and
  AnmOperands support contribution. Its private XMM1 input / XMM0
  result is a normal LTCG specialization.
- Take the VM's scale snapshot before requesting each random sample,
  matching the native read order for both generators. The coordinate
  expressions retain their original global bindings. The native
  table, both RNG float call targets, the 32-bit conversion constant
  and the GetRotation call all resolve. The RNG float function bodies
  remain non-exact candidates; this only verifies this caller's edges.
- The three other exact operand readers passed scoped regression.
  RunScript itself remains a candidate despite matching selectors.

- Link the recovered operand source and retain its four native calls out
  of line. Without that placement LTCG inlined the operand hot paths;
  with it, the composed RunScript is 14,138/14,162 bytes (10,929 masked
  differences), with all 529 selector bytes still identical. The direct
  ReadFloatOperand, ResolveFloatOperand and ResolveIntOperand call
  counts agree (97, 22 and 13); ReadIntOperand is one short (87 vs. 88).
  All four canonical operand units passed after the placement change.
  The first low-bank native entry blocks are laid out as 200, 201, 6,
  4, 3 and 7, versus 6, 7, 100, 101 and arithmetic in the candidate.
  Compare the integer call by opcode and inspect a bounded ordering
  change before attempting any whole-function reshuffle.

### ANM time-shift opcode

- Opcode 6 calls FrameTimer::AdvanceFraction (0x00402A60), rather than
  writing the three timer fields directly. Its real caller supplies the
  negated decoded integer as a float in XMM1. The out-of-line natural
  implementation passed two scoped strict cold replays, 23/23 bytes and
  no address fields. ReadFloatOperand still passes its scoped replay.
- The previous 87 vs 88 ReadIntOperand count is an optimizer merge:
  604/605 and 611 still decode their own mask bit and input slot, but their
  tails converge at the same call in the candidate. No operand decoding
  is missing on those paths.

- A bounded low-bank order change puts the direct/count branches first
  and the three-operand math before in-place math. The real-operand
  graph places 200, 201, 6, 7, 100, 101, then 112–121 and 102–111;
  in the target, 4 and 3 also occur between 6 and 7. The 529 selectors
  still match. The measured sizes are both 14,106 bytes; the new order
  is +22 global masked differences (11,017 versus 10,995) but keeps the
  observed ordering for these two groups. No whole-body match claimed.

- Link both real timer owners and keep their native calls out of line.
  All 12 comparison cases now share the single taken-branch SetFrame
  tail, preserving their own comparisons, including unordered floating
  cases. Composed direct counts agree: one Tick, one post-increment,
  one post-decrement, four SetFrame, two timer copies and one
  AdvanceFraction. The candidate is 13,926/14,162 bytes (11,194 masked
  differences) with unchanged 529 matching selector bytes. Timer Tick,
  SetFrame, copy and AdvanceFraction passed scoped regression.
- The post-increment leaf still measures 108/104 bytes in this real
  graph: both expression orders and a local step emitted a separate
  load/add instead of the native memory-operand add. Keep its original
  natural implementation while retaining its distinct call.

- Opcode 129 now evaluates the float operand and resolves its storage
  before calling AddNormalizedAngle, in the native order. The real
  RunScript graph keeps the call and LTCG emits XMM0/XMM1 arguments and
  an XMM0 result, even though this site passes zero as the second input.
  The 82-byte leaf and its three original angle constants passed two
  strict scoped cold replays. Existing angle owners (add, set,
  normalize) passed their scoped regression.

### Upper-bank entry layout

- Put the speed control and child-creation families before regular sprite
  and color handlers, matching the start of the upper native bank more
  closely. In the same real operand, timer and angle graph, this measures
  13,918/14,162 bytes and 11,218 masked differences (from 13,914 and
  11,253). Both remap tables still match all 529 selector bytes.
  Individual child and primitive entries are still interleaved
  differently by the compiler.

- Opcodes 415 and 416 decode z/y/x or y/x, then call the original
  scalar motion setters instead of assigning aggregates in the
  interpreter. SetAngularVelocity is 26 bytes and SetScaleVelocity is
  21, each with no address fields; both passed two strict scoped
  cold replays in the same real RunScript graph. Its two selector
  tables still match; the body is 13,898/14,162 bytes and not exact.

- Opcodes 123 and 131 call separate natural RNG scaling wrappers.
  The single-caller graph specializes both wrapper receivers to the
  global effects generator and reloads ECX inside the wrappers (five
  extra bytes apiece), instead of preserving the native incoming
  receiver. They are 34/29 and 32/27-byte candidates, not exact.
  The signed-angle wrapper also has several native callers in the
  as-yet unnamed 0x00430D30 owner; do not substitute an artificial
  extra caller. The real composed RunScript candidate measures
  13,838/14,162 bytes (11,232 masked differences).

- The real motion owner now retains the UpdateMotion call from RunScript.
  Use the freshly computed UV value for both the first store and the
  wrap tests, as in the original. The real graph naturally reloads
  game speed without a volatile view. UpdateMotion measures 522/514
  bytes, 170 masked differences, with its first 294 bytes matching
  after normalization. The two scale paths explain the extra eight
  bytes (separate load/add instead of a memory-operand add); reversing
  the scale expression did not alter placement. The volatile variant
  measured 574/514 and was discarded.
- This composed RunScript measures 13,958/14,162 bytes with 11,185
  masked differences. The separate real GetQuadCorners probe did not
  close its 65 masked differences, which include the native frame slot.
  Scoped rotation, UV normalization and float operand replays passed.

- UpdateMotion now matches all 514 bytes and 11 address fields in the
  real RunScript graph, twice under scoped cold replay. Compute each
  final scale as one expression before publishing the dirty flag and
  storing the component. This produces the original memory-operand add
  and register sequence; reversing the operands alone did not. The
  GetRotation regression passed in its canonical graph.

- Opcode 411 uses the normalized-angle initializer at 0x00404C20
  for its goal, current Z angle and zero tangent. Recover this as an
  explicit initialization operation so other callers of the existing
  raw Angle constructor do not silently change semantics. The
  initializer matches all 77 bytes and three constant operands
  in two scoped strict cold replays of the real interpreter.
  AddNormalizedAngle and UpdateMotion passed scoped regression.

- With the real angle interpolator owner linked, LTCG previously
  inlined all seven setup calls in opcode 411. Keeping the native
  out-of-line boundaries restores one call to each setter and Reset,
  and each callee still matches its original bytes in this graph.
  Canonical Reset and SetGoal also passed scoped replay. The composed
  interpreter is 13,966/14,162 bytes with 11,200 masked differences
  (versus 14,022 and 11,152 with the inlining), and still matches
  all 529 selector bytes. This verifies call structure, not the
  interpreter's complete body.

### Every-frame interpolation in the actual interpreter graph

- Restore the original dirty-flag publication order on the paired
  scale and angle channels and retain the native UpdateInterpolators
  call. The complete real RunScript graph with the actual vector,
  scalar, angle and integer step owners produces a 524/517-byte
  candidate (282 masked differences). The native 12-byte scratch
  frame, absence of a security cookie, and first 176 normalized bytes
  arise naturally in this graph, with the normal compiler profile.
- Three Vec2 returns load the known scratch locally instead of
  reading back through EAX, and the final angle copy uses SSE instead
  of integer moves. Compiling the aggregate callees as normal support
  measured 544/517 and brought frame differences back; retain LTCG.
  An explicit component-by-component rewrite also performed worse in
  the standalone diagnostic and was discarded.

- The real float step now computes the Hermite weights before
  multiplying by the corresponding values, matching the original
  single-precision association. The acceleration path captures its old
  tangent and publishes the new tangent before initial and value.
  Velocity, acceleration, Hermite and easing return their own result.
  The full interpreter graph measures 472/496 bytes (389 masked
  differences). An expanded inline timer with an explicit unity
  temporary measured 468/496 with 393 differences and was discarded.

- IntInterpolator now captures its prior value and goal, writes the
  accelerated tangent before updating the initial value, and keeps the
  original goal-first order of the Hermite sum before truncation.
  The real graph measures 466/478 bytes and 332 masked differences.
  Scoped InterpolationFactor, FloatInterpolator::Reset and UpdateMotion
  replayed cleanly. The composed RunScript is 13,806/14,162 bytes
  with all 529 selector bytes still matching. Neither step nor the
  complete interpreter is exact.

- Vec2Interpolator::Step now evaluates the two components into one
  result and publishes it once. Its acceleration branch keeps the
  original tangent for both components before updating the tangent.
  In the same complete RunScript graph, it moved from 645/604 bytes
  (467 masked differences) to 598/604 bytes (430 differences).
  UpdateInterpolators remains 524/517 in that graph; this refinement
  does not by itself restore the caller's EAX result-copy layout.

- The paired scale interpolation opcodes now call the original
  two-float initializer at 0x00461530 after reading y then x.
  Vec2::InitializeComponents keeps the existing raw inline constructor
  unchanged for other uses. The leaf matches all 12 bytes, with no
  address fields, twice in the real interpreter graph. UpdateMotion
  also passed its scoped regression. An explicit three-axis scratch
  experiment regressed Vec3Interpolator from 768 to 906 bytes against
  823 and was discarded.

- With the real 3D setup owner linked, each of the seven setters/Reset
  is now called at the four original interpreter sites rather than
  hidden behind a shared C++ wrapper or inlined into the interpreter.
  The full graph preserves all 529 selector bytes. Six of the seven
  setup contributions match the target bytes in this graph; SetGoal
  keeps its canonical match but has eight different bytes here.
  Scoped SetInitial, Reset and the 2D initializer pass. The extra
  support changes optimizer choices across RunScript (12,110/14,162
  bytes), so do not compare that size directly to the previous graph
  or treat it as an exact interpreter.

### Real script inverse trigonometry calls

- Opcodes 127/128 now resolve the destination before calling their
  separate acos/atan wrappers. LTCG generates the original XMM0
  float-to-double/double-to-float sequence and the correct precise
  CRT call. Each 14-byte wrapper and its address field passed two
  scoped strict cold replays using the actual RunScript entry.
- In the 2D timer experiments, sharing completed endpoints measured
  618/604 bytes with 449 masked differences; separately copying the
  member result measured 624/604 with 460. Keep the 598-byte
  candidate. A shared-result rewrite of the integer triple (820
  instead of 804, 779 versus 749 differences) was also discarded.

- Both floating-remainder cases now read the divisor first, resolve
  storage before the math call, and retain the actual shared 54-byte
  wrapper. Its one original CRT call passed two scoped strict
  replays. The three adjacent sin/cos/tan handlers call their native
  owners; each compiled wrapper is 14/23 bytes in this graph because
  its prologue differs, so none of those three has exact credit.
  The full graph is 11,994/14,162 bytes and the 529 selector bytes
  continue to agree. The inverse trigonometry regressions pass.

- Opcode 130 writes the polar components directly through the two
  resolved destination pointers in the native fastcall boundary.
  The natural C++ leaf uses sin/cos (86/39 bytes); the native combined
  x87 operation is not exact and no assembly was introduced. In the
  same graph, the RunScript candidate moved from 11,994 to 11,958 bytes
  (11,827 to 11,824 masked differences).

- Rechecked both child factories in the real interpreter graph:
  CreateFromVm is still 246/246 bytes with eight differences; CreateChild
  started at 329/329 and 46. Corrected the child-list auxiliary link
  guard: the native branch skips the write when the existing field is
  null, like the other ANM list insertion methods. That block now
  matches and the candidate has 45 remaining differences.

- Immediate rotation (401) and scale (402/429/434) handlers now set
  their dirty flag between decoding and storing the final component.
  The position polar interpolation (433) sets duration, tangents,
  mode and initial position before decoding the goal, then sets goal
  and resets, as in the native caller. The unchanged-support
  interpreter moved from 11,954 to 11,934 bytes with three more
  masked differences; all 529 selector bytes still match. Scoped
  Vec3 mode, AnmId deletion and floating remainder regressions pass.

- For opcode 420, the two tangents are decoded first and the goal
  vector is read only after the duration, mode and initial position
  have been installed. Opcodes 425/426 enable motion after decoding
  the operand but before storing the UV velocity. In the same
  composed graph, this improves RunScript from 11,934 to 11,926
  bytes and from 11,867 to 11,826 masked differences, with all
  529 selector bytes retained. The full body remains non-exact.

### Quad snapping in the real renderer graph

- SubmitQuad now takes the incoming corner coordinates before the
  first offset pass, retaining both intermediate stores and the
  separate camera offset. Snap subtraction precedes float narrowing
  and publishes the paired coordinates in native order, while keeping
  a standard C++ rounding operation. The existing compiler emits an
  external nearbyint call, not the original inline x87 sequence.
- Same real render-state/batch graph: baseline 2,256/2,552 bytes
  (1,950 masked differences); snapping alone 2,224 (1,956); with
  corner snapshots 2,256 (1,944). ApplyRenderState, FlushSprites and
  QueueSprite pass scoped strict regressions.

### Pause exit and continue publication

- UpdateMenu's three exit-path deletes now call DeleteAnm directly and
  clear each ID at the caller, as at 0x459530, 0x45A1AE and 0x45A1C3.
  The continue path clears score, decrements remaining continues, and
  publishes the capped used count once. The result-menu branch selects
  the cursor after applying its disable rules, at a common call site.
  Same composed graph: 6,124/5,720 bytes, 4,521 masked differences
  (baseline 4,506). This is a structural candidate, not exact.
- Vec2 Step's negative and advancing paths evaluate the mode, whereas
  zero duration and completion return initial/goal without writing
  value. Completion uses current/previous/fraction order in the inline
  timer set. In the real RunScript graph, explicit frame endpoints and
  return-by-member gave 620/604 bytes (451 masked differences);
  eliminating the acceleration tangent snapshot gave 596/604 (431).
  Both were reverted in favor of 598/604 (430).

### Two-color quad publication

- SubmitQuad color modes 2 and 3 first publish corners 0 and 3, then
  write only the final colors to corners 1 and 2. The original does not
  pre-fill a horizontal gradient and overwrite it for mode 2. Same
  graph as the snapping probe: 2,256/2,552 bytes, 1,948 masked
  differences (baseline 1,944); the whole renderer remains a candidate.
- Seven strict scoped regressions passed: the pause state, pause
  substate, cursor disable and ANM ID delete owners, plus render-state
  application, sprite flush and sprite queue.

### Normal pause overlay restoration

- The ordinary unpause path in state 18 now resolves the secondary GUI
  overlay, enables its own hierarchy flag and calls EnableHierarchy only
  on its children. Keep the separate ShowGuiOverlay call on continue.
  After showing a dialogue, reread g_Gui as the original does.
- The composed graph now contains the observed FindVm and recursive
  EnableHierarchy calls at the first site and the out-of-line
  ShowGuiOverlay call at the second. The whole body remains a candidate:
  6,204/5,720 bytes, 4,633 masked differences (previously 6,124/4,521).

### Native ANM deletion call boundary

- Preserve the original direct DeleteVm child calls in DeleteAnm.
  The DeleteVm body was previously expanded one level in the composed
  candidate even though the target calls it at 0x488D37. The out-of-line
  version keeps recursion in its own owner and restores the child loop.
- Deletion entry probe: 141/90 to 87/90 bytes; 117 to 70 masked
  differences. The native frame slot and scheduling of the first
  child load still differ. In the same composed UpdateMenu graph,
  6,204/5,720 drops to 5,948/5,720, and 4,633 masked differences drop
  to 4,285. Neither owner is exact.
- Scoped DeleteVm, AnmId::Delete, AnmId::EnableHierarchy,
  AnmId::Resolve and PauseSubmenuC::Initialize all pass.

### Player option VM rebuild

- The main and secondary option loops now retain independent creation
  paths and mark old animation roots for deletion before calling
  DeleteVm on their children. In the main loop use the player snapshot
  from before construction for formation/ANM input, then reload the
  global player after publishing the new option state.
- Same Rebuild owner graph with handle and refresh support:
  1,431/1,838 bytes and 1,546 differences before; 1,847/1,838 and
  1,505 after. Both paths issue LoadPrototype and RunScript and both
  use direct child DeleteVm calls. Full body not exact.

- Rebuild now writes the target Y then X before publishing the current
  position. At 0x45DC2C the native call passes the source controller on
  the stack and uses the current player as the receiver. Keep this
  as a distinct RequestOptionRefresh call, not an expansion of its
  16 writes. The refresh owner still matches 84 bytes in two strict
  scoped cold replays with the corrected argument type. The composed
  Rebuild owner is 1,786/1,838 with 1,510 masked differences. The
  containing UpdateMenu comparison is unchanged (5,948/5,720; 4,285).

### ANM flip and alpha operand order

- Opcodes 308 and 309 compute the negated component, publish the
  corresponding flip and scale-dirty bits together, and then store
  that component. For 409/414 and 417 the duration has been decoded
  before taking the current alpha to start interpolation.
- Same interpreter graph as the Hermite and UV order probe:
  11,926 to 11,910 bytes (target 14,162); 11,826 to 11,821 masked
  differences. Both selector banks still match all 529 bytes.
  The interpreter remains non-exact. Three affected scoped units pass.

### Render mode as a real opcode call

- Opcode 304 now keeps SetRenderMode out of line as at 0x47B682.
  Coordinate mode is published first. Resolution mode is assigned
  only for 20..32 and 37..45 and otherwise retains its prior value.
  The actual RunScript graph gives the helper 117/125 bytes
  (119 masked differences); a branch-local flag load gave 119/125
  with 120 differences and was not kept.
- Splitting the call moves the interpreter from 11,910 to 11,790 bytes
  and 11,821 to 11,834 masked differences. Both selector tables still
  match all 529 bytes. Neither body is exact; scoped motion and
  angle initialization still pass strictly.

### Ordinary quad position and transform boundaries

- CalculateQuadCorners retains the call to GetPosition, which publishes
  all three position components before its direct TransformPosition
  call. The first/third corner Y additions put the position operand first,
  matching the native arithmetic order used at 0x47EC8F and 0x47ECDE.
- GetPosition in the GetQuadCorners → CalculateQuadCorners graph is
  103/103 bytes and 52 masked differences, versus 503 bytes and 489
  differences with the inlined transform. A staged aggregate copy gave
  124 bytes and 113 differences and was not kept. The larger corner
  owner still measures 1,028/1,120 bytes in that graph.

### Interpreter quad calls and post-tick ordering

- In the real RunScript graph with AnmQuadDispatch, both the immediate
  and per-frame UV paths reach the separate GetQuadCorners owner.
  The inherited position Y addition uses the delta as its first
  operand, and the post-tick path calls the single callback it looked up.
- The same expanded graph moves RunScript from 12,004 to 11,766 bytes
  and 11,760 to 11,791 masked differences. All 529 selector bytes still
  match. GetQuadCorners is 100/100 bytes including its four-entry
  table, with 19 masked differences. Neither owner is exact.
- Slowdown, UV normalization, motion and timer copy pass scoped strict
  regressions; the position batch also passes rotation and inherited
  position. No full replay.

### Parent-aware position transform

- TransformPosition now uses the native separate Sin and Cos routines,
  reads the parent angle at each call, and retains the TransformPosition
  → GetPosition recursion. Full- and half-resolution modes share the
  same three component writes; other modes bypass them. Display origins
  are the first addends as in the native tail.
- Same real quad-position graph: 428/463 bytes and 315 masked
  differences before; naively combining the resolution tests gave
  437/463 and 331; sharing the scale tail without repeating the range
  test gives 416/463 and 141. Still not exact.

### Shared world-quad submit and cleanup

- DrawVm modes 5 and 7 now share the source tail that submits the
  prepared quad and then resets RHW, as at 0x481381. Mode 7 passes
  flag 2 to preserve the per-vertex fog colors. The full-fog comparison
  is on the ordered >= 1 branch, with interpolation on its other edge.
- Same composed renderer graph: 2,968 to 2,964 bytes (target 2,824
  including tables), 2,389 to 2,400 masked differences. The compiler
  still duplicates the prepared submit call, so this is a source-path
  restoration, not a claim that the generated branch layout is exact.
- Additional two-caller GetQuadCorners probe (DrawVm and the quad
  dispatch owner) did not resolve the ABI/layout question: 92/100
  bytes and 67 differences. Do not replace the existing 100/100,
  19-difference RunScript-graph result with that other graph.

### Projected fog vertex colors

- Fogged colors now publish BGRA channels at the output vertex.
  In solid modes, the distance fade changes only alpha and the other
  vertices receive the first vertex's final packed color. The gradient
  modes write their two endpoint colors first, then copy to the two
  interior corners in the native order. Unfogged endpoint colors
  are still written as complete D3DCOLOR values.
- Same projected-geometry and submit support: 2,248 to 2,268 bytes
  (target 2,428 including switch destinations), and 2,190 to 2,143
  masked differences. Render state, sprite queue and sprite flush
  pass scoped strict regressions; projected fog remains non-exact.

### Projection context snapshots

- CalculateProjectedQuad still calls projection once for the origin
  and again for the reference point only after accepting the depth.
  Each call now gets its viewport and matrices from one context
  pointer; the second call rereads the global like 0x47F1FA. Keep
  this as a distinct callee of the sprite/fog draw paths.
- In the same fog caller graph the body stays 1,044/1,174 bytes
  and 994 masked differences, with 26 versus 29 linked fields.
  A one-expression matrix constructor dropped the candidate to 981
  bytes without reducing differences, so keep the identity matrix
  followed by translation.
- Two more GetPosition experiments isolated scalar addition staging
  and expression operand order. Both emitted 97/103 bytes with 95
  masked differences in the same position caller, so keep the
  103-byte body with 52 differences. No matching claim for either
  position composition or projection.

## Resume snapshots in the pause menu

- The 0x45A0AE path reuses the game thread checked for replay playback
  unless the sound-clock call ran, in which case it reloads that pointer.
  Both resume paths read the GUI owner before publishing restored ANM
  speed. The ordinary unpause path reloads the GUI after showing dialogue
  before walking its overlay, and uses a single card-shop snapshot.
- The composed UpdateMenu graph remains a candidate at 5964/5720,
  with 4310 masked differences (previously 5948/5720 and 4285).
  Keep the native read/write order without claiming a whole-function match.

## Pause name-key dispatch

- The target handles letters and the space key before testing backspace
  or submit (0x459949 onward). In the append path it stores the character
  before publishing the length, selects submit when reaching eight, and
  at capacity replaces the last character without changing the length.
- UpdateMenu remains 5964/5720 with 4296 masked differences, down from
  4310 in the preceding snapshot graph. Scoped strict PauseState,
  PauseSubstate, submenu A draw, submenu C init and help tick pass.

## Native RGB interpolation edges in RunScript

- Opcodes 408 and 413 construct the starting BGR color, resolve
  blue/green/red, construct the goal, and then decode duration before
  passing the raw mode byte. With the two real color owners linked,
  the interpreter retains four direct AnmRgb calls and one direct call
  to each of the primary and secondary interpolation owners.
- The expanded graph measures 11766/14162 with 11820 masked differences
  and all 529 selector bytes matching. This is not full-function
  exactness. Scoped AnmRgb (26 bytes), UV scale setup (128 bytes), and
  UpdateMotion (514 bytes, 11 address fields) all replayed strictly.

## Separate Vec2 output-step owner

- Target caller 0x42E5A0 calls 0x4396A0 at 0x42E6FF and
  0x42E734. Both calls pass a scratch Vec2 on the stack and consume the
  scratch fields directly after the call, not through EAX. This does
  not establish a replacement for the aggregate-return Step used by ANM.
- In acceleration, keep the original horizontal tangent across the
  position update and publish initial.x before initial.y, then update
  tangent x/y. The isolated Easing-supported probe keeps the 617/604
  extent. The compiler still hoists the tangent reads; masked
  differences are 513 versus 508 before. Retain the original source
  update order, without an exact claim. Scoped InterpolationFactor
  matched all 1700 bytes with 132 address fields.

## Scale and secondary alpha setup calls

- Opcodes 412, 430 and 435 decode y, x and duration before calling
  their scale setup owners, then publish the dirty flag. Opcode 435
  takes its start value from the primary scale, as at 0x47AF24.
  Opcode 414 uses the existing direct secondary-alpha setup.
- With AnmScaleInterpolation added to the measured real RunScript graph,
  there is one direct call to each of these four owners. RunScript
  measures 11738/14162 with 11824 masked differences and 529/529 selector
  bytes. Four scoped strict runs confirm the three 128-byte scale
  owners and the 133-byte secondary alpha owner remain exact.

## Primitive allocation and ring vertex setup

- Preserve the original direct InitializeRing and AllocateCustomData
  boundaries. The expanded real RunScript graph contains one ring call
  and two allocation call sites (the compiler merges the ribbon operand
  arms; the target has three allocation sites). RunScript stays at
  11738/14162, 11824 masked differences, and 529/529 selector bytes.
- Inside ring setup (0x483447 and onward), clear vertex Z before writing
  UVs, publish radial speed before radius, and apply origin translation
  in Y/Z/X order with the original addend ordering. The real interpreter
  graph emits a 673/620-byte ring candidate. This does not match the
  original x87 math or establish whole-function acceptance.
- AllocateCustomData (35 bytes, one field) and NormalizeTexturePoint
  (61 bytes, two fields) both passed twice in scoped strict replay.
  Three RGB-copy variants were also tried, but the previously checked
  235/222 and 264/251 candidates still have the fewest differences.

## Interrupt label and callback snapshots

- The entry callback uses the slot read before checking for zero. The
  common interrupt scanner tests for a label first and only tests the
  terminator for non-label instructions, matching 0x478823. Exact and
  fallback labels still share the timer/offset restore path.
- Same composed RunScript graph: 11742/14162 with 11807 masked
  differences versus 11738 and 11824 before; 529/529 selectors match.
  GetLoadedFile, GetScript and FrameTimer assignment replay strictly.

## Strip wrap and untransformed vertex publication

- The strip loops at 0x47C4CD and 0x47C6DE enter the positive/negative
  wraps only on strict ordered comparisons. An unordered angle is not
  wrapped, and the corrective wraps share the same attempt counter.
- Modes 24 and 25 write each vertex's color and UV before copying its
  polar position; compute the second vertex's height once, including
  the native negative zero where half-width is zero. The typed pair
  uses the existing 24-byte strip vertex, not a new layout.
- Isolated UpdateStripVertices with the real polar owner: 2121/2098,
  1731 masked differences (before: 2057/2098, 1715; wrap alone: 1739).
  Keep source that represents the native compare and publication
  order; no exactness claim. Adjacent UpdateMotion, Tick, and SetFrame
  pass strict scoped replay. Postfix timer alternatives produced the
  same 108/104 and 111/119 bytes as before and were discarded.

## Main pause confirmation dispatch

- The seven-entry command table at 0x45A47C sends commands 0–5 through
  a single SetSubstate call (0x459489). Unknown selections still reset
  the timer at 0x459490; selection 6 uses the independent exit path at
  0x4594C8. The confirmation pane still tests cancel after confirm.
- The composed pause graph is 5980/5720 with 4343 masked differences
  versus 5964 and 4296 before; source dispatch now represents the
  native common transition, but the whole menu does not match.

## Replay slot lifetime in the pause menu

- The replay-list build uses one filename buffer and walks the actual
  25 slots in order (native 0x459856–0x459886). Increment the filename
  number after the factory call, then write the returned pointer into
  its slot. Cancel deletes and clears each slot in the same walk order.
- The graph with real ReplayLifetime and ReplayChunks linked retains
  two direct inspector calls. UpdateMenu is 5980/5720 with 4337
  masked differences; comparison to the preceding graph is not
  controlled because the support list changed. Some delete sites still
  use a compiler deleting wrapper instead of the native destructor and
  sized-deallocation pair. Keep ordinary C++ delete.
- Scoped ReplayInspector (191 bytes and ten address fields),
  ReplayFreeChunks, PauseSubstate, and both disabled-list owners passed.

## Player option rebuild retains the ANM manager snapshot

- Both option loops reuse the ANM manager for old-VM lookup and
  child deletion. After the new VM runs and is inserted, the routine
  reloads the manager before publishing and resolving the new ID.
  The low-power interruption loop obtains the next manager only after
  interrupting all old secondary animations. Main VM creation writes
  the active and coordinate-mode flags together.
- The same Rebuild graph measures 1738/1838 with 1504 masked
  differences (previously 1786/1838 and 1510). This is a source
  reconstruction of the ownership transitions, not an exact unit.

## Character-2 formation inputs after VM creation

- Character 2 initializes orbit from the player snapshot taken after
  the new animation was run. Read the offset table for angle, normalize
  and publish the angle, then read the offset table again for radius, as
  at 0x45DB3A and 0x45DB92. This avoids a source reload of g_Player and
  a combined retained offset reference.
- Rebuild is 1738/1838 with 1506 masked differences. A separate scalar
  rewrite of the normal/focus offsets measured 1529 differences and
  was discarded. Rewriting the fixed/dynamic handle lookup loops with
  explicit node snapshots generated the same 132/149 candidate and
  was also discarded. Five scoped exact option/handle units passed.

## World-strip depth and device snapshots

- DrawWorldStrip reuses the visibility flags until a flush, then
  reloads them for choosing the depth-write transition. The two real
  Supervisor depth calls stay out of line. Snapshot the Direct3D device
  at the native world/texture points, and retain the original alternate
  origin and UV multiply operand order.
- With Supervisor, render state and batch owners all linked, the same
  probe moves from 1367/1302 bytes and 1098 masked differences to
  1303/1302 and 593; both named depth edges resolve to the original
  targets. The isolated 1302/1302 result is a different graph.

## Primitive renderer calls from DrawVm

- DrawVm calls the screen strip, triangle fan, and world strip owners
  once each at native 0x48164A, 0x481674, and 0x48169E. All three
  remain direct calls with the actual owners in the linked graph.
- Triangle fan takes its Direct3D device snapshot before texture
  lookup, and reloads it after the depth-write flush but before
  clearing the cached depth-write flag. The isolated result is 306/313
  bytes with 239 masked differences, versus 305/313 and 237 before.
- With the primitive owners added to the DrawVm graph, DrawVm is
  2932/2824 (2342 masked differences), fan is 306/313 (250), and the
  world strip specializes to 1259/1302 (1127). These are different
  graphs from the isolated owners and are not whole-function matches.
- Five scoped exact units passed: queue, flush, render state, and
  both Supervisor depth-write transitions.

## World quad depth and device order

- DrawWorldQuad uses the entry visibility snapshot for depth-write
  selection unless a batch flush ran, in which case it reloads the flags.
  It snapshots the device before publishing world Z and reloads the
  texture device and cached ID after flushing the old batch. Keep the
  direct DrawVm boundary, observed in modes 8 and 15.
- In the same supported world-quad graph the extent is 2216/2284
  including switch data, with 1942 masked differences (2220/2284 and
  1937 before). No whole-function match is claimed.

## Prepared world translation and real draw calls

- PrepareWorldMatrix clears scale dirtiness using its entry flags after
  copying/scaling the base matrix. It retains the native order of
  translation addends: own position before the base matrix translation,
  render-origin Y before its own Y offset, and parent deltas as the
  leading addend for each axis. Z replaces the base Z.
- Isolated with GetRotation linked: 706/679 bytes and 609 masked
  differences, versus 707/679 and 607 before. With the genuine DrawVm
  graph and world owners linked, PrepareWorldMatrix is 676/679 with 608
  differences, and DrawVm retains two direct calls to PrepareWorldMatrix
  and two to DrawWorldQuad. DrawVm remains 2932/2824 with 2342
  differences. These are candidate results, not exact credit.
- GetRotation, inherited position, render state, and both Supervisor
  depth transitions passed scoped strict cold replay.

## Quad viewport snapshot and clipping

- SubmitQuad's viewport Y offset is the leading addend. During UV
  publication it captures the render context and the X coordinates used
  by the left/right tests. The top/bottom tests share one viewport-Y
  snapshot and the same three cached Y coordinates.
- Natural source snapshotting produces the same 2256/2552-byte and
  1948-difference result with actual batch/render-state support.

## SubmitQuad color publication tail

- Modes 0, 1, and 4 share the uniform-color stores in order 0/1/3/2,
  and mode 2 joins that path for the final corner. The texture device
  and cached ID are both read after the flush, not before it.
- Same composed probe measures 2236/2552 with 1938 masked differences,
  versus 2256 and 1948 before. Scoped flush, queue, render state,
  and UV normalization all pass.

## Direct quad queue call

- Native SubmitQuad applies render state and then calls QueueSprite
  at 0x47E6B5; the previous LTCG graph expanded its six-vertex loop
  into SubmitQuad. Keeping the real call gives a 1992/2552-byte
  candidate with 2019 masked differences. The byte metric includes
  the removed inlined contribution and still does not establish exactness.
- The scoped batch owners remain exact: QueueSprite 229 bytes,
  no address fields; FlushSprites 205 bytes, eight fields.

## Random polar and inherited script state

- Opcode 131 reads lower then upper bounds, draws the signed radius
  factor before computing the span, draws the angle separately, then
  resolves and writes X before Y. Native calls a no-op constructor at
  0x404D00; LTCG discards the trial out-of-line empty Vec2 constructor,
  so that experiment was not retained or credited. The candidate still
  uses x87 for the multiply/add where native uses scalar SSE.
- Opcode 508 evaluates an indirect effect operand before loading the
  effect manager. Opcode 509 reads the parent once and copies exactly
  the 0x40-byte VM span ending before positionOffset. The linked code
  retains the same four 16-byte transfers as native.
- The composed RunScript is 11738/14162 with 11824 masked differences,
  versus 11742/14162 and 11807 at the start; selector banks match all
  529 bytes. The body remains a candidate.

- At the actual opcode 508 edge, ApplyEffect keeps the definition's
  signed script ID and setup callback as snapshots. A zero result from
  CreateScript skips the manager lookup, and the existing callback and
  publication path is left intact. With the real FindVm body linked,
  the short RunScript graph measures 316/300 bytes with 279 masked
  differences before and after. This does not certify the failure path
  or mark ApplyEffect exact.

## Pause replay cursor and slot publication

- State 11 tests confirm and cancel from the same post-navigation
  input snapshot (native 0x459D1C and 0x459E4E). After popping the
  cursor, the interrupt uses that selection before list bounds are
  restored. State 12 saves before opening the replacement inspector
  and reads the slot index after the inspector returns (0x459ABC–0x459AC6).
- The same replay-lifetime graph remains 5980/5720 with 4337 masked
  differences. This is source recovery without whole-menu exactness.

- SaveReplay snapshots the stage record once, then takes the first
  chunk after copying the record. It reuses that same head for both the
  frame and FPS walks, as at native 0x462138 and 0x4621B3. Keep separate
  streams and post-copy size updates. With UpdateMenu as caller and
  frame/codec support, the extent remains 2134/2032 bytes and the
  masked difference count goes from 1728 to 1725. This is not a
  byte-exact owner or evidence that the game saved a playable replay.

## Vector interpolation operand and publication order

- The ANM Vec2 aggregate-return acceleration path holds the horizontal
  tangent, computes and publishes initial X/Y, then takes the vertical
  tangent for its second use. In the actual UpdateInterpolators call
  graph the result is 598/604 bytes with 429 masked differences, one
  fewer than the baseline. LTCG still schedules some independent stores
  differently; do not conflate this owner with StepInto.

- Vec2 Step stays at 598/604 and 429 masked differences with the
  full RunScript graph too. UpdateInterpolators stays at 524/517
  and 282 masked differences. A separate trial of splitting
  rotation's XY and Z writes around the dirty flag increased the
  direct-entry diagnostic from 547 to 565 or 557 bytes; LTCG still
  moved the flag before the XY stores. Neither variant was kept.

## RunScript UV scroll initialization

- Opcodes 427/428 now keep the current U/V velocity in place and
  pass its address to SetInitial, rather than taking a copy before
  the setters. Each opcode resolves goal then duration and reads
  the raw mode at SetMode. In the real RunScript graph, both sequences
  retain the seven native calls and the original channel field addresses.
- The same composed graph moves from 11738/14162 and 11824 masked
  differences to 11762/14162 and 11812. All 529 selector bytes still
  match; the whole interpreter remains a candidate.

## Pause results and ranked score insertion

- InsertCurrentScore scans one difficulty row against an initial score
  snapshot. Shifting starts with that difficulty, reloads it only for
  another shift, and reloads the score only if a shift occurred. Keep
  the original entry pointer, the eight-space name and terminator, and
  the timing snapshot after _time64. The actual pause caller measures
  237/235 bytes with 176 masked differences (214/235 and 190 before).
  An alternate sentinel loop measured 266/235 and 223 and was dropped.

- In pause substates 2–5, take the GUI then run-score snapshot, publish
  the unsigned maximum unconditionally, and select the result path from
  one mode read. The Extra-stage ranking paths write the stage on entry
  and exit when it is 7 or 9 respectively, and the stage-record branch
  compares/stores one score snapshot. The same composed UpdateMenu graph
  is 6012/5720 with 4385 masked differences (5980 and 4337 before),
  so these are source-order corrections, not a closer whole-body match.

## BGM seek on replay fast-forward release

- ReplayFastForward at 0x461DB0 takes the frame counter before setting
  fast-forward and computes the music frame before looking up the
  stream on release; the clear follows the seek. In the real replay
  caller graph the release block uses the native direct XMM1/ECX
  SeekSeconds call and remains 120/139 bytes with 109 masked
  differences. Moving the held-input branch first kept the size but
  increased the difference count to 111, so release remains first.
- SeekSeconds itself is 241/241 with nine masked differences at the
  unlock tail in this second genuine caller, just as in PauseController.
  Neither owner is exact, and no stack-layout scaffolding was added.

- In pause state 18, bound the used-continue count after clearing
  score and before decrementing the remaining count. After draining
  queued sound commands, read the saved BGM time and then take the
  current stream for SeekSeconds. On command 6, capture the game
  thread after deleting the menu animation but before clearing its
  handle; read replayPlayback from that snapshot. The same composed
  graph remains 6012/5720 bytes and 4385 masked differences.

## ANM parent snapshots before the first tick

- CreateChild takes the transform-parent link once after loading the
  prototype, choosing that link or the parent itself. The same real
  RunScript graph stays at 329/329 bytes and 45 masked differences.
  CreateFromVm stays at 246/246 and eight. Trying to expand the
  render-layer and parent-flag publication sequence instead yielded
  337/329 and 221 differences for CreateChild, and 245/246 and 134
  for CreateFromVm; those forms were not kept.

- RunScript separately snapshots the transform parent on the initial
  slowdown test and on the positive-slowdown path. It compares the
  computed speed after publishing it, preserving the raw clamp.
  The composed graph stays at 11762/14162 and all 529 selector bytes;
  masked differences move from 11812 to 11814. The existing compiler
  already shares four child-mode dispatches in one call and retains
  the separate positioned-child call. Whole-function exactness remains open.

## DrawVm circle dispatch and fan depth state

- DrawCircleFan publishes the center color before its coordinates.
  Before submitting the untextured fan it flushes/disables cached Z
  writes if needed, then independently flushes and sets ZFUNC to
  ALWAYS. Native outline and band do not perform these extra steps.
- With actual circle and vertex-polar support, the fan contains
  three direct FlushSprites calls as native. It is 658/604 bytes
  with 542 masked differences (580/604 and 517 before the missing
  state transitions). DrawVm directly calls all three circle owners
  and stays 2872/2824 bytes with 2240 differences in this graph.

- The two untextured DrawVm branches each snapshot the parent after
  TransformPosition. Rectangle dimensions and circle dimensions use
  one resolution mode/scale read; circles share the dimension update
  before ApplyRenderState while rectangles apply render state first.
  The same composed DrawVm graph is now 2844/2824 bytes and 2219
  masked differences, down from 2872 and 2240.

- Restore the native call to AnmColorVertex::SetPolar at one fan,
  one outline, and two band sites; without the boundary LTCG
  inlined it at all four. With unchanged DrawVm comparison, the fan
  improves from 658/604 and 542 masked differences to 624/604 and
  499. The real leaf is still 83/32 because the original uses x87
  FSINCOS, not two separate trigonometry calls.

## Colored draw dispatch and shadow call boundary

- DrawVm now reads primitive mode, anchors and color mode from one
  packed snapshot after render-state setup. Modes 16/20 use the same
  colored quad call and modes 21/22 use the same shadowed call.
  Secondary color is loaded only on the paths that use it. The
  original dispatcher has one call of each kind.
- Keep DrawShadowedQuad out of line as it is in that dispatch. In
  the added real colored+circle+world graph, the composed DrawVm
  improves from 2892/2824 and 2290 masked differences to 2793/2824
  and 2219. DrawVm is still a candidate. The separate shadow
  contribution compares at 194/194 with zero masked differences.
- DrawShadowedQuad is exact in the actual DrawVm caller graph:
  194 bytes and four fields, including both DrawColoredQuad calls,
  verified in two independent strict scoped cold builds. This
  does not accept DrawColoredQuad or any larger drawing body.

- All four colored primitive owners inline the native depth-write
  transition: conditionally flush the global batch, snapshot the
  device, clear the cache and disable the device state. The composed
  DrawVm comparison is unchanged. DrawColoredQuad is 905/981 and
  852 masked differences (866/981 and 867 before). DrawColoredLine
  is 658/639 and 547 (619/639 and 537 before). The shadow wrapper
  still matches; these underlying primitive bodies do not.

## Pause command input snapshots

- State 6 shares one rising-edge read between confirmation and the
  shortcuts when no command was confirmed. After state-time reset, or
  after the reset shortcut is rejected by IsDisabled, it reloads the
  input mask. Replay-ended mode only tests the final shortcut.
- In the existing replay-lifetime graph, the native read order gives
  UpdateMenu 6044/5720 bytes and 4420 masked differences (6012/5720,
  4385 before). A separate shared-resume-label trial increased the
  difference further and was discarded. No whole match.

- Name-entry states 12/15 now use one action read and separately
  dispatch the literal space key. A full-name overwrite returns
  through its own path; only character appends share the name-length
  update and automatic OK selection. The linked UpdateMenu remains
  a candidate (6060/5720, 4436 masked differences).
- A separate MenuCursor::Move attempt with explicit count/wrap
  snapshots and a local selected value produced 123/121 bytes with
  111 differences. The smaller-difference member-based source is
  retained; no cursor exactness is claimed for Move.

## Positioned child handle resolution in ANM scripts

- Opcodes 505/506 resolve the temporary returned handle through the
  existing AnmId::Resolve operation before entering their shared XY
  write tail. The retail sites inline this wrapper: each calls FindVm
  directly and clears the temporary handle on a failed lookup. There
  is no new null guard on the subsequent position writes.
- With actual Resolve and FindVm support in both controls, RunScript
  is 11798/14162 bytes and 11785 masked differences (11762/14162,
  11814 before). The wrapper inlines with two actual FindVm edges
  and all 529 selector bytes continue to match.

- For randomized sprite opcode 301, use the first operand mask for
  both operands if the first is immediate; otherwise reload the mask
  after resolving it. Preserve the independent callback and non-callback
  paths, the unsigned random remainder, and the callback selector read
  before RNG. In the same graph the RunScript candidate changes from
  11798/14162 and 11785 differences to 11794/14162 and 11771; both
  selector banks still match and there are still two FindVm calls.
- A FindVm variant using explicit VM/entry snapshots, including a
  shared dynamic success return, compiled to 130/149 with 132 masked
  differences versus 132/149 and 130 in the real caller graph. It was
  not retained; no exact claim for FindVm.

## Option animation retirement and refresh receiver

- Rebuild derives pending-deletion flags from the same packed value
  used for the protection test and captures the inserted ID before
  releasing the allocation lock. The two changes alone leave the
  linked Rebuild comparison unchanged.
- The remaining-main-option loop captures each animation before
  zeroing the state fields. The refresh uses the last active player
  snapshot, reloading only if the routine interrupted unused
  animations, before writing its owner count. The small Rebuild
  graph is 1739/1838 with 1502 masked differences; the actual Pause
  caller graph is 2026/1838 with 1726 (2010/1838 and 1695 before).
  Rebuild remains a candidate in both graphs.

- Recompute the formation-table index and read the player's offset
  table at each normal/focused offset read, and again separately for
  orbit angle and radius after the new animation runs. The retail
  main loop and character-2 branch each have two distinct reads.
  The real Pause caller graph changes from 2026/1838 and 1726 masked
  differences to 2042/1838 and 1713; the smaller Rebuild graph changes
  from 1739/1838 and 1502 to 1787/1838 and 1495. Neither is exact.

## Colored primitive vertex publication

- DrawColoredLine now computes the two endpoint positions before
  applying viewport offsets, clears both depth members before the
  second Y store, and publishes the colors and all five RHW values in
  the native order. The real DrawVm graph is unchanged; its line
  contribution is 662/639 and 509 masked differences (658/639 and
  547 before). This is not a whole-function match or a runtime test.
- DrawColoredOutline emits corners in 0/1/3/2 order, copies the first
  unshifted position into the closing vertex, then applies depth,
  viewport offsets, colors and RHW stores as separate groups. Its
  contribution improves from 963/1046 and 905 masked differences to
  944/1046 and 893. Explicit descending line RHW stores keep the
  line comparison unchanged. DrawVm remains 2793/2824 and 2219.

## Packed render flag updates in ANM scripts

- Opcode 312 publishes its first field before decoding the second
  operand. Immediate second operands retain that packed snapshot;
  variable operands reload the flags after the integer reader.
  RunScript is 11802/14162 with 11773 masked differences (11794/14162
  and 11771 before). Both selector banks still match.

- Correct the assignments of opcodes 315–317 from the original
  high-bank selector-to-destination mapping: 315 writes render bit
  27 from the low operand bit, 316 enables hierarchy, and 317 disables
  it. The former source assigned these three effects to the wrong
  opcodes even with all 529 selector bytes matching. The updated
  interpreter is still a candidate (11802/14162, 11774 differences).

## Assignment operands and interrupt-wait timer

- Opcodes 100/101 reuse the first argument-mask read for the
  destination if the assigned value is immediate. They reload it
  only after a call to the variable reader. Both native assignment
  blocks use this split. In the current RunScript graph this gives
  11798/14162 and 11821 masked differences (11802/14162 and 11774
  before); both selector banks still match.
- FrameTimer's postfix decrement reads the speed once, branches to
  the scaled path for speeds outside the strict near-one interval,
  and shares the unscaled path with a null speed pointer. Both paths
  publish the fraction and truncate that result into the frame.
  The retained C++ matches the observed source-level flow; the
  actual interrupt-wait caller graph still yields 111/119 bytes
  with 51 masked differences, unchanged from the control.

## Replay text formatting and stage size pass

- SaveReplay uses the game's variadic FormatText wrapper for the
  path and both USER blocks, matching the original edge at
  0x0041B310. In the same Pause caller graph with actual formatter
  support, the save owner changes from 2134/2032 and 1725 masked
  differences to 2091/2032 and 1649. This is not an exact or playable
  replay claim.
- Each stage-description branch returns its formatted length to
  one shared cursor advance. Both USER records align the pointer
  after including the NUL, then derive the stored block length.
  The same graph yields 2084/2032 with 1641 masked differences.
  A separate stage-sizing snapshot trial (2138/2032 and 1733
  differences) was discarded.

## Pause submenu return and sound resume

- State 14 retains the same submenu object for setup and finished
  checking. State 16 uses the newly opened submenu snapshot and
  reloads the clock after opening it; state 17 likewise reloads the
  clock only on its opening path. Restore the observed shared return
  from states 16/17. The real UpdateMenu graph is 6092/5720 and
  4473 masked differences (6060/5720 and 4436 before), not exact.
- The initial state-18 branch uses one pause-state snapshot. On
  continue, the capacity, GUI receiver, fragments and count are
  read in native order for each HUD update, rereading the receiver
  after UpdateLives. The normal-run exit from selection 6 shares
  the mode-10 transition with a cleared stage; playback exit sets
  mode 11. The full UpdateMenu remains 6092/5720 and 4478 masked
  differences. A separate ResumeSoundEffects traversal trial
  stayed 47/47 and worsened from 14 to 15 differences; discarded.

## Paired anchor and position operands

- Opcode 421 independently reads the low and high halfwords of its
  packed anchor argument, publishing the horizontal field before the
  vertical read. With the existing real graph, RunScript remains a
  candidate at 11802/14162 (11774 masked differences, down from 11821).
- Opcode 400 reads Z/Y/X, retaining the mask for immediate operands
  and reloading it after variable Z or Y. Both target vectors still
  publish only after operand decoding. Opcode 422 copies inherited
  position before clearing its three components. The same graph now
  produces 13302/14162 and 11289 masked differences; this changes
  layout across the interpreter (622 linked fields versus 518), not
  just within opcode 400. Both selector banks remain identical and
  the graph still has 97 direct float-operand reads.

## Ring center and render mode publication

- InitializeRing computes the center before publishing its three
  components. Each outer vertex snapshots its center addends and
  computes the next angle before publishing Y/Z/X. In the same
  RunScript graph, the ring owner is 670/620 and 412 masked
  differences (673/620 and 446 before). No whole match.
- Opcode 302 publishes the primitive field and checks the resulting
  packed word for ring mode. SetRenderMode preserves the coordinate
  publication and shares the resolution-mode tail for the two native
  ranges. In the same graph, SetRenderMode is 121/125 and 117
  masked differences (117/125 and 119 before), while RunScript
  remains 13302/14162 and improves from 11289 to 11278. Both
  selector banks still match.

## Triangle vertex and circle dispatch publication

- DrawColoredTriangle clears all three depth values before the final
  unshifted Y store, applies viewport offsets, then publishes colors
  and RHW in native order. In the real DrawVm graph the triangle
  candidate is 881/814 with 785 masked differences (868/814 and
  756 before). The root is unchanged; neither body is exact.
- DrawVm publishes the scaled height before width for colored
  rectangles and circles, uses one post-state circle mode read,
  and loads each circle's colors before its segment count. The
  real colored/circle graph moves from 2793/2824 and 2219 masked
  differences to 2781/2824 and 2210. No whole match.

## UV interpolation operand and component sequencing

- In opcodes 427/428 keep the goal's variable-mask snapshot for an
  immediate goal; when resolving a variable goal, reload the mask
  before decoding duration. The seven interpolation calls and live
  U/V arguments are unchanged. RunScript remains 13302/14162 with
  11274 masked differences (11278 before); both selector banks match.
- The paired scale-goal decode in 412/430/435 now retains the
  mask across immediate Y and reloads it only after resolving
  a variable Y, before reading X. The two-component initializer
  still precedes the duration read. RunScript is now 13298/14162
  and 11253 masked differences, with all selectors matching.
- A scalar-copy trial for the three scale Step results worsened
  UpdateInterpolators from 524/517 and 282 masked differences to
  548/517 and 314. The aggregate-copy implementation is retained.

## Colored rectangle and circle vertex publication

- DrawColoredQuad writes the four depth values before the last
  rotated Y, applies viewport offsets, then publishes reciprocal
  W before the last shifted Y and the two color pairs. In the
  real DrawVm graph it is 877/981 with 864 masked differences
  (905/981 and 852 before); DrawVm remains 2781/2824 and 2210.
  The shorter rectangle is not a closer byte match; the grouped
  vertex writes are independently visible in the original.
- Circle fan, outline and band count down the observed segment
  count plus one; angle advances after the last polar call of
  an iteration, before publishing the final vertex. Write the
  center translation and viewport translation as distinct stages,
  with the depth, reciprocal W and color at each owner's native
  boundary. In the same linked DrawVm graph, fan is 623/604
  (497 masked differences, previously 499), outline 517/490
  (433, previously 414), and band 654/612 (531, previously 513).
  These are candidates, not proof of identical render packets.

## Replay save allocation and stream writes

- The native sentinel path calls ReplayManager::NewChunk at
  0x00461F55 rather than embedding allocation and list insertion.
  Keep the observed owner out of line. In the real UpdateMenu
  graph SaveReplay goes from 2084/2032 and 1641 masked differences
  to 1940/2032 and 1564. NewChunk itself is not claimed exact.
- Keep the compressed size snapshot shared by both encode calls
  and the file-header update. Each WriteFile uses its own handle
  snapshot; USER records take that snapshot before publishing
  their size. The short-write close still reloads the global
  handle as in the original. SaveReplay remains 1940/2032 with
  1565 masked differences. NewChunk is 154/160 and 145 masked
  differences in both graphs. The explicit name-copy scan trial
  and typed header-copy trial were not retained.

## ANM child dispatch slot and creation state

- Each of 500–506 carries the slot already used to fetch the
  instruction for an immediate script ID, but reloads the slot
  if the ID was resolved by ReadIntOperand. The native dispatch
  enters with the slot register live and refreshes it only on
  the variable arm. RunScript is 13302/14162 with 11312 masked
  differences (13298 and 11253 before). Both selector banks
  still match and both creation owners retain two direct edges.
- Opcode 130 keeps its variable mask through immediate radius
  and angle reads, refreshing only after variable resolution.
  Use that mask for the Y destination, then reread it for X
  after the Y resolver. The polar helper still receives the
  two actual output pointers. RunScript is 13310/14162 with
  11337 masked differences; all 529 selectors match. The
  operand sequencing is visible in the original but these
  changes do not improve the whole-function byte comparison.

## Pause replay confirmation and ranked name publication

- State 11 takes the stage-clear value after selecting the first
  name key but before publishing the new keyboard bounds. The
  confirm path returns immediately; the cancel mask is tested
  against the same action word only if confirm was not taken.
  UpdateMenu is 6092/5720 and 4481 masked differences (4478 before).
- The rank-name save now reads difficulty and cursor slot before
  resolving the character record. Backspace and cancel both use
  a single observed length to publish the shorter length and blank
  the same character. The scoped UpdateMenu comparison is unchanged
  at 6092/5720 and 4481 masked differences.

## Origin review: first CRT static-lifetime registrars

- Eight simple entries (0x00401000–0x00401040 at 16-byte intervals,
  plus 0x00401090, 0x004010A0 and 0x004010B0) are compiler-generated
  cleanup registrations. Startup at 0x0048E4BA passes the table
  bounds [0x004AD2F0, 0x004AD328) to the pointer walker at 0x0049CCF0.
  The eight entries appear in slots 0x004AD2F8–0x004AD308 and
  0x004AD314–0x004AD31C. Each body pushes its own cleanup callback,
  calls the common atexit wrapper at 0x0048DEEB, then pops and
  returns at offset 0xB. Four INT3 bytes separate the next entry.
  Exclude these registration wrappers from the game-source
  denominator; no exact claim is added. Leave startup entries
  with actual object initialization or other work for separate review.

## Exact breadth: disabled release trace entries

- ScreenshotDiagnostic (0x004562A0), FileDiagnostic (0x00404E80)
  and AnmLoadDiagnostic (0x00489590) are authored variadic trace
  channels that are disabled in this build. Native callers still
  prepare their format and arguments. The bodies end at RET 0;
  INT3 is outside each extent.
- Natural empty definitions under the locked compiler preserve
  RET 0 in the real SaveScreenshot, OpenFileStream and LoadFile
  graphs, with one, two and two direct source-to-owner call edges
  respectively. The three scoped units each passed two strict
  cold replays of the complete three-byte owner. Only the trace
  entries, not the caller bodies, receive exact credit.
- Startup slots 0x004AD30C and 0x004AD310 contain 0x00401050
  (sets the fixed global receiver, then tail-calls its constructor)
  and 0x00401060 (passes a global array, stride 16, count 20 and
  constructor/destructor entries to the CRT EH vector constructor,
  then registers cleanup). Exclude the generated wrappers only;
  this does not classify their constructor bodies.
- The 35-byte helper at 0x00401150 is a non-EH constructor
  iterator, ending at RET 8 before INT3 alignment. Both original
  RunScript edges (0x0047B2C7 and 0x0047B7A4) pass an automatic
  array, stride 12, count 4 and the constructor address 0x00404D00.
  Its loop calls that constructor on each successive element.
  Exclude the implementation helper; do not infer original
  ownership for the constructor from this alone.

## Type-3 laser virtual boundaries

- Allocation path 0x00448B94 installs the 0x004B679C vtable in
  the object; table slot 3 already binds the exact type-3
  Initialize at 0x004527D0. Seven local entries have complete
  return-to-alignment boundaries: slots 1, 4–7, 10 and 12.
  Slot 10 (0x00452BB0, 27 bytes) reads the second stack argument;
  on zero it clears bit 2 and sets bit 1 at receiver +0xC. It
  returns zero in both paths and is attributed to game code.
  The original interface and provenance of the small immediate
  return entries stay open; do not infer their signatures from
  RET alone.
- A short RegisterTick check using the real PauseSubmenuC
  initialization graph found 162/171 bytes, 133 masked differences.
  The explicit while variant emitted the same result, so the
  pre-existing natural traversal was retained. Neither Register
  entry is promoted from the isolated diagnostic.

- ArchiveLog at 0x0046F1D0 is another disabled release trace.
  Its exact unit uses Archive::ReadEntry, whose native body calls
  it at 0x0046ED56 and 0x0046EE5E. The full 3-byte body passes
  twice in the actual linked owner; no archive I/O test is implied.
- SoundLog (0x00477AF0) and BgmLog (0x0048B010) have the same
  disabled-trace semantics. LoadBgmFile and BgmWaveReader::Open
  retain their direct calls in separate scoped graphs; each
  complete 3-byte owner passes two strict cold replays.

## UCRT option owners and RNG scaling boundaries

- The CRT startup shim at 0x0048EB3B initializes both UCRT option
  words. Its first getter (0x00404E30) is used by the printf path
  in FormatTextV; the second (0x00456260) by the two scanf wrappers.
  These are the noinline option-storage accessors defined by the
  installed UCRT corecrt_stdio_config.h, not game owners. Both
  six-byte extents end at RET before INT3.
- The 27-byte NextSignedAngle and 29-byte NextScaledFloat bodies
  are separate authored entries. Native RunScript reaches them
  at 0x0047954D and 0x00479212. The current candidate graph emits
  an extra five-byte load making the RNG receiver constant.
  NextSignedAngle also has four native callsites inside 0x00430D30
  without source. The bounds are reviewed but neither is exact.

## MSVC exception accessor attribution

- 0x004710D0 returns the exception's message pointer or the
  string "Unknown exception". It occupies slot 1 at four
  vftables (0x004AD890, 0x004AD89C, 0x004AD964 and 0x004AD974).
  The CompleteObjectLocator records resolve to std::exception,
  std::bad_alloc, std::bad_array_new_length and std::bad_exception
  respectively. This is their shared library what() owner,
  ending at 0x004710DD before two INT3 bytes. Exclude only this
  owner; the other table slots are a separate review.

## Scaled sprite dimensions from ECL callers

- After resolving the animation ID, the native ECL paths at
  0x0043160C/0x0043161F, 0x00431761/0x00431774, and
  0x00431834/0x00431847 read height and width respectively.
  Each owner is eleven bytes and multiplies its spriteSize
  component by the corresponding primary scale component.
  The separate natural C++ definitions compile to seven bytes
  in isolation, returning via x87 rather than native XMM0.
  Keep the candidates; the unrecovered actual ECL caller is
  needed before claiming exactness.
- LoadPauseHelpPage retains its existing source. Linking the
  actual ReadGameFile body in the help tick graph inlines it,
  giving 281/67 bytes. The named-callee graph instead keeps
  68/67; the one-byte size gap is not an exact match.

## Exception deleting-destructor boundaries

- Slot zero of the four RTTI-identified exception vftables
  is the scalar deleting destructor: std::exception at
  0x004710A0, std::bad_alloc at 0x00471030,
  std::bad_array_new_length at 0x00470FC0, and
  std::bad_exception at 0x004904C6. Each resets the vptr to
  std::exception and uses the low stack-flag bit to decide
  whether to delete the 12-byte allocation. Remove two tail
  INT3 bytes from the first three extents. The last remains
  45 bytes. All four are library owners, not exact game code.

## Run-state primitives used by ECL

- The caller passes the GameState base to GetChapter (0x00406AA0),
  and the run-state base to the increments at 0x00439EB0 and
  0x00439EC0. The complete bodies read chapter or add the argument
  to +0x90 and +0x8C respectively. Leave the counters' meanings
  provisional. Each isolated contribution matches all of its
  original bytes with no linkages, but the actual ECL caller
  source has not been recovered, so the ledger gives no exact credit.
- The two natural XOR spellings for UpdateGameInputRepeats produced
  the same 3-byte discrepancy in the RecordReplayFrame graph.
  Moving the manager cast after SetGameAreaCamera also left the same
  3-byte difference in the native layer-registration graph.
  Neither trial was retained.

### Pause loop time and the ECL error trace (2026-12-17)

The pause-state entry at `0x458A30` saves the current BGM name and
calls `BgmStream::GetTrackTime` with the live stream at `0x458B36`, storing
its XMM0 result in `savedBgmTime`. The 180-byte owner subtracts start and
paused time from the sound clock. Loop end and loop duration use different
parenthesizations of the PCM byte-to-second conversion; preserve those
rather than reducing them to one bytes-per-second denominator. An isolated
locked build is 202 bytes; adding SoundClock inlines the clock, producing
489 bytes. Neither is a match. The actual pause-state-2 caller is not yet
recovered. Targeted BGM rewind, reset, constructor and log exact units pass.

The three-byte trace at `0x48B020` belongs to the ECL undefined-function
failure, not BgmWaveReader. Its caller at `0x48B379` supplies the format
string at `0x4B903C` and the unresolved name, pops both arguments and
writes -1 to the two execution selectors before returning -1. The parent
body at `0x48B030` has two RET 12 paths and ends before five alignment
bytes. The trace has no recovered real caller and earns no exact credit.

The pause-state-2 entry now has a natural C++ candidate. The replay branch
changes pending mode and returns early; the regular path drains audio
commands before capture, saves the BGM name and loop clock, queues
`th128_08.wav`, and marks the score-status music byte. Its linked candidate
is 709/415 bytes with both providers; it is not exact. The recovered BGM
queue helper at `0x454620` has a 130/124-byte isolated candidate and becomes
137 bytes after the pause caller specializes the constant arguments. Native
callers outside pause pass other track names and slots; recover one of those
rather than forcing the calling convention in C++. The adjacent BGM command
wrappers at `0x4546A0` and `0x4546F0` have independently reviewed spans but
are not implemented. The pause-state, pause-substate, score-status-init,
sound-queue-command and sound-suspend strict scoped regressions passed.

### Score image snapshots and independent owner reviews (2026-12-17)

`SaveCardHistory` now implements the calls at `0x413529` and
`0x413536`, backup before primary, and ORs their status codes. After the
calls it copies `0x5F4B0` bytes of character records and `0x3D0` bytes of
status into the backup image. Both isolated and actual submenu-destruction
builds produce a 90-byte candidate versus 97 original. The copy extents
agree, but the original retains an EBP frame and a separate EBX restore.
The score writer itself is still external. Score status, character
initialization and pause-submenu C initialization pass strict scoped replay.

`0x463B30` owns the score-image checksum, compression and output paths,
rather than being part of the 97-byte coordinator. Its final RET 8 ends at
`0x463DCA` before the five-byte INT3 gap. The copy target `0x4914C0`
remains excluded as CRT: both existing resource block comparisons bind it
to `_memcpy`, and the original score copy uses the same target and cdecl
destination/source/size order. The ANM leaf at `0x47D470` is a distinct
authored opcode-130 helper, not a generic CRT entry: the opcode passes
the resolved output pointers directly, and the 39-byte owner stores both
scaled results before RET 8. Its natural C++ candidate is not claimed exact.

### Help menu worker launch (2026-12-17)

The help menu open path at `0x44506B` and page-change path at `0x445516`
pass different native callbacks to the same start wrapper. The wrapper
locks section 6 and inlines the existing `WorkerThread::Start` on the
object at `0x4CD884`, passing null rather than forwarding its unused
second parameter. The known loader flags at `0x4CD890` and `0x4CD894`
are that worker's stop-request and running slots.

An isolated link with the real Start provider matches all 126 bytes
after masking 16 address fields. Including both recovered help callers
produces a 122-byte private ABI body (callback in ECX, plain RET), so
do not count this as an exact unit. Wait, Start and the help tick
callback still pass strict scoped replay.

The independently called CRT target `0x492E6E` is `__beginthreadex`,
already bound by worker-start. The failure and success paths share cleanup;
the final backedge fits through `0x492EF0` and the following hotpatch
prologue begins at `0x492EF1`. Keep this CRT owner excluded.

### Number popup ring and its live callbacks (2026-12-17)

The power cards call `SpawnNumberPopup` at `0x4645F0`. Its ring wraps
after ten slots; the writer preserves reverse decimal digits and uses
glyph 10 (not a signed decimal rendering) for any negative value. A
zero emits a single zero glyph. The original timer and position writes
also have a natural source candidate. Locked linked builds return
218/219 bytes isolated and 164/219 with the real power-card caller,
which specializes the color and negative value. Neither is exact.
Card refresh and both selected power units pass strict scoped replay.

The same global owner is allocated and published at `0x463DD0` and
cleared by the release path at `0x463F50`. The creator independently
registers `0x4645D0` and `0x4645E0` in the tick and draw lists, not
the adjacent bodies. Both were missing from the function inventory;
each owns five bytes and tail-jumps to its own body. The added ledger
entries describe those original boundaries, not new exact units.

### ASCII manager formatting and queueing (2026-12-17)

The original replay FPS and card-shop draw paths call the variadic ASCII
manager entry at `0x419CB0`. It formats first, draws a shadow with font
8, 9, or 11 when the foreground font is 6, 7, or 10, restores foreground
color and font, and queues the foreground. The separate owner at
`0x419B90` only appends to the 320-entry queue and snapshots the scaled
position and render state. Both source owners are recovered candidates
with independently reviewed boundaries.

In the real replay FPS graph the queue is 285/286 bytes, with a distinct
schedule for the three coordinate multiplications. The formatting wrapper
is 278/276 with the queue and 294/276 with both real providers; it does not
match the native formatter call convention and frame. No exact credit.
Replay FPS, card-shop draw callback and card-shop state passed strict
scoped replay without the new providers in their canonical units.
