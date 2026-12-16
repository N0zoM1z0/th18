# TH18 knowledge base

Durable TH18 v1.00a facts. Addresses are target VAs. Names are provisional
unless a canonical unit binds them. Add findings under the relevant heading;
search rather than reading the whole file.

## Toolchain identity

- Rich header (checksum 0xABAEE81E): linker 0x0102, cvtres 0x00FF and 75 LTCG
  C++ objects 0x0109 are all build 29336, which is VS 2019 16.8.4 (cl
  19.28.29336, link 14.28.29336.0). No normal-COFF game object appears; C/C++
  and MASM records at builds 29118 and 26715 are static CRT/vcruntime objects.
  Builds 30319, 30729, 50727, 21202 and 41118 come from prebuilt SDK/DirectX
  libraries. PE linker version 14.28 agrees.
- The CRT is static (`/MT`): there is no VCRUNTIME or UCRT import. Imports are
  DINPUT8, DSOUND, d3d9, d3dx9_43 (June 2010 D3DX), WINMM, XINPUT1_3, KERNEL32,
  USER32, GDI32, ole32 and OLEAUT32.
- `custom.exe` (the configurator) has the same linker and build-29336
  compiler records but normal (non-LTCG) C++ objects; its CodeView path is
  `D:\cygwin\home\zun\prog\th18\src\th_custom\Release\custom.pdb`. th18.exe
  carries no CodeView record (only a POGO/VC feature debug entry).
- Image: base 0x00400000, relocations stripped, no ASLR (DllCharacteristics
  0x8100: NX compatible, terminal-server aware), subsystem GUI 6.0.

## Runtime

- The original th18.exe runs under the shared Wine 9.0 (wined3d on Xvfb's
  llvmpipe) at about 43 fps in a 960x720 window: resolution dialog, title
  screen and attract demo all work. Use a separate prefix, for example
  `scripts/shared_runtime.py --prefix .analysis/runtime-prefix wine -- ./th18.exe`
  from the game directory, never the compiler prefix. The resolution dialog's
  "Window 960x720" radio button and Play can be driven with xdotool.

## Code generation observations

- Floating point is scalar SSE2 (`addss`, `cvttss2si`, `movss`), consistent with
  the default `/arch:SSE2` for this compiler.
- `/GS` is on: functions with large local arrays read the cookie at
  0x004C4A4C and call `__security_check_cookie` (for example 0x00462680).
- LTCG private ABIs are common. 0x00402220, 0x004023E0 and 0x004024A0 take
  their only argument in ECX; 0x00402A60 takes `this` in ECX and a float in
  XMM1. The harness reproduces this when the callee is only called directly
  from another function in the LTCG graph: with a two-call probe caller as the
  entry and `src/FileStream.cpp` as a support source, the 19.28 optimizer moved
  `FileExists`'s pointer argument to ECX (`mov esi, ecx`) and the 128-byte body
  matched with all 14 fields masked. Making the callee itself the entry keeps
  the stack ABI. A canonical unit still needs a real maintained caller as the
  entry; the probe caller lives only in `.analysis/abi-probe/`.
- 0x00404E80 is a three-byte `ret 0` (C2 00 00) called after both CreateFileA
  outcomes and from many other sites: probably the release-build stub of a
  variadic debug logger whose identical COMDATs were folded, which implies the
  production link used `/OPT:ICF`.
- Frame pointers are kept (`/Oy-`): Print, PrintError, ProcessCaptures and
  0x00401150 all open with `push ebp; mov ebp, esp` and address locals from
  EBP, which `/O2` alone omits. `CloseFileStream` is unaffected.
- The profile `/TP /O2 /Oy- /GL /GS /MT /EHsc /DNDEBUG` reproduces
  `CloseFileStream` exactly and the frames of the other owners. It is a
  reproduction profile; `/Ob1`, `/Os`, `/O1` and `/Ox` were tried on Print and
  are worse or no better.
- LTCG emits `call dword ptr [__imp_X]` for a function it can see comes from an
  import library even when the header lacks `dllimport` (D3DX9's
  `D3DXLoadSurfaceFromSurface` at 0x004732B0). The harness therefore links the
  target's real import libraries; anchoring an import as data gives a direct
  `call` instead.
- UCRT stdio inlines are compiled into game code. 0x00404E30 is
  `__local_stdio_printf_options`; 0x00404E40 is `_vsprintf_l` with
  `_vsnprintf_l` inlined, its locale constant-propagated and its locale slot
  left dead (callers push ECX as junk); 0x0041B310 is the out-of-line
  `sprintf`. The harness compiled from SDK 10.0.19041 headers produces the same
  51 bytes as 0x00404E40, which supports that header version.

### Inlining depends on the whole program

The target keeps `_vsprintf_l` out of line in all eight callers and keeps
`FileExists` out of line in its four callers. In a small harness the same
19.28 optimizer inlines both: `FileExists` into `ProcessCaptures`, and the
whole vsprintf chain into Print, PrintError and sprintf (which also drags an
`and esp, -8` realignment into the caller). Six extra vsprintf callers, linking
the real static CRT, and `/Ob1`, `/Os`, `/O1` did not change this. The likely
cause is a whole-program LTCG decision (call-graph size or inline budget), so
owners whose callees are small shared helpers may need a much larger support
graph, or eventually the full program, before they can be exact. The Print
frame is also 4 bytes larger than the 0x2000 buffer needs (0x208 for the
0x200 buffer in PrintError), which an out-of-line call alone does not explain.
Open question; a falsifiable next test is a larger support graph containing
several more real callers of these helpers.

## Boundaries and origin

- 0x00401000-0x0040114F holds twelve compiler-generated dynamic initializers
  (atexit destructor registrations, `mov ecx, OBJ; jmp CTOR` constructions, an
  eh-vector construction and a table loop) reached only through the CRT
  initializer table. Ghidra missed them; they were added by linear decode with
  int3 padding to each 16-byte slot.
- Every function below 0x0048DC48 starts on a 16-byte boundary: LTCG code from
  the game objects, including inline CRT/STL header code compiled into them.
  From 0x0048DC48 functions are unaligned and Ghidra's FID names most of them
  (`__security_check_cookie`, `___scrt_*`, `_atexit`, eh vector iterators):
  this is the static CRT/vcruntime/STL linked as normal COFF. All 861 such
  functions are classified `exclude` (origin `static_library`).

## Globals and subsystems

### Graphics supervisor (0x004CCDF0) and ANM manager (0x0051F65C)

A global object at 0x004CCDF0 holds the D3D9 device at +0x008 and the back
buffer surface at +0x1B4 (provisionally `Supervisor`). 0x0051F65C points to the
ANM manager: four pending back-buffer-to-texture copies of 0x28 bytes at +0x20
(slot, texture index, source rect, destination rect), loaded ANM files at
+0x312072C whose texture table (stride 0x18) is at +0x124, and a sprite flush
method at 0x0047E730.

WinMain (0x00471270) drives three frame functions (0x00472B50, 0x00472DD0,
0x00472FD0) that end the scene and call 0x004731B0. That function processes the
pending copies and, when bit 0x40000 of 0x004CA21C is set, changes directory to
the save directory (0x00568C61), creates `snapshot`, finds the first free
`%ssnapshot\th18_%.3d.bmp` with FileExists (the prefix is `this+0x31`), saves it
through 0x00453F40 and returns to the game directory (0x00569C61). `_chdir`
is 0x00494047 and `_mkdir` 0x0049BB2F.

### Log buffers (lock 3)

0x00402530 and 0x00402600 are variadic members of a log buffer: `char
text[0x2000]; char* cursor; bool hasError`. Each formats under lock 3 and
appends if the message fits; the error variant also sets `hasError`. Both
return the format pointer. They have 22 and 11 callers.

### Critical sections (0x00521660)

WinMain (0x00471270) initializes fourteen CRITICAL_SECTIONs at 0x00521660 in a
loop at 0x004712DF and then sets the byte at 0x005217BE. Lock helpers check that
byte, enter or leave `sections[id]` and adjust a byte nesting count at
0x005217B0 + id. The layout `CRITICAL_SECTION sections[14]; u8 depth[14]; bool
initialized` matches every observed access (`src/CriticalSections.hpp`).
Whether this table is a standalone global or part of a larger supervisor
object is unknown.

### File stream (lock 2)

A single global HANDLE at 0x004CA96C (initially INVALID_HANDLE_VALUE) backs a
small file API guarded by critical section 2:

| Address | Behavior |
| --- | --- |
| 0x00402220 | Exists check: enter lock, CreateFileA(read, OPEN_EXISTING, sequential scan), close, leave; returns 1/0 (source present, `th18::FileExists`) |
| 0x004023E0 | Open for writing: enter lock, CreateFileA(write, CREATE_ALWAYS); on failure format the error, log, leave and return -1; on success keep the lock and return 0 |
| 0x004024A0 | Read N bytes into a new allocation (0x00491A34); closes the handle if the allocation fails |
| 0x00402500 | Close: if the handle is valid, CloseHandle and leave lock 2; returns 0 (exact, `th18::CloseFileStream`) |

0x00462680 opens `replay/%s` for reading with the same lock discipline, checks
the `t81r` magic (0x72383174) and version 6, and closes through 0x00402500.

### Screenshot worker and ANM batch graph (2026-12-14)

- `FlushSprites` (0x0047E730) and `QueueSprite` (0x0047E800) now replay
  exactly. The former needs an ordinary local D3D device pointer for the
  final DrawPrimitiveUP call. The primary buffer starts at ANM manager
  +0x3120E70, holds 0x40000 28-byte transformed/color/UV vertices, and ends
  at the write-pointer field +0x3820E70. `ResetSpriteBatches` initializes
  both embedded queues; its natural body matches the operational sequence
  but the probe omits seven bytes of target frame setup/teardown.
- `WorkerThread::Wait` and the dynamic lock helpers are exact. The target
  `Start` (0x00402BB0) calls Wait out of line and then _beginthreadex; the
  small support graph inlines Wait. Do not force its ABI or add a fake frame.
- The screenshot state at 0x004CD760 contains the packed 14-byte file
  header, BITMAPINFO pointer (+0x10), destination/source pixels (+0x14/+0x18),
  pitch (+0x1C), and path (+0x20). The original writer stores overlapping
  32-bit pixels with a three-byte destination increment and writes the
  target's observed padding calculation, not a corrected BMP algorithm.
  The worker is a no-argument cdecl callback cast at the _beginthreadex
  boundary. Data grouping and complete object ownership remain provisional.
- The first complete natural SaveScreenshot (589 target bytes) compiles
  to 537 bytes in the isolated graph. The WriteScreenshot probe (520 target
  bytes) is 508 bytes isolated and initially 665 with FileStream support.
  OpenFileStream (182 bytes) is inlined by the latter graph, just as
  FileExists was in ProcessCaptures. The isolated pixel loop also caches
  width/pitch and uses a countdown rather than the target reloads.
  The source candidates preserve target behavior; none has exact credit.

### ANM quad geometry and coordinate transforms (2026-12-14)

- `0x0047E8F0` (1120 bytes) computes four sprite corners from two mutable
  3x4 anchor tables at 0x004CDB00 and 0x004CDB30. The mapped ANM VM
  includes typed position, two scales, sprite dimensions, anchor offsets,
  rendering bitfields and distinct transform/scale parent pointers
  (+0x5BC/+0x5C0). Unrecovered members are explicitly unnamed regions.
- `0x004063D0` (463 bytes) transforms coordinates using resolution modes
  1/3 (full scale) and 2/4 (half scale), optionally rotates around the
  transform parent's Z angle, and accumulates its position. When there is
  no active transform parent, modes select signed integer display offsets.
  `0x004065A0` (103 bytes) composes three position vectors and applies
  that transformation. The return pointer is observed in EAX.
- A first isolated quad probe compiled to 1047 bytes; /GS- produced 1023
  and aligned the initial anchor block. D3DXVECTOR3, flat float pointers,
  and grouping the resolution scale in a display-geometry structure did
  not solve the repeated target loads. These experiments were reverted.
  The final real three-function graph uses the normal /GS profile and
  produces a 1024-byte quad owner, a 427-byte transform, and a 503-byte
  GetPosition (TransformPosition inlined). None is exact.
- The target calls float sin/cos wrappers at 0x00404E10/0x00404DF0
  respectively, converting float to double and back around library calls.
  The candidate expresses the conversions and standard functions naturally;
  the precise library lowering and full program inline decisions remain
  open. Do not force repeated loads with unsupported volatile qualifiers,
  or modify source layout solely to synthesize a stack frame.

### ANM state, sprite selection, and display sizing (2026-12-14)

- `GetRotation` (0x004097D0, 305 bytes) is exact. It copies the VM's
  local Euler vector, reads the transform parent, and writes the cached
  vector before recursing. Using a local Vec3 followed by the parent load
  reproduces the target's instruction scheduling. It sums the parent's
  cached angles and only then normalizes the local rotation components
  with bounded +/-pi loops. `SetInheritedPosition` (31 bytes) is exact.
