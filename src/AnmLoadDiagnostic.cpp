namespace th18 {

// The shipped executable disables this trace channel. The native entry
// at 0x00489590 returns immediately; ordinary C++ expresses that behavior.
void AnmLoadDiagnostic(const char*, ...)
{
}

} // namespace th18
