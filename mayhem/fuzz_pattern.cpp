// Fuzzes IndexStoreDB::matchesPattern (Sources/IndexStoreDB_Support/PatternMatching.cpp).
// Input: 1 flag byte (4 bits), Input, NUL, Pattern.
#include <IndexStoreDB_Support/PatternMatching.h>
#include <cstdint>
#include <cstring>

#include <IndexStoreDB_LLVMSupport/llvm_ADT_StringRef.h>
using namespace IndexStoreDB;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size) {
  if (Size < 1)
    return -1;
  uint8_t F = Data[0];
  const char *In = reinterpret_cast<const char *>(Data + 1);
  size_t N = Size - 1;
  const void *Nul = N ? memchr(In, 0, N) : nullptr;
  size_t InLen = Nul ? static_cast<const char *>(Nul) - In : N;
  StringRef Input(In, InLen);
  StringRef Pattern = Nul ? StringRef(In + InLen + 1, N - InLen - 1) : StringRef();
  matchesPattern(Input, Pattern, F & 1, F & 2, F & 4, F & 8);
  return 0;
}