- `UpdateMotion` (514 bytes) integrates angular/scale velocities and UV
  scrolling. The target reloads 0x004CCBF0 for each axis; the small
  isolated graph hoists a single load. The target does take the address
  of this game-speed float (e.g. 0x0047B82D, passed to 0x0043A200).
  Reconstruct actual callers before drawing conclusions about global
  aliasing; do not add unsupported volatile qualifiers.
- `CalculateRotatedQuadCorners` uses the two verified anchor tables, a
  cached parent rotation, vectorized local arrays, and TransformPosition.
  The target uses x87 fsincos; the source uses standard C++ sinf/cosf,
  not assembly. It is a candidate.
- `SetSprite` has the complete 606-byte extent in the first probe, with
  two float constant relocations and 51 remaining differing bytes in the
  final independent matrix-copy scheduling. TH16's named sprite fields
  suggested a layout, confirmed here by the TH18 stride (0x44), offsets,
  and all of the matching target operations. Do not infer unused fields
  from the other game. The sixth variant resolves those 51 bytes by using
  the pointer returned by D3DXMatrixIdentity for texture scaling. Both
  the 606-byte loaded-sprite function and 37-byte VM sprite dispatcher
  now replay exactly in their canonical graphs. The composed dispatcher
  graph inlines the loaded-sprite function (620 bytes), so whole-program
  inline decisions remain open.
- `ConfigureDisplay` uses the observed 640x480 base, 1/1.5/2 scale,
  desktop modes 8/9, and 384x448 viewport reference. The source retains
  even the asymmetric width-constrained mode-8 arithmetic in the target.
  Full exactness and runtime behavior remain unverified.

### Interpolation owners and ANM channels (2026-12-14)

- The easing switch at 0x00402FB0 is exact in the actual integer-interpolator
  caller graph. Its full linked contribution is 1700 bytes: 1575 instruction
  bytes, one compiler-generated alignment byte and 31 four-byte table entries.
  All 132 relocations/relative fields, including each internal table destination,
  are verified by the canonical replay. The expression-level ternary and
  explicit double-precision sin calls produce the matching branch layout.
- The angle reset and six setters are exact as normal field writes.
  Angle addition is exact; multiplication is exact with the actual
  AngleInterpolator::Step caller (factor arrives in XMM2, hidden result on
  the stack). The subtraction candidate is now 142 bytes with only 12
  differing XMM operand bytes. AngleInterpolator::Step itself still expands
  when compiled together with the angle methods.
- The ANM channel layout is now typed: position, primary/secondary color and
  alpha, scales, rotation/angle, and UV channels. Static layout assertions
  protect the recovered offsets. Replacing the guessed alpha state with
  IntInterpolator and FrameTimer::Reset made StartAlphaInterpolation exact
  (124 bytes). The full UpdateInterpolators and scalar/vector Step methods
  remain candidates; stack realignment, return copies, cookie insertion and
  floating-point/integer scheduling need further investigation. FrameTimer::Tick
  is the same size as target with seven differing bytes. No runtime equivalence
  or composed-game exactness is claimed from these individual comparisons.

### Frame timer and text texture graph (2026-12-14)

- FrameTimer::Tick (0x00402A80) now matches 104 bytes and four DIR32
  fields using a nested speed test and separate branch writebacks. The
  postfix operators have natural candidates but are not exact.
- The shared text helper starts at 0x004CD9B0 with 256 random bytes.
  Its DIB format is at +0x100, pitch at +0x110, DC at +0x114, and buffer
  pointer at +0x120. ReleaseBuffer proves the containing-object layout.
  InvertTextAlpha is exact after rebinding its three global references to
  that object; ARGB1555 bitfields and pointer traversal reproduce the
  target code. The second parameter slot is unused in the linked target.
  FindMeiryo is exact using the original Shift-JIS full font name.
- The transparent-color bleed uses four cardinal opaque neighbours,
  16-bit channel halving, and in-place traversal. Its 902-byte target is
  still a candidate. The GDI DIB allocation preserves the original
  format mask table and observed dimensions; the actual font setup
  caller is not yet reconstructed.
- DrawTextToTexture has a 1259-byte instruction body and a 12-entry
  switch table (1308 bytes including compiler alignment). Its actual
  DrawFormattedText caller graph naturally establishes the original
  ECX/EDX private ABI; no artificial calling convention was introduced.
  All three ANM text entry points preserve float font heights, pixel
  rectangles and packed texture IDs. The sprite source slot is VM+0x20,
  separate from +0x1C; render flag 0x4000 suppresses outlines. The
  formatted text routines are candidates because the CRT formatting
  wrapper inlines and stack/register scheduling differs. No runtime
  validation is claimed.

### RNG, font setup and collision geometry (2026-12-14)

- The game RNG has a 16-bit seed at +0 and generation counter at +4.
  Both Next16 (101 bytes) and Next32 (139 bytes) replay exactly with
  critical section 10. Next32 returns the two pre-rotation halfwords,
  not the final seeds. Computing the first intermediate before updating
  the generation count fixes the nine-byte scheduling difference.
- InitializeTextFonts uses the effects RNG at 0x004CF280 and the random
  table in TextHelper. Its real LTCG graph matches the enumeration and
  random loop, but elides the unused width/height call slots in
  AllocateTextBuffer. The allocation owner also inlines ReleaseBuffer
  and constant-folds its format branches. The 1384/1397 and 474/396
  candidates are not exact.
- TH18 collision geometry uses the actual four-edge table at 0x004B35A0,
  the 0.01 vertical-line tolerance and 0.001 angular tolerance. The
  reconstructed segment and line-rectangle graph naturally uses ECX,
  EDX and XMM2/XMM3 for the segment owner. The rotated rectangle tests
  preserve the observed collinear extent rule and the two actual
  point-test calls. TH16 Collision.cpp suggested the algorithm names;
  TH18 control flow, constants and table were checked against its own
  disassembly. Explicit four-point comparisons produce a 553-byte
  candidate instead of 433 bytes, but cause the rectangle root to expand
  from 1790 to 3059 bytes. Retain the rolled implementation until the
  call graph and stack constraints are better understood.
- The original polar helper uses x87 fsincos. The reconstructed standard
  C++ trig implementation is provisional and does not claim exact
  floating-point rounding or runtime behavior. No handwritten assembly,
  synthetic frames or padding were introduced.

### ANM pool, VM reset, and update registry

- TH18 uses a 0x60C-byte VM at the start of a 0x624-byte pool entry.
  Lookup checks the low 15 bits of the handle, with 0x7FFF selecting the
  two dynamic lists at manager+0x6F0/+0x6F8. Pool entries begin at +0x700;
  their alive byte is +0x61C. The 0x8000-entry extent is inferred from
  this stride and the next mapped manager member at +0x312072C.
  The full VM id is at +0x544; the embedded child-list head is +0x594,
  with the first child at +0x598. All known offsets have static assertions.
  Recursive hierarchy enable/disable, deletion marking, handle resolution,
  inherited position assignment and interrupt propagation are exact.
  The handle-level enable/disable owners also match when linked against
  the actual tree implementation. FindVm and FindChild remain candidates.
- VM reset at 0x0041B430 is exact (704 bytes). It preserves inherited
  position, pool index and layer, then clears the VM and initializes its
  matrices, script timers, interpolator durations, flags and list nodes.
  The timer clear sentinel is -999999, distinct from Reset's -1.
  The declaration and restore order of the three saved locals fixes the
  final 48 differing bytes, without artificial frame or register controls.
- The update registry pointer is at 0x004CF294. Callback nodes have size
  0x28, the embedded node at +0x14 and argument at +0x24. The registry
  has separate tick/draw sentinel owners and its pending iterator at
  +0x50. RunTick and RunDraw are exact at 316 and 268 bytes, including
  compiler-generated alignment and every switch-table destination.
  Writing exit-success cases before break fixes nine differing bytes
  in each owner. The 162-byte Unregister matches after writing the
  destructor's three pointer clears in order. All three replay with
  real caller/callee source. RegisterTick/RegisterDraw remain 171-byte
  candidates with 12 differing register operand bytes each; heap
  creation is a candidate with constructor-store scheduling differences.

### Hardware input, ANM script prototypes, and HUD counters

- InputState::UpdateRepeats at 0x00404E90 is exact (129 bytes). It
  updates 32 hardware buttons using hold counters at +0x14 and total
  counters at +0x114, the long-hold threshold 8, repeat threshold 26
  and repeat interval 8. XInput, DirectInput, key binding polling and
  keyboard merge are source-present candidates. The XInput mapping
  body aligns operationally, but its local XINPUT_STATE is realigned
  to 16 bytes in the probe. Both aggregate initialization and memset
  and explicit field initialization were tried. Keyboard Home/P
  produces mask 0x40000, End/R produces 0x200000.
- ANM prototype loading at 0x00407420 is exact (355 bytes) even with
  the actual script creation and VM reset source in the canonical
  graph. The copied prefix extends through +0x543; the cleared
  suffix is 0xC8 bytes. The function retains the pool index and
  inherited position and initializes three intrusive list nodes
  before copying the prototype and resetting the two timers.
  The pool free-list head is at manager+0x312071C and the generation
  counter at +0x39724AC. Allocation, world-list insertion and script
  creation have natural candidates; the original retains timer
  constructor writes on the heap branch, and the actual script
  interpreter at 0x00478580 is still unresolved.
- GUI life/bomb counters at +0x4C/+0x68 each have seven VM pointers.
  The two full owners at 0x00441F10/0x004420E0 match 463/477 bytes.
  Calling SetInheritedPosition rather than directly assigning the
  vector makes the actual LTCG graph pack all seven coordinates
  correctly. The life and bomb fragment tables are at 0x004B660C
  and 0x004B6600. The callback values 2, 3, 5 and fragment+7 match
  the target. The overlay show/hide functions also match with real
  ANM lookup and tree functions in their graphs. ShowStageLogo is
  exact in the isolated graph. The 1115-instruction-byte notice
  owner restores eight bonus digits and two comma handles, notices,
  and the bonus backdrop; it is not exact. ShowBossMarker has an
  eight-byte scheduling frontier after branch order adjustment;
  linking FindVm inlines it. No whole-game runtime equivalence has
  been established.

### Dialogue visibility and score initialization

- GuiDialogue::Hide and Show (0x004412B0 / 0x004414C0) are both
  exact at 514 bytes and 21 fields. The four player-face and four
  enemy-face handles at +0x40/+0x50 are traversed in pairs; the eight
  remaining handles are processed in the observed order, ending with
  auxiliary text then textbox. Actual ANM hierarchy source is included
  in the canonical graph. Textbox creation, width updates and callout
  coordinates are candidates; the actual dialogue interpreter caller
  at 0x0043E550 is required to recover the private XMM convention.
- CharacterScores::Initialize (0x00463350) is exact, 800 bytes with
  22 linkages. CR version 3 has size 0x130F0 and a 6-by-10 array of
  0x20-byte score entries at +0x10. Spell records are 0xDC bytes,
  with ids and difficulty at +0x9A0/+0x9A4 in the first record.
  Direct two-dimensional member access, rather than a local reference,
  reproduces the compiler's inner loop unrolling and string copies.
  The default eight-dash string at 0x004B71C4 and 97-byte difficulty
  table at 0x004B3F30 have been checked against the target.
- ScoreStatus::Initialize (0x00463670) is exact, 340 bytes and 20
  fields. ST version 6 has size 0x3D0; card flags start at +0xD0,
  three 16-byte default card arrays at +0x150, and random filler
  at +0x1D0. The card definition table at 0x004C53C4 contains 58
  0x34-byte records; fallback is the initial flag at record index 56,
  not 57. Checked the table end and fallback address explicitly.
  The replay RNG is at 0x004CF288, using lock 10. The score section
  checksum is a natural byte sum from offset 8; a pointer starting
  after those eight bytes yields the same 254-byte extent, but 80
  bytes still differ because of SIMD and register scheduling.

### Replay chunks, beam initialization, and run-state assignment

- The recording chunk at 0x00463060 has 900 six-byte frame entries,
  a frame write pointer at +0x1518, FPS samples at +0x151C, and an
  intrusive node at +0x18A4. AppendFrame is exact at 78 bytes using
  an integer result and signed pointer difference. FreeChunks is
  exact at 111 bytes with sized delete. NewChunk remains a 154-byte
  candidate (160 target); the heap construction and list-store
  scheduling differ. Explicit construction and value initialization
  did not improve the full extent.
- LaserBeamInf::Initialize (0x004527D0) matches 916 bytes and one
  memset linkage with the actual AnmVm::Reset source. The type-3
  parameter record at +0x788 is 0x45C bytes; its embedded VM begins
  at +0xBE4, and the 512-entry length history begins at +0x11F4.
  The natural reset call inlines; the blend-mode bitfield occupies
  anchor flag bits 5 through 8. Unknown parameter fields and the
  base-class virtual interface are not yet reconstructed.
- GameRunState::operator= (0x00417A60) matches 601 bytes through
  compiler-defaulted scalar member assignment and the real timer
  assignment. Copying a timer takes its source by value, initializes
  the destination if needed, stores the integer frame and its float
  equivalent, and sets previous to the decremented local frame.
  This source ordering reproduces the register allocation. The
  run snapshot is 0xFC bytes with timers at +0xC4 and +0xD8;
  the live run state at 0x004CCCDC is nested at +0x1C in the game
  state at 0x004CCCC0, confirmed by mode-setting call sites.
  Unmapped dwords are named by offset; no claim about their
  unobserved meanings or complete runtime equivalence is made.

### Ability cards, trophy notices, and ANM release (2026-12-14)

- Ability-card selection (153 bytes), state save (70), virtual refresh
  traversal (38) and ANM file-associated VM deletion (131) are exact.
  Selection-icon refresh has six differing bytes in a 206-byte owner.
  The two larger card-stage/gauge owners are source-present candidates;
  their 440/461 and 515/502 trials differ in stack and FP lowering.
- The actual card definition table is at 0x004C53C0, not the id field at
  0x004C53C4. The 58 records are 0x34 bytes each; id is +4, initial flag
  +0x24, and trophy sprite +0x2C. LookupCardDefinition matches 37 bytes,
  and ScoreStatus::Initialize remains exact after rebinding its table
  references to the containing record. The fallback is record 56.
- TrophyNotice is 0x248 bytes, with a 128-entry queue at +0x10, state
  at +0x21C, timer at +0x228 and three ANM handles at +0x23C. Pop (40),
  SetState (97) and Destroy (214) are exact. A normal forward shift loop
  produces the original rep movsd; positive-count branch orientation
  fixes the final scheduling difference. Destroy matches in the isolated
  canonical graph, but actual Unregister/DeleteFileVms support inlines
  and expands it to 339 bytes. Its returned pointer is not usable after
  deletion. NotifyCardUnlock and Run are 647/684 and 453/463 candidates.
  Overlay creation and list insertion remain candidates.
- AnmManager::ReleaseVm at 0x004885D0 is exact (403 bytes, four fields).
  Comparing the embedded global node and reading fields through vm,
  using a common inline unlink helper, and using a pointer to the free
  list sentinel reproduce the target's store and load order. The sentinel
  begins at manager+0x3120718 and the pool range excludes slot 0x7FFF.
  AnmVm::ReleaseCustomData is exact (82 bytes) with the free linkage.
  It deliberately preserves the original nonprogressing branch when
  the unmapped field at +0x5B4 is nonzero. That invariant and the full
  callback table still need semantic investigation.
- Ring update uses 33 28-byte vertices, radii at +0x39C, radial velocities
  at +0x420 and UV speed at +0x4A4 of a 0x4B0 allocation. The 631-byte
  owner is a 650-byte candidate, or 744 with actual polar source.
  The natural standard C++ polar helper does not reproduce x87 fsincos.
  Vec2Interpolator::StepInto is a 617/604-byte candidate in the actual
  easing graph. The separate 1128-byte per-axis vector interpolation
  owner at 0x00439A10 has been inspected but not implemented.
- InputState::ResetAuxiliary (116 bytes) clears the upper half of both
  counter arrays and seven state words, leaving the lower bank untouched.
  Player::ResetOptionAnimations (120 bytes) interrupts two animation
  handles per record, in groups of four and twelve at stride 0xF0.
  Handle offsets are verified; the enclosing option layout and remaining
  player members are provisional. Both owners replay exactly.


### Round 12: stage motion, menu state, shop snapshots, LZSS tree

- StageMotion::StartFog matches when duration and mode are assigned
  before the fog aggregate copies, followed by timer reset.
  AxisVectorInterpolator uses a 0x68-byte record: current/initial/
  goal/tangents, timer +0x3C, duration +0x50, three independent modes
  +0x54, shared mode +0x60, flags +0x64. The StepInto return pointer
  is confirmed by its actual camera caller.
- MenuCursor is 0xD8 bytes with parallel 16-entry stacks at +0xC and
  +0x4C and disabled entries at +0x90. Push, Pop and Select replay
  exactly. Move still differs in register scheduling. Option activation
  mirrors reset with interrupt 3 and sets the option flag.
- ReplaySnapshot carries GameRunState at +0x968, card ids at +0xA64,
  card states at +0xE64 and the selected id at +0x1264. ScoreData status
  is at +0x5F4B8; the existing exact initializer preserves the three
  initialized 16-byte card arrays within the four-array layout.
- The LZSS tree uses 8193 twelve-byte nodes and an 8192-byte circular
  window. Initially Insert matched only 453 of the target's 568-byte
  contribution in extent, with a separate replacement call. Restoring
  the actual independently callable fastcall helpers lets LTCG inline
  replacement in insertion, while removal uses the two genuine
  tail-call targets. All four owners replay exactly. The Ghidra
  345-byte deletion span includes 117-, 83- and 121-byte owners and
  24 bytes of alignment, so the inventory has been split accordingly.
  Decoder and compression remain open; no claim of full archive
  compatibility or malformed-stream safety.


### Archive file interface and resource block transforms

- The 0x005217C0 archive contains a directory pointer, count, path,
  and IFile pointer at +0xC. A directory entry has name, offset,
  unpacked size and reserved word at stride 16; the sentinel entry
  supplies the directory start offset. IFile virtual order is open,
  close, read, write, tell, size, seek, deleting destructor. The File
  implementation adds the whole-file read slot and has handle at +4,
  access at +8. All eight operational methods are exact. File::Open
  requires the append flag, access write, and disposition assignment
  in that order. This fixes 14 otherwise differing bytes.
- Archive::ReadEntry is exact at 370 bytes, including 14 resolved
  fields. It is still exact with the real LZSS decoder in the graph.
  Inlining the resource block transform expands the caller, so the
  current canonical unit retains that callee as a link binding.
  The uncompressed branch and failure path retain original ownership
  behavior, including the apparent freed-result case when no output
  buffer was supplied. Runtime equivalence and input safety have not
  been established.
- DecodeResourceBlock (272 bytes) and EncodeResourceBlock (271)
  each match all three CRT links. The separate tail conditional,
  initialized cursor, and per-block end pointer yield natural
  compiler scheduling in both directions. The two-pass loops do
  not require a volatile cursor. The archive directory candidate
  includes the real header fields and 16-byte directory entry
  allocation; it has size 708 against 704, and the startup opener
  has size 208 against 195. The remaining constructor, unwind and
  virtual-table context needs additional real callers.
- The preceding checkpoint 052fc6a matched LZSS decompression
  (486 bytes). Compression is still the 634/646-byte candidate:
  repeated changes to loop spelling, declaration order, signedness
  and the initialization traversal did not solve its frame/register
  allocation. Keep the existing implementation until a better
  caller graph is recovered.


### Shop initialization, description text and ability-card icon rows

- CardShop::Init (0x004171B0) and SetState (0x00416C80) now
  replay exactly at 1328 and 75 bytes. The shop initialization
  uses the three weighted tier selections, the extra selections
  for card 38, and two separate stage-availability passes. Its
  original offer-slot duplicate check is preserved. The 52
  linkages bind the real card selection and availability addresses,
  but the shop tick and draw bodies are not reconstructed yet.
- CardDescriptions owns seven contiguous text handles at +0x63C0,
  followed by a category handle at +0x63DC. The category field
  of CardDefinition is +0xC. UpdateCategoryVisibility is exact
  at 195 bytes with real recursive hierarchy source. The display,
  creation and show/hide owners are not exact: the target retains
  lookup calls in some branches and inlines others. Switching
  the show loop to the seven-handle array reduces its candidate
  to 108 bytes (110 target).
- The positioned overlay creation owners at 0x00409590 and
  0x00409670 have the hidden result, script, position and unused
  stack slots. A real SetInheritedPosition call lets LTCG emit
  the paired XY copy; putting the null-position branch first
  reproduces the target branch order. The front candidate is
  217 bytes with five differences, the append candidate 217
  with 33 differences. Both are unclassified, not exact.
- The icon row uses the 80-pixel nominal spacing and 304-pixel
  width cap. RebuildIcons creates three rows with vertical offsets
  0, 130 and 260. The fallback VM is embedded at manager+0xE4;
  its full 0x60C-byte extent ends at +0x6F0, confirmed by layout
  assertions. CreateIconRow, RebuildIcons and InterruptAndRunAnm
  have compiled source candidates. Their child-handle assumptions
  and unimplemented interpreter require runtime investigation.


### Shop update, payment and sound queue

CardPrice (0x00416DD0) is exact with a local price updated by
the card-39 branch and a break, rather than returning directly
from the branch. MenuPressed (0x00416B70) tests input rising at
0x004CA21C and repeat at 0x004CA218. SpendPower (0x00457480)
returns an int, not a bool, and maintains the power-level floor.
InterruptSelf (0x00412F20) calls the VM's interrupt callback
and writes the interrupt field, without traversing children.

The CardShop Tick contribution spans 0x00417CC0 through
0x0041898F including its ten-entry switch table. The actual
instruction owner ends at 0x00418965. The draw owner starts at
0x00418990 and ends at 0x00418C1D. Registered callbacks at
0x00418C20 and 0x00418C30 naturally compile to exact five-byte
tail calls with actual Tick/Draw support; this does not certify
their large bodies. The current Tick trial is 3276/3280 bytes,
and Draw is 679/654. Draw's extra cookie and layout need work.
The price, timer and animation calls must be preserved as real
C++ dependencies rather than forced to a specific instruction
sequence.

The sound queue at 0x0056AD9C is 12 ids, 12 counts and 12 rows
of 128 pan values. Sound effect table at 0x004C9B80 uses 20-byte
records, with the copied signed short at +0xA. The buffer table
at 0x0056C804 uses 24-byte records. Centered requests use pan
zero; positioned requests use int(x * 1000 / 192). The two
source candidates are 143/140 and 166/163 bytes. The public
positioned signature has not reproduced the private XMM2 ABI.
The aggregate queue form is currently closer than separate
extern arrays; early slot allocation did not help.

### RIFF chunks and sound command queue

The 88-byte FindWaveChunk owner at 0x00476830 is exact with the
remaining-byte subtraction preceding the pointer increment in natural C++.
It reads the four-byte chunk ID and signed size, uses strncmp, and advances
by the declared payload size plus eight. The original does not round odd
chunk sizes or reject malformed lengths here; valid RIFF data is the caller's
contract.

The sound manager at 0x0056AD80 owns the queue at +0x1C, 84 sound buffer
records at +0x1A84 (confirmed by the initializer loop at 0x00476410),
and the 31 command slots at +0x2484. Each command is 0x10C bytes:
type, parameter, progress, and a 256-byte filename. QueueCommand at
0x00477A50 is exact and uses critical section 11. The BGM metadata
pointer at +0x1980 refers to 0x34-byte records, terminated by an empty
filename; the filename lookup is source-present but not yet exact.
The intervening manager storage remains partially unnamed.

The BGM lookup is now exact (217 bytes, four fields). Initializing the
index before the basename search and keeping direct member-array access
in the loop yields the original indexed comparison. Caching the entry
pointer changes the inlined strcmp register assignment; swapping the
strcmp operands also changes the comparison sequence.

SoundBufferEntry::LoadWave at 0x004776F0 has a complete natural source
candidate, including the real COM methods, the 84-entry duplicate search,
the asynchronous wave-data wait, original CP932 diagnostic strings,
18-byte WAVEFORMATEX copy, buffer flags 0x80C8 (GLOBALFOCUS, CTRLPAN,
CTRLVOLUME, LOCSOFTWARE), both Lock regions and cleanup paths.
The best isolated probe is 673/673 bytes, 45 masked differences and
35 link-resolved fields. Declaring the local state at function scope
restored the 0x54-byte frame and the original format-copy schedule;
memset of the full DSBUFFERDESC generates the target's two movlpd
zero stores. The residual differences are stack-slot assignment and
descriptor initialization order. Including the actual FindWaveChunk
source in the linked graph gives 676/673 bytes; LTCG context remains
a blocker. Neither probe is exact.

### BGM cache and stream lifetime

The four 16-entry cache arrays occupy sound-manager offsets
+0x187C (metadata), +0x18BC (data), +0x18FC (read cursor) and +0x193C
(size). The cached names start at +0x4604 and the archive path at
+0x5604. The 0x10 bit at 0x004CD014 gates BGM loading; its full
configuration owner is not yet established. LoadBgmFile at 0x00476970
is a complete 474/463-byte candidate, with the actual read and both error
paths; its original addressing and register allocation remain unresolved.

The span of the command array before the cached names is 32 records;
QueueCommand deliberately scans only 31. The stream pointer is +0x5704,
event +0x570C, and loader state +0x5724. Using the manager's loader
state member rather than an independent global preserves the 673-byte
LoadWave candidate and its 45 masked differences.

BgmStream::Reset at 0x0048A620 matches all 128 bytes: capture the
reader pointer once across CloseHandle, rather than reloading the
member after the call. The reader's source type is +0x78, file handle
+0x8C. StopBgmThread at 0x00476B40 matches 150 bytes with an explicit
second stream-null check before deleting and clearing the pointer.
The isolated canonical graph passes; real Reset support inlines the
callee (242/150), so composition remains unresolved. The 180/172-byte
BgmThreadProc candidate uses the observed MsgWait/PeekMessage loop;
stream updates use the playing flag at +0x58 and busy flag at +0xA4.

### Streaming reader and refill

BgmFileEntry contains signed loop start/end byte offsets at +0x18/+0x1C
and the WAVEFORMATEX at +0x20. The file-backed reader tracks bytes
remaining at +8, initial bytes at +0x2C, memory-mode flag at +0x7C,
memory base/cursor/size at +0x80/+0x84/+0x88, metadata at +0x90,
filename at +0x94 and the looped flag at +0x9C. Seek (0x0048ACC0)
matches 244 bytes with the file path as the memory branch's else arm.
Archive offset is manager+0x5714. Both memory and file positioning
preserve the observed signed loop tests and unsigned offset comparison.

The 900-byte BgmStream::Update owner is a complete 914-byte candidate.
The original duplicates an inline memory/file PCM reader in the first
read and the loop-refill path. An ordinary inline declaration produced
out-of-line calls in the isolated graph (646 bytes); an explicitly
inlined real reader restores both operations. Remaining differences
are this-pointer spills, count allocation and branch scheduling.
The target's split-lock error returns without releasing lock 12;
this odd behavior is preserved rather than silently repaired.
The stream tracks play cursor, cumulative played bytes and ring write
offset at +0x88/+0x8C/+0x90, silence at +0x98 and notification
size at +0x9C. Product/runtime verification is still open.

The initial buffer fill at 0x0048A1A0 has a 670/668-byte compiled
candidate with the shared PCM reader. It restores lost buffers, locks
the entire region, seeks, reads, loops if requested, or fills unread
PCM with 0x80 (8-bit) or zero (other formats). The original does not
propagate the initial Seek result. The reader's first and second
inlined paths remain codegen work. Rewind (0x0048AAC0) is exact in
the isolated 224-byte graph; linking both actual fill and seek sources
leaves five masked differences at offsets 0x94..0x98.

The volume setting at manager+0x5730 (0x005704B0) is a percentage:
the applied attenuation factor is 1 - (1 - percent/100)^2,
scaling (volume + 5000), truncating, then subtracting 5000;
zero percent sets DSBVOLUME_MIN (-10000). The 111/114-byte
SetVolume candidate has branch and register scheduling differences.
All five direct call sites discard its return, so the return type
is provisional.

BgmWaveReader::Open at 0x0048ABA0 now matches all 281 bytes and
nine linkages. Retain the same unsigned offset comparison as
Seek, even when the initial offset is zero: spelling the condition
as loopEnd == 0 causes MSVC to remove the subtraction and changes
the last 86 bytes. Open retains the original CreateFile flags,
FormatMessageA/LocalFree failure path, the original memory-mode
check, initial length and looped flag. The unused third stack
argument is provisionally modeled as a DWORD flag.

ChangeTrack at 0x0048ADC0 is a 124/137-byte candidate. The original
rejects memory readers, reopens an invalid file handle, updates
metadata and initial length, and seeks using the requested byte
offset. The isolated graph folds the two failure epilogues; adding
actual Open/Seek sources inlines into 484 bytes. The two logging
helpers at 0x00477AF0 and 0x0048B010 are distinct release-build
no-op calls (RET 0); they are bound as declarations, not credited
as reconstructed owners.

### Sound command processing and time

- 0x00476D20 has nine dispatch entries (types 1..9), a 2473-byte
  instruction body and a table at 0x004776CC (36 bytes). The command
  queue compacts records of size 0x10C. The SFX queue processes 12
  slots, stops and remembers playing state for negative counts, or
  averages pan requests and applies cubic attenuation to effect volume.
- The stream object has four-byte packing, size 0xA8; timing doubles
  start at 0x38, 0x40, 0x48 and 0x50. Fade state is at 0x18/0x1C/0x20,
  play priority/flags at 0x24/0x28, playing/paused at 0x58/0x5C.
  The 0x0056AD80 sound manager's pending filename is at +0x2384, after
  72 waveform pointers; current cache filename is at +0x1984.
- Clock 0x00473390 uses critical section 5 and globals 0x00568C50,
  0x00568C58, 0x0056ACE0. Preserve its original multimedia fallback
  subtraction and 1000.0 scaling; do not silently repair the mixed
  clock-base comparison. It returns double in XMM0 privately.
  SeekSeconds 0x0048AF10 takes double in XMM1 and uses lock 12.
- The tick, play, clock and seconds-seek implementations are compiled
  source candidates only. Do not promote until actual LTCG graph and
  every linkage field match the complete original contribution.

### BGM buffer recreation

PrepareTrack (0x00489E90) matches all 577 bytes and nine linkages.
The 0x24-byte DSBUFFERDESC is stored at stream+0x60, the SoundDevice
pointer at +0x84, and the notification event at +0xA0. It releases
each existing buffer, deletes and reallocates the pointer array,
copies the saved descriptor with the new format, and registers
eight notifications per buffer at (i+1)*notifyBytes-1.
IID_IDirectSoundNotify binds to 0x004AD83C. MSVC unrolls the natural
eight-entry loop. Keeping distinct failure and success cleanup
after SetNotificationPositions restores the 0x2C frame and both
return paths, instead of storing HRESULT across shared cleanup.

### Sound buffer group lifetime

The vtables at 0x004B9038 and 0x004B9030 belong to a 0x88-byte
base buffer group and 0xA8-byte derived streaming object. Modeling
the inheritance in C++ preserves the previously verified member
offsets and reproduces the derived constructor (90 bytes) and
the three compiler-generated scalar deleting destructor entries
(38, 44 and 51 bytes). These generated owners are separately
classified, not additional authored methods. Their four units
share one canonical build directory and entry; otherwise the
replay driver groups the graphs but looks for a nonexistent
per-unit image. Both scoped replays passed.

The base constructor at 0x00489C00 is a 592/597-byte candidate
with actual Seek support, and its destructor at 0x0048A0E0 has
an 184-byte PDB contribution against the 179-byte instruction
extent. The extra five bytes are compiler-generated alignment;
do not credit the destructor until its complete contribution
and exception linkage are independently resolved.

CreateMemoryStream (0x004898F0) has a 794/771-byte candidate
(868 bytes with lifetime and seek support). It builds the reader,
DSBUFFERDESC (flags 0x18188), eight notification positions and
derived stream. The target uses sized scalar delete for the
trivial notification array here (unlike PrepareTrack's delete[]).
Its failure paths and currently unused ABI arguments are retained;
full runtime and allocation-failure semantics remain open.

### File stream creation and loader shutdown

CreateFileStream at 0x004895A0 is the companion to CreateMemoryStream.
The 44-byte stack argument layout is established by the caller
at 0x00452EE4. The target always opens the literal thbgm.dat with
the metadata, ignoring the supplied path and other unused inputs.
The descriptor and eight notifications follow the memory path.
The compiled candidate is 790/769 bytes, or 1072 bytes with the
actual Open, Seek and lifetime owners; the isolated/composed
graphs are not exact.

StopLoaders (0x00476320) matches 170 bytes and 13 fields. Thread
handles are manager+0x5718 and +0x571C, state +0x5724. If the first
handle is nonnull, state zero becomes one, then the function waits
on both handles in 100-ms waits, sleeps 1 ms on timeout and closes
and clears both handles. Two scoped replays passed.

### DirectSound startup

The CreateThread callback operand at 0x004718CD identifies the
previously missing 61-byte owner at 0x004763D0. SoundInitThreadProc
is exact with the real Initialize source in its build graph.
It passes manager+0x5728 (the saved window), waits for nonzero
loader state, sets manager+0x572C and returns zero.

Initialize at 0x00476410 has a 911/908-byte compiled candidate,
including the 84-row sound table search, initialization of 12 queue
IDs to -1, the four-byte device wrapper, DSSCL_PRIORITY, primary PCM
44100 Hz/stereo/16-bit format, 0x8000-byte secondary looping silence
buffer, 250-ms timer, default volume 100 and the 84 sound load calls.
The original CP932 diagnostics are retained. File/device failure
paths are represented, but the actual allocation and LTCG scheduling
are not exact. The wrapper destructor releases the COM device.

### Wave asset reader callback

The second loader callback at 0x004767B0 was absent from the initial
inventory. The CreateThread operand at 0x00453704 and the 117-byte
instruction extent identify it. It reads exactly 72 WAV files into the
manager waveFiles array through ReadGameFile, honors loader state 2,
logs the CP932 diagnostic if a file is missing, and waits for a nonzero
state after completing the reads. Its isolated canonical graph passes
117/117 with eleven fields; adding ArchiveReadAll.cpp inlines the
archive read and expands it to 344 bytes.

For LoadBgmFile, retaining the selected metadata pointer for the
final size store reduces the isolated contribution from 474 to 469
bytes (target 463); the scaled-index addressing and register allocation
are still unresolved. A four-member lock-region structure for LoadWave
worsens codegen, so the previous 673-byte candidate is retained.

### ANM script initialization and child handles

AnmLoaded::RestartPrototype at 0x004894E0 is exact (171 bytes,
one linkage). The second explicit argument is unused: the original
always loads prototype 7, preserving the VM's current position and
resetting both timers. The actual LoadPrototype graph inlines the
callee, so the exact scope is the isolated canonical owner.

AnmId::SetColor at 0x004892F0 is exact (46 bytes, two fields).
The adjacent FindChildId at 0x00489140 returns the child VM's
handle through the standard C++ aggregate return convention.
With actual AnmHandles support the 230-byte candidate reproduces
the second inlined lookup, but not its register allocation.

InitializeScript (0x00477D60) has a 306/310-byte candidate.
Loaded ANM scripts are at +0x120, the blocking flag at +0x128,
and the manager initialization counter at +0xC0. The original
sets the initial freeze mode to 2, runs the script once, and
changes mode 2 to 1 afterward. Missing scripts clear the entire
VM. The separate 2-bit anchor field at bits 11..12 and raw
render-flag union preserve existing member offsets. The remaining
mismatch is frame construction and exit scheduling, not a
reason to insert padding. All eleven selected ANM units passed
regression, including the two new exact owners.

### ANM operand dispatch

The encoded variable range begins at 10000. Three natural C++
switch-based operand resolvers now replay exactly, including their
compiler-generated jump tables and secondary byte selectors:

- ReadIntOperand (0x004781E0): 348 bytes, 22 resolved fields.
- ResolveFloatOperand (0x00478340): 316 bytes, 18 fields.
- ResolveIntOperand (0x00478480): 178 bytes, 10 fields.

The integer reference resolver tests mask bit zero rather than shifting
by the third parameter. The float reference resolver tests the requested
argument bit. Unrecognized codes return the input pointer. The integer
value resolver returns the input literal for unrecognized codes.
Rng::NextBounded (0x004615A0, 31 bytes) matches using the nonzero-limit
branch followed by a zero return; no random value is consumed for zero.

ReadFloatOperand (0x00477EA0) now matches the complete 824-byte body
and 62 fields using the real RunScript LTCG caller (XMM1 in, XMM0 out).
Snapshot the VM scale before drawing from the selected RNG. The two
RNG float callee bodies themselves are still candidates. All four new canonical units passed two cold replays;
all table bytes and local destinations were checked. No artificial
alignment, manual jump tables or assembly were added.

### ANM UV normalization and float RNG

NormalizeTexturePoint (0x00478540, 61 bytes) is exact, dividing by
640.0f and 480.0f, then clamping each negative component to zero.
It is the UV helper used after the script interpreter's quad update.

The RNG float routines at 0x004027D0 and 0x00402810 convert the unsigned
Next32 result to float, multiply by 2^-32 or 2^-31 (then subtract one).
The natural _fpreset() candidates are 64/56 and 72/64 bytes; the
compiler emits a CRT call rather than the original direct x87 reset.
The reset's exact floating-point environment and call context are
unresolved; no exact credit for either function. Do not use inline
assembly or fake reset intrinsics to force the original instructions.

### ANM procedural strip and ring construction

UpdateStripVertices (0x0047BEF0) has five primitive modes:
9 (closed ring), 13/14 (open arcs), 24/25 (3D strips).
The complete linked extent is 2133 bytes, comprising a 2098-byte
instruction body, two alignment bytes, four jump-table entries,
and 17 selector bytes. The C++ candidate uses a 28-byte screen
vertex (XY/Z/RHW/color/UV) and a 24-byte world vertex
(XYZ/color/UV). Calling the polar helper on the actual planar
member, rather than copying a temporary, and keeping the initial
angle normalization as a real call reduces the isolated contribution
from 2421 to 2277 bytes. Actual NormalizeAngle and Vec2::SetPolar
support changes it to 2481. None is exact.

InitializeRing at 0x004832F0 has a 646/620-byte candidate. It
releases old custom storage, allocates 0x4B0 bytes, sets callback
indices +0x5D4=4 and +0x5D8=6, initializes the center and 31 outer
vertices from the replay RNG, and bounds radial speed to +/-1/15.
The actual RNG/polar graph is 900 bytes. The Vec2 polar helper has
an 81/32-byte natural sin/cos candidate; the original single
x87 fsincos remains a blocker, not an invitation to use ASM.

Primary/secondary color interpolation setup at 0x0047D790 and
0x0047D690 have 235/222- and 264/251-byte candidates. Both convert
the source and goal BGR bytes into Int3 channels and reset their
timers. The secondary function sets the default secondary color
mode if no mode is selected. The remaining temporary-copy
scheduling differences persist with equivalent memcpy spelling.
Six relevant exact ANM units replayed after the layout changes.

### Typed ANM instruction access

AnmInstruction has signed 16-bit opcode, unsigned 16-bit byte length,
signed 16-bit time, unsigned 16-bit variable mask, then 4-byte operands
at +8. The stream is variable-length, not a fixed-size instruction array.
AnmVm::GetLoadedFile (0x004894D0) and AnmLoaded::GetScript
(0x0047D8F0) are exact (16 and 19 bytes). The seven Vec3Interpolator
duration/mode/initial/goal/tangent setters and timer reset at
0x00405A00..0x00405AA0 also pass complete replay. The nine related
entries pass twice; they are the actual callees of RunScript's
interrupt scan and vector interpolation cases, rather than placeholder
functions inserted to influence code generation.

### ANM interpreter staged instruction core

RunScript at 0x00478580 has a 13086-byte instruction body. The lower
dispatch uses a 53-entry jump table at 0x0047B8A0 and a 215-byte
selector at 0x0047B974, indexed by opcode + 1. The upper dispatch
uses an 83-entry table at 0x0047BA4C and a 314-byte selector at
0x0047BB98, indexed by opcode - 301. Opcode 300 is handled separately.
The default targets advance the instruction. The exact extent of the
complete linked contribution still needs confirmation.

src/AnmScriptCore.cpp stages 110 explicit opcode labels in natural C++,
with masked operand access, arithmetic, conditional and absolute
branches, interrupt label scan (including the -1 fallback), saved timer
and offset restoration, rendering flags, vector/color interpolation
setup and five custom-vertex allocation opcodes. It compiles with the
pinned MSVC /GL profile. This is a partial implementation with an
explicit unrecovered-instruction result; it is not the original
RunScript entry, does not run the original frame prelude or epilogue,
and is not integrated into the game runtime. No exact or complete
source-owner credit is assigned to RunScript. The operand evaluation
order, floating comparisons including unordered values, special sprite
selection, child creation, other geometric and math opcodes, callbacks
and inherited time scaling still require completion or validation.

AllocateCustomData at 0x00405D40 is the real 35-byte owner called by the
geometry allocation branches. It stores the byte count at +0x5CC,
calls malloc, and stores the pointer at +0x5C8. Its canonical
contribution and malloc relocation passed two strict scoped replays.
The five already exact script/resource/operand dependencies also
passed their selected regression replay.

### Interpreter interpolation start corrections

The three scale/UV setup methods at 0x004614B0, 0x0047D500 and
0x0047D580 (128 bytes each), and secondary alpha setup at 0x0047D600
(133 bytes) are exact with ordinary aggregate assignments and
FrameTimer::Reset. Unlike the vector Hermite setup, these four do not
clear the interpolation tangent fields. The staged interpreter now
calls the recovered owners, preserving those fields. Two scoped
replays passed for all four; VM reset and sprite setter also replayed.

### Remaining ANM dispatch branches and child effects

The staged opcode switch now covers the 136 nondefault opcode numbers
from the two original dispatch tables (including the separate opcode
300), plus explicit default marker 5. A table-versus-source audit
found no missing nondefault labels. This is coverage of reconstructed
branches, not runtime equivalence. The remaining default opcodes
advance by instruction length, as in the native dispatch.

Child creation 0x004888F0 is a 329/329-byte candidate (46 masked
differences); independent creation from a VM at 0x00488A40 is 246/246
with eight differences after loading the layer before setting the
active-script bit. The latter differences are in storing the resulting
handle and rechecking the critical-section initialization flag.
The 32-byte effect definition table at 0x004CCBF8 drives 0x0042AF70,
with a setup callback and six callback/state indices. The candidate
with actual FindVm support is 298/300 bytes. Quad dispatch remains 100/100.
Ancestor slowdown (0x00405BB0) now matches all 49 bytes in its actual
RunScript caller graph. A tail-recursive natural C++ implementation is
lowered by LTCG into the original parent-chain loop and preserves the
private XMM0 return convention.

The VM fields +0x498, +0x53C/+0x540, +0x5D0 and +0x5EC are now
typed for sprite frame, two render parameters, post-tick callback,
and sprite selection callback respectively. GameThread+0xB0 bit 1
is the script-freeze test. The complete frame owner remains to be
connected and probed.


### Native ANM interpreter owner

The staged instruction core has been replaced by src/AnmRunScript.cpp,
which defines the real AnmVm::RunScript member. The linked comparison
covers 14162 bytes through 0x0047BCD1, including the native selector
and destination tables. The isolated candidate is 13248 bytes with
12009 masked differences; its scope is diagnostic only. Direct table
lookup is used in the frame loop, with the actual resource accessors
retained for interrupt scanning. Position interpolation initializes
duration, tangents, mode and initial value before goal operand reads.
The previous real operand/access/interpolation graph was 10388 bytes;
LTCG inlining remains a substantial blocker. All eleven selected
exact ANM dependencies passed regression. No runtime or exact claim
for the interpreter.

### Timer assignment scheduling

FrameTimer::SetFrame (0x00405D10) and operator=(FrameTimer)
(0x00418C40) match 48 bytes each. The latter has its own original
entry and accepts a 20-byte copy; it copies only current, sets previous
to current minus one, resets the fractional value to the converted
integer, and keeps existing initialized timer flags. Reading the
destination current for the conversion and subtraction reproduces
MSVC's register schedule, whereas an independent float temporary
causes the ECX/EDX home-register divergence. The actual out-of-line
copy is used in RunScript interrupt save/restore. Two strict replays
passed for both and four related existing exact units passed.

### ANM RGB construction and interpolation update refinement

AnmRgb is a three-byte BGR type whose constructor at 0x0047D870
matches all 26 bytes. Both RGB interpolation opcodes construct
the source value before resolving goal components in B/G/R order;
the C++ call sites now preserve this order and use the real
constructor and typed setup methods. Both setup methods remain
non-exact.

The seven FloatInterpolator setup methods are now restored as natural C++
owners and pass canonical exact replay: Reset (0x0041F5D0), SetDuration
(0x0041F600), SetGoal (0x0041F610), SetInitial (0x0041F620), SetMode
(0x0041F630), SetTangentEnd (0x00429A60), and SetTangentStart
(0x00429A70). All seven have zero differing bytes and no link-resolved fields.

UpdateInterpolators now uses the native position branch order and
direct aggregate return-value assignments for scale and angle.
With FloatInterpolator and Easing support the candidate improves
from 571 bytes (490 masked differences) to 556 (445 differences),
versus the original 517 bytes. The result locals and GS layout
remain unresolved. RunScript's scalar UV interpolation setup now
routes through the seven exact FloatInterpolator methods in the native
call order; the declarations remain out-of-line so the caller graph keeps
the original setter calls. The minimal caller-graph candidate is 13408 bytes
with 11952 masked differences, compared with the previous 13344-byte /
12061-difference candidate. The two native switch tables and the remaining
large control-flow differences are still open. Five related exact ANM
entries plus the new RGB constructor replayed.

CreateFromVm return/lock variants and CreateChild zero-vector
initialization variants were tested but did not beat their existing
246/246 (8 masked differences) and 329/329 (46 masked differences)
candidates. No workaround or artificial layout instruction was kept.

### ANM cached render state

ApplyRenderState (0x0047D910) matches the complete 964-byte linked
contribution (923 instruction bytes, one compiler alignment byte
and ten 32-bit switch targets). The blend cache is manager+0x3120E08,
point filtering +0x3120E0E, U/V addressing +0x3120E10/+0x3120E11;
the state-call count is +0xC8. A change flushes the existing sprite
batch before updating the cache and issuing the D3D9 calls.
Use named D3D render/sampler constants. Mode 6 precedes mode 5 in
the natural switch source, which gives the exact original layout.
Both strict scoped replays matched all 46 fields, including local
switch targets. Four existing relevant exact units also replayed.

### ANM quad submission

SubmitQuad at 0x0047DCE0 has a complete natural C++ candidate covering
the 2532-byte native instruction/alignment extent and five switch
targets (2552-byte linked comparison). Scratch vertices at 0x00570520
have the existing 28-byte SpriteVertex layout. The manager adds offsets
at +0xD0/+0xD8; the VM retains four drawn XYZ corners at +0x4F0.
Pixel snapping follows the original current-rounding-mode operation
minus 0.5. The original uses x87 frndint; the candidate uses nearbyint.
The viewport fields at +0x10C of the context pointer at 0x004CD5DC
are provisionally modeled as D3DVIEWPORT9. Texture IDs are read from the
loaded sprite entry, split into slot and low-byte texture index, and
cached at manager+0x3120E04. Vertex mode is cached at +0x3120E0A.

Modes 0/1 select one color, 2/3 assign horizontal/vertical gradients,
and 4 multiplies the two VM colors with division by 255. Parent
modulation for modes 0/1/4 uses the parent's composed color at +0x52C;
the manager tint at +0x39724B0 uses saturated per-channel multiplication
shifted by seven. The current candidate uses ordinary named structs
and component arithmetic. The isolated graph is 2004 bytes, and the
actual ApplyRenderState/FlushSprites/QueueSprite graph is 2256 bytes.
Neither matches the original. All six selected existing exact ANM
units replayed after the newly typed member offsets.

### Immediate primitives and custom line state

DrawTriangleStrip (0x00480F70) improves from a 346-byte candidate
with 281 masked differences to 351 bytes with 22 differences,
matching the original extent. Keeping independent visible,
hierarchy-enabled and alpha checks recovers the native conditional
sequence. Remaining differences are confined to texture binding
and its register allocation; explicit file, texture, device and
index local variants did not improve it. DrawTriangleFan at
0x004810D0 is a 305/313-byte candidate. Both use real Direct3D
primitive types and the recovered render-state method.

DrawCustomLines (0x00406090, 501/510 bytes) uses the 20-byte
untextured XYZRHW/color layout and the existing other-vertex
buffer; its setup callback at 0x004062B0 (285/282 bytes)
establishes the exact 0x318 custom-data extent: 64 XY points
at +0, 64 packed colors at +0x200, initial angle at +0x300,
FrameTimer at +0x304. The draw vertex count is timer.current
at +0x308, not an independent counter. Both complete source
candidates remain non-exact. All five selected existing ANM
units passed cold replay after the layout changes.

The RGB initialization variants tested earlier did not establish
exactness; the previous typed BGR source is retained. This round
prioritized the adjacent rendering pipeline once the 964-byte
render-state match was established.

### Supervisor fog and depth-write caches

The four state transitions at 0x00454760/0x004547A0/0x004547E0/
0x00454820 match 55 bytes each. Supervisor+0xB28 is the fog cache
(D3DRS_FOGENABLE, 0x1C), not alpha blending. +0xB2C is the Z-write
cache (D3DRS_ZWRITEENABLE, 0x0E); this resolves the previously
standalone 0x004CD91C reference in DrawTriangleFan. Each transition
flushes pending sprites, updates the cache and returns the result of
the COM render-state call; unchanged state returns S_OK. Two strict
replays passed for all four entries, plus selected rendering regression.

### ANM world matrix and world-space strip

PrepareWorldMatrix (0x0047FEB0) has a 707/679-byte natural
candidate. The manager stores its prepared matrix at +0x31207B0.
The VM's matrix is rebuilt unless anchor bit 16 is set, combining
the base matrix and both scale fields with inherited Euler rotation.
The prepared translation preserves the original asymmetric treatment
of the matrix Z translation. Origin globals 0x0056AC80/84 are
provisionally named RenderOriginX/Y.

DrawWorldStrip (0x00480A50) is a 1302/1302-byte candidate with
57 masked differences. D3DXMatrixIdentity and the original branch
order for enabling/disabling Z-write reduce the initial 78 differences.
The remaining differences are in flag-store scheduling, texture binding
register allocation and local matrix scheduling. Actual Supervisor and
render/batch support produces 1367 bytes. Cached sprite pointer is
manager+0x3120E14; texture-transform refresh tests U scroll and both
UV scales as in the target. Seven selected existing exact units passed
after the member typing. Neither new function is exact.

### Projected quads and circular primitives

CalculateProjectedQuad (0x0047F090) is a 1051/1174-byte source
candidate, including both D3DXVec3Project calls, the original
depth rejection, projected reference-distance scaling, anchor
selection and rotated quad output. The shared render context at
0x004CD5DC has camera position +0, reference vector +0x30, view
and projection matrices +0x60/+0xA0, projection viewport +0xE0,
and clipping viewport +0x10C. The fog fields at +0x148..+0x160
are identified by the draw-dispatch distance-color path.

The circle fan, outline and band owners at 0x00482C10, 0x00482E70
and 0x00483060 use the 20-byte untextured vertex layout. Natural
C++ implementations reproduce the native allocation bounds,
polar construction, angle wrap, render-state changes and submission.
With the real separate polar owner declared, the compiled candidates
are 535/604, 501/490 and 684/612 bytes. The original passes three
float arguments privately in XMM1..3. The real polar method
(0x004832D0) is an 81/32-byte sin/cos candidate; the target uses
a single x87 fsincos. No exact credit for these five entries.
Five affected existing exact ANM units replayed.

### Native ANM draw dispatcher

DrawVm (0x00481210) is now a natural C++ member candidate, with
all 27 nondefault primitive modes of 0..28; 10 and 23 follow the
default return. The instruction contribution is 2680 bytes, followed
by a 15-entry jump table, 29 selectors, three compiler alignment
bytes and a 13-entry inner jump table (2824-byte comparison).
Draw callbacks use the table at 0x004B48D0. The typed four
20-byte world quad records begin at manager+0x3120E1C. Mode 7
transforms the XYZ coordinates and computes distance-based fog
colors, retaining the base alpha. The source connects the actual
quad, strip, world matrix, projection and circle methods.

The isolated comparison is 2856/2824 bytes with 2213 masked
differences. With actual projected quad, world matrix, world strip,
immediate primitives, circle and shadow support, the contribution
is 3468 bytes. Six callee owners are still declarations only:
0x0047F530, 0x00480160, 0x00481D90, 0x00482170, 0x00482590,
0x00482810. Their signatures are provisional, not matched ABI.
No full product closure or exact credit.

DrawShadowedQuad at 0x00482B40 has a 225/194-byte candidate.
It draws a one-unit expanded rectangle using both original RGB
values with half alpha, then draws the ordinary rectangle.
Six selected exact render-state/batch/Supervisor entries replayed.

### World quads and camera transforms

SetAnmCameraTransforms (0x004548E0) is exact (106 bytes, five
linkages). It flushes pending sprites when the manager exists,
sets the view and projection transforms, then copies the camera
drawing offsets from +0xFC/+0x100 to manager+0xD0/+0xD4.
Two scoped replays passed.

DrawProjectedFogQuad (0x0047F530) has a 2248/2428-byte compiled
candidate, including its five native color-mode switch destinations
in the comparison extent. The natural implementation applies
saturated tint, distance fog (cubic alpha attenuation for solid
and multiplied colors, linear for gradients), and the optional
near-distance alpha cutoff for modes 0/1. Original component and
floating-point scheduling remain open.

DrawWorldQuad (0x00480160) is a 2244/2284-byte candidate, including
the six native rotation-order table entries. It uses manager+0x3120E00
as the cached texture factor and +0x3120E18 as the vertex-buffer
pointer. The native 20-byte XYZ/UV vertex format uses texture-factor
modulation and selects the anchored quad by (3*anchorY+anchorX)*4.
The two larger owners are not exact or runtime-validated.

### Colored geometry dispatch completion

DrawColoredQuad, DrawColoredOutline, DrawColoredLine and DrawColoredTriangle
(0x00481D90/0x00482170/0x00482590/0x00482810) have natural C++ candidates
of 903/981, 921/1046, 583/639 and 834/814 bytes, respectively.
They preserve the native buffer-capacity checks, per-axis anchor
selection, rotation, per-vertex colors, viewport offset, untextured
state transitions and draw count. The line owner has an unused
fifth stack argument and writes the next three RHW scratch members,
although its draw uses two vertices. These are observed native
operations, not artificial padding. The original private floating
convention and sin/cos lowering still differ.

The real caller graph for DrawVm now includes all six previously
missing direct drawing owners. The composed comparison (including
the projected/world/colored/strip/circle geometry and quad
submission sources) produces 3580/2824 bytes, 2979 masked differences.
The composed DrawColoredQuad candidate is 904/981 bytes. These are
compiled candidates only; no full transitive link or runtime claim.
Five selected exact render and camera units replayed.

### Four camera records

Supervisor contains four contiguous 0x164-byte render contexts
starting at +0x25C (then +0x3C0, +0x524, +0x688). The initializer
at 0x00454B20 constructs the full-screen context at index 2,
then copies and changes the viewport for indices 0, 1 and 3.
The projection viewport is +0xE0, viewport mode +0xF8,
draw offset +0xFC, additional offset +0x104, clipping
viewport +0x10C and game-area rectangle +0x124. The field
of view is +0x54; the recorded initial value is pi/6.

BuildAnmCameraMatrices (0x00454950) constructs the eye at the
viewport center and a distance of integer half-height divided
by tan(half FOV), looking toward Z=0 with up (0,-1,0).
The perspective uses near/far planes 1 and 10000. Its isolated
candidate is 465/457 bytes and actual tangent support gives 451.
InitializeCameras has a 992/1059-byte isolated candidate. The
tangent owner (0x00456240) has a natural 14/23-byte candidate;
its private XMM convention remains unresolved. These are
non-exact source owners. The eight existing exact units directly
including Supervisor.hpp all passed scoped replay with the typed
camera array. World-strip aggregate/result/UV assignment variants
did not improve the existing 57-byte discrepancy and were discarded.

### ANM texture and handle operations

AnmTexture::Clear (0x00489030, 117 bytes) clears the level-zero
surface through LockRect and memset(Pitch*Height), then unlocks
and releases. The texture record has size 0x18, with COM texture
+0, input data +4, input size +8, bytes per pixel +0xC, entry
pointer +0x10 and flags +0x14. CreateRenderTargetTexture
(0x00486560, 68 bytes) sets flag bit zero, creates an A8R8G8B8
default-pool render target and stores bytes per pixel based on
the Supervisor back-buffer format. Both match.

AnmId::ReplaceScript (0x00488FD0, 92 bytes) resolves the current
VM, hides it and sets its instruction offset to -1, creates the
new script in the same file and replaces the handle. The original
also writes the old VM's two ANM slot fields after creation.
AnmId::Interrupt (0x00488E50, 17 bytes) is a direct forwarding
member. All four owners passed two strict scoped cold replays,
with three existing render/camera/sprite owners also replayed.

### ANM texture filtering, upload and unloading

UnloadFile (0x00486FC0, 373 bytes) matches all ten linkages.
Separate signed negative-slot and unsigned >=33 tests reproduce
the original branch sequence; the combined check contracts to an
unsigned bound and changes loop alignment. The owner releases each
texture and input allocation, frees the six owned arrays/buffers,
then performs sized delete of the 0x13C-byte AnmLoaded record.
Both strict scoped replays passed.

FillTransparentTexturePixels (0x004858E0) now has a natural
1930/2006-byte candidate including the complete four-format switch
and its 30-byte selector. Alpha-zero pixels receive averaged RGB
from nontransparent left/right/up/down neighbors. The four native
formats are UNKNOWN/A8R8G8B8, A1R5G5B5, A4R4G4B4 and A8R3G3B2.
The code keeps alpha unchanged and uses the actual locked pitch.
The first implementation differs substantially from native stack
and loop scheduling and is not exact.

UpdateTextureImage and the two texture creation paths at
0x00486140/0x00486390 now have compiled source candidates, 105/117,
598/584 and 448/454 bytes. The embedded image header has pixel
payload at +0x10; the version-8 entry has low-resolution flag
at +0x22. These routines use real D3DX texture and surface operations,
cropping and low-resolution resampling. Native filter value 0x30004
is retained; no fake code generation helpers. Seven selected
existing/new exact resource units passed replay.

### Incremental ANM resource loading

AdvanceFileLoad (0x00486920) matches all 666 bytes in the actual
LoadFileEntry/AnmVm::Reset/RunScript/FrameTimer::SetFrame build
graph. The field at AnmLoaded+0x128 is a one-based incremental
load step while nonzero, not just a boolean. Each call advances
through one resource entry and accumulates the sprite and script
bases. After the final entry it resets the prototype VMs, sets
their slot/script fields and starts both timers at -1, then runs
the first script frame and clears the step.

The first candidate with these real callees was 666 bytes with
64 masked differences. Ordering the script and sprite totals,
entry increment, slot/flag stores, and using the actual
FrameTimer::SetFrame(-1) (which is naturally inlined) resolves
all differences. All five fields and two scoped cold replays
passed; the existing exact VM reset and timer assignment remain
unchanged.

Preload (0x004865B0) and LoadFileEntry (0x00486BC0) are 555/546
and 894/1018-byte isolated candidates. Real texture support
gives the latter 926 bytes. They preserve the native external
image, embedded pixel, named blank and @R render-target cases,
Japanese diagnostics, sprite and script table offsets. Resource
byte accounting is at AnmLoaded+0x130 (not +0x12C). The version-8
entry's variable offset table starts at +0x40, followed by
20-byte sprite records and 8-byte script offset records. The
resource-lifetime and incremental-load owners match; the full
resource loader and runtime behavior remain to be verified.

### ANM deferred tree release and frame traversal

QueueVmRelease at 0x00488110 matches 265 bytes, including the local
recursive call. It recursively collects children before the current
VM, guards against duplicate insertion using state 0x100, and
detaches the VM from its parent list. Use a real pointer to the
parentNode subobject for unlinking, then clear next before previous.
Direct member accesses caused 21 differing bytes; the subobject
pointer reduced the difference to two, and the native clear order
resolved those. Both scoped strict replays passed.

The two tick owners at 0x00487ED0 and 0x00487FE0 clear the draw-link
fields of 37 world scratch VMs and nine overlay scratch VMs,
respectively, beginning at manager+0x3960E84 and +0x396EE40.
They process the corresponding live list and defer actual release
until traversal completes. The overlay tick resets manager+0xE0,
the draw count. Candidates are 247/267 and 311/301 bytes.
DrawLayer (0x00488260) has a 236/238-byte candidate (57 masked
differences), with world layers 37..45 translated down by 13 and
overlay layers 24..32 translated up by 13; other overlay layers
outside 37..45 use 39. All are natural source, not exact yet.
Six selected VM/resource owners passed scoped regression.

TickOverlay now matches all 301 bytes and 11 fields, including the
actual recursive queue, interpreter and release owners. Initializing
the stack sentinel via AnmVmNode::Init(NULL), rather than an aggregate
zero initializer, reproduces the eight-byte aligned frame, traversal
registers and unaligned node store. TickWorld shares the natural
node initialization, but is still 237/267 bytes: its native GS frame
contains additional unexplained locals. No synthetic stack allocation
was added. The related four units passed regression and the new owner
passed a second scoped cold replay.

### Resource wait and generic VM construction

PreloadFile (0x004867E0) allocates and clears a 0x13C-byte
AnmLoaded, writes the manager slot and calls the actual Preload.
Its isolated and actual preload graph produce 151/157 bytes;
normal new/memset scheduling eliminates the redundant initial slot
clear. LoadFile (0x00486880) returns a cached entry or initiates
the incremental load, then waits until step zero or the
Supervisor+0x834 state has bits 0x180. The original disabled trace
entry 0x00489590 immediately returns. AnmLoadDiagnostic represents
this behavior in ordinary C++ without exact credit. The separate
wait owner is 150/147 bytes; actual load/preload/trace support
inlines to 256. The native diagnostic retention and register
preservation remain unresolved.

CreateVm at 0x00488770 is the general VM creation entry used by
the six call sites around 0x00431000. It takes script, position,
angle, layer, mode and optional VM result; mode bits 1/2/4/8
control coordinate translation, list selection and preservation
of inherited position. The coordinate adjustment is +320/+16.
Overlay insertion clears the freeze-mode bits. The 364/383-byte
natural candidate and 1375-byte composed allocation/list/script
graph are not exact. The typed scratch VM arrays and Supervisor
wait state preserve existing offsets. Ten selected exact units
passed scoped regression.

### Nine anchored world quads

InitializeWorldQuadBuffer (0x00485110) creates a managed 720-byte
XYZ/UV vertex buffer (nine 80-byte quads). It first initializes a
centered 256-by-256 quad in manager storage at +0x3120E1C and
copies XYZ and UV into the separate 24-byte color-vertex array at
0x00570590. It then fills the nine anchors in column traversal
order 0,3,6,1,4,7,2,5,8, with successive 128/256-unit shifts.
The final mutated scratch quad is retained as in the native owner.

The previously uncommitted 2011-byte candidate is now a 1984-byte
candidate using the actual 80-byte quad type, explicit component
initialization and aggregate assignment. The original is 1985
bytes; 1568 masked differences remain, largely due to scheduling.
Seven relevant existing exact units, including the actual overlay
tick and incremental loading graphs, passed scoped regression.

### Camera selection and draw-phase callbacks

The camera pointer at 0x004CD5DC and mode at 0x004CD5E0 belong
to Supervisor at +0x7EC/+0x7F0. The viewport offset components
at camera+0x104/+0x108 are integers, unlike the float draw offset
at +0xFC/+0x100. Camera+0x124 is a D3DVIEWPORT9 used for the
game-area clip; its first four fields are the previously recovered
game-area rectangle. These typed owners reproduce the target loads,
conversion and store order without volatile or artificial spills.

SetGameAreaCamera (0x0041B3B0, 113 bytes) and the five draw callbacks
at 0x004876B0/0x00487940/0x00487A10/0x00487AE0/0x00487CE0 match
178/197/197/222/197 bytes respectively. All six passed two strict
scoped replays (the second run was restarted in two batches after
an interrupted process). Their isolated contributions have 100
resolved fields in total. The callback addresses and complete RET
boundaries are supported by the 0x00483820 constructor's explicit
registration operands. Four other callbacks at 0x00487BC0,
0x00487C50, 0x00487DB0 and 0x00487E40 are natural 138-byte candidates
with three mismatched bytes in the initial argument/register move.
They remain non-exact. Actual SetAnmCameraTransforms support
inlines into the SetGameAreaCamera probe (201 bytes); full
production call graph still needs work.

### Immediate surface copy

CopyAnmSurface (0x00487580) copies a source surface rectangle into
the texture identified by ANM slot and texture index. The destination
is locked after the successful copy, and the alpha byte at offset
three of each destination pixel is made opaque. Preserve the native
loop bounds (outer right-left, inner bottom-top) and unsigned pitch
division by four until runtime evidence supports a different
interpretation. The 239-byte inventory extent includes the final
two noninstruction bytes. The natural isolated candidate is
239 bytes with 112 masked differences; real FlushSprites support
expands the candidate to 415 bytes. This is not an exact match.

The camera callback prototypes are now available to the future
manager constructor reconstruction. Constructor registration
operands identify nine newly inventoried draw callback owners;
the five exact callbacks and four remaining three-byte-difference
candidates do not constitute a reconstructed manager constructor.

### VM object lifetime

The optimized AnmVm constructor at 0x0041B760 matches 37 bytes
and its memset linkage. The manager constructor passes its address
at 0x004839CB to the scratch-array construction iterator. The native
pool construction context at 0x00484E00 still has extra preliminary
timer-flag clears; do not claim that owner from the optimized match.
The C++ destructor calls ReleaseCustomData. The original exception
semantics are reproduced by a potentially throwing destructor
(noexcept(false)); the implicit modern nonthrowing destructor added
an unwanted termination guard to ReleaseVm. Ordinary delete now
reproduces the existing 403-byte exact ReleaseVm and avoids duplicate
cleanup. The actual overlay tick and incremental load graphs and
VM reset/prototype/unload replayed successfully.

### ANM manager construction and callback registration

AnmManager::AnmManager (0x00483820) now has a real C++ lifetime
candidate covering the complete 5587-byte native contribution.
It embeds the 0x1C-byte polymorphic WorkerThread at +0, the
auxiliary VM at +0x31207F0 and a single 46-entry scratch VM array
at +0x3960E84. The complete object size is 0x39724B8. The native
constructor clears the object after constructing its embedded
objects; preserve this original behavior, including its unusual
worker vptr clear, rather than presenting it as a general safe
C++ initialization idiom.

The 32768 pool records contain 32767 allocatable entries; the
last index denotes dynamic allocation. The source registers two
tick and 42 draw callbacks in native priority/order and initializes
the separate uncolored and colored scratch vertices. Native
FrameTimer construction clears flags bit zero before VM
initialization. The real optimized VM constructor still matches
37 bytes; the implicit pool constructor now also matches its
159-byte contribution in the actual manager build graph. The latter
is compiler generated, not a separately authored source function.

With the pinned compiler's documented /Zc:throwingNew option
the manager candidate has 5587 bytes, with 46 masked differences
in two repeated UpdateFunction constructor store schedules.
This option is a local diagnostic profile supported by the native
absence of new-null branches; do not change the global profile.
Restoring normal pointer initialization order and the 32-bit
blend cache group gave the substantive improvement from 355
differences. Ordinary value-initialization forms do not remove
the last 46 differences; using the real registration factory
graph inlines too much. No exact credit for the manager constructor.
The manager destructor remains a candidate: the native first
world-list release is inlined but the overlay release is not.
The compiled implicit pool destructor is 16 bytes versus the
native five-byte tail-call entry.

TickAnmWorld (0x00488220, 43 bytes) checks the 32-bit
GameThread flags at +0xB0 before dispatching. TickAnmOverlay
(0x00488250, five bytes) tail-dispatches the overlay update.
Both registered callbacks and the pool constructor passed two
strict scoped replays. Existing exact lifecycle, update-registry,
timer, worker, rendering and laser-initialization owners passed
the selected regression after the layout/lifetime changes.

### Dynamic and pooled VM allocation

AllocateAnmVm (0x00489320) matches all 420 bytes with the real
AnmVm constructor and the local /Zc:throwingNew profile. Moving
id(0) into the constructor's member initializer list, before the
script/elapsed timer members in the declaration order, removes
the last 21 masked differences in the dynamic allocation branch.
Both the optimized 37-byte VM constructor and the 159-byte
implicit pool constructor continue to match. The manager constructor
remains 5587/5587 bytes with 46 differences; it does not regress
from this source correction. Four fields and two strict scoped
replays establish the allocator match; the existing LoadPrototype
also replayed. The older PreloadFile candidate did not improve
with the throwing-new option alone.

### Update registration object construction

CreateUpdateFunction (0x00401530) matches all 106 bytes with the
documented per-unit /Zc:throwingNew profile. The three callback pointers
are initialized in the UpdateFunction member initializer list, preserving
the original initialization of flags, priority and intrusive node.
RegisterTick and RegisterDraw now use a separate traversal pointer;
each is 171 bytes with one differing register operand at offset 0x5E,
down from twelve. Two cold replays of the factory passed, and both
existing update traversal owners replayed. The registration routines
are not yet exact.

### Complete manager constructor

AnmManager::AnmManager (0x00483820) now matches all 5587 bytes
with the actual AnmVm lifetime support and per-unit /Zc:throwingNew.
Initializing the three UpdateFunction callback pointers in the
member initializer list resolves the last 46 masked differences.
The original writes the four RHW members in descending vertex order
and writes U before V; the preceding masked candidate had reversed
some of those accesses. The actual aggregate member addends now
bind consistently to the two global quads at 0x005704C0/0x00570520.
The DrawAnmLayer template uses namespace linkage, allowing every
callback destination to resolve by its actual symbol rather than
a nearest preceding public.

The original EH field points to 0x004AC5B2. The corresponding
compiler-generated label __ehhandler$??0AnmManager@th18@@QAE@XZ
is static and lies within an executable PDB contribution of the
manager object, not an independently owned function. The previous
public-only diagnostic gave a misleading nearby symbol. The
comparator now supports an opt-in static_source for DIR32 fields:
the exact static MAP label must be unique, owned by the specified
producer object and contained in its unique executable PDB
contribution. Public, local and complete-extent checks are unchanged.
The field has no arbitrary addend. Wrong producer, wrong label,
missing qualification, shifted target, changed addend, missing
field and shortened extent were rejected or mismatched in the
actual constructor graph. Two cold builds verified all 170 fields.
The implicit pool constructor shares this build graph and still
matches. This establishes the constructor's code contribution,
not independent matches for its EH funclets or complete runtime
closure.

### Actual registered layer and lifetime entries

The exact manager constructor's 33 ordinary DrawAnmLayer
instantiations correspond to the 33 observed eight-byte original
callback owners. Each pushes the original layer, calls the actual
DrawLayer symbol at 0x00488260, and returns. Their identities follow
the constructor's verified callback fields, not a scan of padding.
The one shared C++ template generates all these bodies; these are
not 33 separately authored source implementations.

WorkerThread::~WorkerThread (0x00402B20, 11 bytes), its scalar
deleting destructor (0x00402AF0, 41 bytes), and AnmVm::~AnmVm
(0x0041B750, 5 bytes) also match their real contributions from the
same constructor graph. The scalar deleting wrapper is compiler
generated. Together these 36 owners contribute 321 exact bytes;
all were replayed twice using one common cold build per pass.
The first pass also replayed the 5587-byte manager and 159-byte
pool constructors. The pool destructor remains 16/5 bytes and
the full manager destructor remains a 632/593-byte candidate
with actual ReleaseVm support. No new exact credit for them.

### Recursive child search

AnmVm::FindChild (0x004890B0, 142 bytes) is exact. In the terminal
node branch for a root scriptId of -2, the original reloads the
child pointer from the current intrusive node after its recursive
search rather than returning the earlier local child pointer.
This natural change preserves the distinct native return paths and
resolves the 136-byte candidate's differences. The self-recursive
call is internal to the contribution. Two cold replays and the
eight selected existing handle/hierarchy/deletion units passed.

### Preload entry traversal refinement

AnmLoaded::Preload (0x004865B0) now advances using the checked
nonzero nextOffset directly, matching the native first-pass count
loop instead of rechecking the offset inside Next(). The second
pass retains the external texture name across the read and advances
the entry index before testing the next offset. It only resolves
the name for entries without embedded data. The isolated and
actual ArchiveReadAll graphs both produce 530/546 bytes with 293
masked differences (previous 555 bytes, 401 differences).
The original 0x228-byte stack frame, allocation call scheduling
and local register layout remain unresolved. Alternative buffer
sizes did not improve the comparison. No exact credit.

### Manager destruction exception semantics

AnmManager::~AnmManager (0x00484EB0) uses the original EH handler
at 0x004AC5D0 and FuncInfo at 0x004C156C. The native maxState is
zero and EHFlags is 5 (synchronous handling plus noexcept).
Declaring the real C++ destructor noexcept, rather than
noexcept(false), removes the unnecessary member-unwind states.
With actual ReleaseVm and AnmVm lifetime support under the local
/Zc:throwingNew profile, every one of the 593 bytes through the
native RET matches after separately reviewing all 15 linkage
fields, including the static EH handler. The PDB contribution
is nevertheless 598 bytes: five naturally emitted INT3 bytes
follow RET. The original has a gap before the next owner, but
the reviewed native extent is 593 bytes. Do not enlarge that
extent merely to claim a match. This remains non-exact under
the complete-contribution oracle. Explicit empty/defaulted
AnmPoolEntry destructors did not resolve the 16/5-byte pool
destructor discrepancy and were discarded.

The shared actual manager constructor graph replayed all 38
existing exact owners, including the 5587-byte constructor.
ReleaseVm, AllocateAnmVm, AdvanceFileLoad, TickOverlay and
UnloadFile also passed their selected cold replays.

### Worker startup call boundary

WorkerThread::Start (0x00402BB0, 61 bytes) matches its complete
isolated LTCG owner after separating it from Wait into
WorkerThreadStart.cpp. Both real function definitions are retained.
The exact Wait owner (126 bytes) also replayed. Combining the two
small source objects in an LTCG probe inlines Wait and expands Start
to 167 bytes; a normal non-LTCG support probe confirms the original
call boundary but is not the canonical acceptance graph. The
production inlining decision remains a later integration question.

### Replay stream I/O and playback loading

WriteFileBuffer (0x004022A0, 310 bytes) and ReadFileStream
(0x004024A0, 87 bytes) match in their complete isolated LTCG
contributions. The write helper takes path/data in ECX/EDX and
size on the stack; its native comparison is size != written.
The read helper accepts size in ECX; on allocation failure it
closes the global stream without releasing the retained lock.
The original trusted file/resource contract is preserved.
The write diagnostics were checked against their original
NUL-terminated string data. All 35 linkages and two cold replays
passed for these two owners.

ReplayManager::LoadPlayback (0x00462680) is now represented by
a natural 696/691-byte candidate. It validates the disk replay
header (magic t18r, version 6), loads the compressed payload or
uses the archive resource, applies the two existing game resource
decode calls and LZSS decompression, and indexes the native
stage records. ReplayFileHeader is 0x24 bytes, data header 0xC8
with stageCount at +0xA8, stage records 0x126C bytes with frame
count +4 and payload bytes +8. The ReplayManager's decoded
allocation is +0x204, filename +0x21C; its size 0x31C is
confirmed by the allocating caller at 0x00461CF0.

The real LoadPlayback caller graph establishes the private ECX
ABI of FileExists (0x00402220), matching all 128 bytes and 14
linkages. Its canonical unit uses pdb_source=src/FileStream.cpp
because the producer is the support object, not ReplayLoad.cpp.
Two strict replays passed after qualifying the producer; no
comparator change. The complete LoadPlayback graph itself is
not exact (789 bytes with actual FileStream/FileBuffer support).
Existing stream close, replay append and chunk release passed.

### Replay object lifetime and serialization

CreateReplayInspector (0x00461CF0) matches the complete 191-byte
owner, including its real array constructor and destructor references,
0x31C-byte allocation, mode 2, load and failure cleanup. The
qualified static EH linkage is at 0x004AC3E7; the existing static
linkage mechanism verifies its exact producer and executable PDB
containment. ReplayStageData's destructor at 0x00463220 matches
41 bytes after restoring the chained node-clear order. Its 48-byte
constructor has a 68-byte candidate: the compiler eliminates the
native whole-record SIMD zero clear before subsequent pointer
initialization. Both callback operands in CreateReplayInspector
establish the two previously omitted stage lifetime entries.
Two strict cold replays passed for the inspector and stage destructor.

ReplayManager's destructor at 0x00461AD0 uses native EHFlags=5,
maxState=0, so its noexcept declaration recovers the original
cleanup shape. The actual ReplayChunks graph produces 532 bytes;
the first 527 instruction bytes compare equal after linkage masking,
but five naturally generated trailing INT3 remain in the complete
PDB contribution. This is not strict exact. The related ANM
manager destructor has the same unresolved contribution-boundary
problem even with a separate source file; no oracle or reviewed
target extent was changed.

SaveReplay (0x00461E90, 2032 bytes) now has natural C++ covering
stage accounting, the final input sentinel, header and snapshot
serialization, separate input and FPS sequences, LZSS compression,
the two inverse resource transforms, and the two aligned USER
records containing replay details and a comment. The native
file-header +0xC field is the trailing metadata offset. The
recorded slowdown is dataHeader+0xA4, stage count +0xA8, character
and variant +0xAC/+0xB0, rank +0xB4, and completion stage +0xB8.
The current candidate is 2035 bytes with 1584 masked differences
in the actual ReplayChunks/LzssEncode/ResourceBlock graph; initial
isolated candidate was 1640 bytes. Actual frame append and inline
stream I/O substantially restore the original code shape. The
source retains the original trusted data and file failure behavior.
Neither load/save nor the manager destructor is runtime validated.

### Replay frame callbacks and timing

The game input state uses the second 32-entry bank of each counter
array inside the existing InputState object. Its current/previous/
repeat/rising/falling words are at +0x218..+0x228, with long holds
at +0x230. UpdateGameInputRepeats (0x0042ABC0) now compiles to
163 bytes with three XOR register operand differences at the tail.
Both hardware input repeat and auxiliary reset retain their matches.

RecordReplayFrame (0x00462940) and PlayReplayFrame (0x00462A50)
are real registered callbacks with 259/258 and 458/468-byte
candidates. Recording samples FPS every 30 frames, saturating
at 256 after adding 0.5. Playback consumes input triples, checks
the all-ones end sentinel and feeds the separate FPS stream.
The pause-menu transition at 0x004588F0 is still a declaration.
DrawReplayFps (0x00462C50) matches all 193 bytes and seven fields
under the per-unit /GS- profile: the native small variadic-draw
caller has no stack cookie. The actual format is "%3d", with
thresholds 30 and 50 and position (383,450,0). Two scoped replays
passed, and the existing input and replay entries replayed.

The replay header timestamp at dataHeader+0x10 is int64_t:
0x0049B46A writes both dwords and is _time64; the corresponding
gmtime callee at 0x0049B739 consumes the full 64-bit value.
FinishReplayMetadata at 0x00461E40 has a 68-byte standalone candidate
for a 78-byte native extent (the final RET 4 ends at 0x00461E8D).
A probe rooted in PauseController::UpdateMenu specializes the
constant argument, producing a 39-byte body with no normal-stage
branch. The second observed native caller at 0x0046A80C also passes 1;
neither call alone establishes an exact generic linked body.
The prior provisional time32 declaration in SaveReplay has been
corrected to gmtime64. No global compiler configuration change.

### Shared game configuration

The 0x88-byte GameSettings record at 0x004CCFC4 is written to
th18.cfg and copied into replay metadata. The three binding
arrays begin at +4/+0x18/+0x2C, deadzones at +0x40/+0x42,
and the common option word at +0x50 (0x004CD014). The sound
cache bit 0x10 and recording focus bit 0x200 are accesses to
this containing object, not independent overlapping globals.
Both existing non-exact sound owners compile to their previous
469 and 2620-byte lengths after the ownership correction.

Initialize (0x00444DD0) is a 141/138-byte natural candidate.
The native option OR after memset and the order of unaligned
default stores still differ. SaveGameSettings (0x004561E0)
matches all 90 bytes and 13 fields, including the original
CP932 diagnostic checked against 0x004B6C10. The real small
FileBuffer support graph inlines the write, so the canonical
isolated LTCG owner is retained. Two strict cold replays and
the existing file write and FPS draw replays passed.

### Replay initialization and auxiliary tick

ReplayManager::Initialize (0x004615E0) now has a real C++ owner
covering recording (0), playback (1), and inspection (2).
Recording allocates the 0x24 file header, 0xC8 data header and
0x126C stage snapshot, initializes the deterministic stage
pattern, and registers the recording, auxiliary and FPS draw
callbacks at priorities 17, 35 and 77. Playback restores the
saved settings, RNG seed, initial run and mode flags, then
registers the playback versions at the same priorities.
The first run-state record starts at snapshot+0x68 and the
second at +0x968; the four observed FrameTimer flag clears
belong to these two actual C++ members. The configuration
record at dataHeader+0x1C and GameThread+0x28 is the same
0x88 GameSettings type. Stage initialization also retains
the 20 original arithmetic-pattern words at +0x18 and
the flag word at +0x1268.

The candidate is 1044/1259 bytes in isolation, 1102 with the
actual settings owner, and 1326 with actual chunk/settings/
load/registration sources. Repeated callback construction,
allocation exception handling and local scheduling still
differ. Forcing all callback helpers inline produced 1320
bytes and more differences; noexcept trials did not resolve
the native frame, so those experiments were discarded.

ReplayAuxiliaryTick (0x00462C30) is a complete 29-byte match
with two linkages. Its native registration is in Initialize;
it returns 1 for the freeze bit and tail-calls ReplayFastForward
otherwise. The latter has a 128/139-byte candidate. It invokes
the real BgmStream::SeekSeconds using the 60.0 divisor on
release of fast-forward input; that small composed graph
inlines to 372 bytes. The private double ABI is not matched.
Two strict replays verified the wrapper. The inspector, file
existence, FPS draw, stage lifetime, chunk and selected game
mode/ANM callbacks passed scoped regression.

### Pause state and sound suspension

PauseController::SetState (0x00457740) matches 130 bytes. The
native two FrameTimer members begin at +0xC and +0x20; the
selection is +0x108, current and previous states +0x1EC/+0x1F0,
and substate +0x1F4. Both timers use the actual Reset semantics.

SuspendSoundEffects (0x00444D80) matches 76 bytes and three
linkages. It clears the first sound queue ID and loops through
the 84 SoundBufferEntry records, saves DSBSTATUS_PLAYING and
stops each nonnull buffer. The native loop bound compares
signed 32-bit addresses; intptr_t preserves that observed
comparison, with both endpoints owned by the real SoundManager.

HidePauseGui (0x00457810) has an 86/88-byte natural candidate
for the two GUI VM pointers at +0x84/+0x88. The real recursive
hierarchy support graph inlines the helper to 137 bytes.
The private register-preservation decision remains open.
Both exact entries passed twice, along with selected existing
Replay and ANM callback regressions.

### Replay-end pause transition and background capture

The native background capture owner (0x00458480) creates overlay
script 59 using the ANM file at 0x004CD61C, resolves the returned
ID, takes its loaded sprite rectangle and copies the game-area
rectangle from Supervisor+0x1B0 (a different surface pointer
from the existing +0x1B4 back buffer). The screen rectangle uses
the scaled 384x448 area, centered on DisplayOriginX and starting
at DisplayOriginY. Both right/bottom coordinates subtract 1.
The current source preserves the original handle failure path
and its subsequent trusted VM access. The actual FindVm graph
produces 488/502 bytes; stack alignment and lookup scheduling
differ.

EndReplayPlayback (0x004588F0) now has a real C++ definition.
It calls the matched SetState and SuspendSoundEffects owners,
captures the background, creates front ANM script 150, interrupts
it with 3, queues the Pause BGM command and saves the two global
display/speed values. The pause object's handles are +0x1E4/+0x1E8,
saved display value +0x208, speed +0x2E0, flags +0x3F0 and front
ANM +0x3F4. The meaning of the integer at 0x0056AD00 remains
provisional. The isolated contribution is 309/306 bytes.
With real overlay creation it expands to 459 bytes; PlayReplayFrame
now links the actual end transition, expanding to 782 bytes.
These are natural compiled candidates, not exact or runtime
validated. Ten selected existing rendering, GUI, sound and
replay owners passed scoped regression.

### Ordinary pause and recorded play time

EnterPause (0x00458680, 624 bytes) now has a natural member
implementation. It accounts for time before changing pause state,
uses front ANM script 148 or 149 according to GameThread+0xD0,
interrupts the menu with 3, suspends sound effects and processes
queued sound commands before capturing the game area. It saves
display/speed state and hides the dialogue and GUI. If a card
shop exists, it deletes the panel and both icon trees for each
offer, clearing the handles before removing the description.
The isolated candidate is 598 bytes with 393 masked differences;
the actual time/capture/state support graph produces 1209 bytes.
This is not exact or runtime validated.

GameState::AccumulatePlayTime (0x00443DC0) uses its time origin
at +0x120. The original reads the live global character and
variant, rather than the receiver's run state. The native time
delta is converted to integer centiseconds, added to the total
at ScoreData+0x5F500 and to the selected character's value at
+0x64D0 plus the 0x130F0 character stride. The actual score
layout has five CharacterScores records beginning at +8, as
confirmed by the initialization loop at 0x004638EB. These
fields correspond to ScoreStatus+0x48 and CharacterScores+0x64C8.
The isolated candidate is 166/147 bytes; the actual SoundClock
support graph gives 158 bytes with 107 masked differences.
The private double return ABI and stack/register scheduling
remain unresolved. Ten selected score, shop, replay and pause
exact owners passed regression after the layout changes.

### Pause menu cursor and score helpers

SetSubstate (0x004577D0, 57 bytes), MenuCursor::IsDisabled
(0x0041B2D0, 61 bytes), and MenuCursor::Disable (0x0045A4D0,
121 bytes) are exact after two strict scoped replays. The actual
pause cursors are at +0x34 and +0x10C, each of size 0xD8. The
store at +0x108 in SetState clears the command cursor's disabled
count, not an independent selection. Existing SetState and
card shop cursor/state matches were replayed.

InsertCurrentScore (0x00457870) is a 214/235-byte candidate.
It inserts into the selected difficulty's rank table, shifts
lower scores and records the original 64-bit date and slowdown.
ResumeSoundEffects (0x0045A4A0) is a 47-byte record traversal
candidate with 14 masked differences. The interior data-member
cursor diagnostic reduces the differences to one conditional
branch opcode, but the ordinary record traversal is retained
pending a clearer source formulation.

### Continue resource setters

GameRunState::SetPower (0x00412FA0, 36 bytes) and SetBombs
(0x00457520, 80 bytes) are exact. SetBombs updates the GUI
from the global live run state rather than the receiver.
Both passed two scoped cold replays; the existing GUI lives
and bombs and game-mode owners also replayed. AddPower
(0x004573F0) has a 140/144-byte natural candidate, including
the full-power notice and power-level crossing calculation.

### Pause menu update dispatch

PauseController::UpdateMenu (0x00458E40) now has a natural member
implementation of the native substate switch. Its instruction
extent is 5615 bytes through RET; one alignment byte and the
19-entry outer and seven-entry inner jump tables yield a 5720-byte
comparison extent (end exclusive 0x0045A498). State 13 selects
the default return. The source covers initialization, selection,
confirmation, replay slot enumeration and saving, name entry,
score insertion, submenu dispatch and continue/resume/exit.
The two menu cursors, two ANM IDs, name length, 25 replay pointers,
player name and saved BGM fields use their native member offsets.
Four subsidiary-menu entry points and PlayerOptionController::Rebuild
remain declarations; the source does not establish runtime equivalence.

The first candidate was 5120 bytes. The corrected mode-11 metadata
order and native subsidiary-menu argument conventions give 5200.
Actual pause/cursor/resource/score/sound support gives 5652 bytes
and 4067 masked differences. The native formatting wrapper at
0x0041B310 calls the formatting adapter at 0x00404E40. Restoring
that actual wrapper rather than inlining CRT sprintf yields the
current actual composed 5636/5720-byte candidate with 3783 masked
differences. Both formatting owners remain non-exact. The native
eight-byte stack alignment and branch/register scheduling still
differ; no artificial stack padding or copied code was introduced.
The isolated text wrapper has 25/24 bytes and the CRT adapter
44/51 bytes. The latter is a compiler/library-related wrapper,
not a separately verified authored game function.

The header now uses actual AnmId members for the pause handles.
The existing eleven selected pause, cursor, replay, card shop,
ANM and resource setter owners all passed scoped regression.
An interrupted second regression batch was repeated separately.


### UpdateStripVertices (0x0047BEF0)

The target dispatches primitive modes 9, 13, 14, 24, and 25. The source now
uses one 12-byte union scratch area for the transformed center and 2D polar
coordinates, direct vertex stores, and the out-of-line Vec2::SetPolar helper.
The 2D modes write 28-byte screen vertices; the 3D modes write 24-byte strip
vertices. The current caller-context candidate is 2153 bytes versus the
2098-byte target (1934 masked differences and 36 link fields). The radii
helper boundary, 16 bytes of additional stack frame, and vertex-loop
scheduling remain unresolved. This is source reconstruction progress, not an
exactness claim; no assembly or padding is used.
### Vec2::SetPolar (0x0047D890)

The 32-byte target leaf writes radius*cos(angle) and radius*sin(angle) using
x87 FSINCOS. Its callers include UpdateStripVertices and RunScript. The
source declaration is kept out-of-line so those caller graphs retain the
native call boundary; the current separate sinf/cosf implementation is an
81-byte candidate and remains non-exact. No assembly or byte patch is used.
