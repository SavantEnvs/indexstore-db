// Fuzzes IndexStoreDB::CanonicalPathCache::getCanonicalPath(Path, WorkingDir)
// (Sources/IndexStoreDB_Support/Path.cpp). Input: Path, then NUL, then WorkingDir.
#include <IndexStoreDB_Support/Path.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

#include <IndexStoreDB_LLVMSupport/llvm_ADT_StringRef.h>
using namespace IndexStoreDB;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size) {
  const char *In = reinterpret_cast<const char *>(Data);
  const void *Nul = Size ? memchr(In, 0, Size) : nullptr;
  size_t PathLen = Nul ? static_cast<const char *>(Nul) - In : Size;
  StringRef Path(In, PathLen);
  StringRef WorkDir;
  if (Nul)
    WorkDir = StringRef(In + PathLen + 1, Size - PathLen - 1);

  // A fresh cache per input keeps each result dependent only on the input.
  CanonicalPathCache Cache;
  CanonicalFilePath First = Cache.getCanonicalPath(Path, WorkDir);
  // Second call exercises the cache-hit path.
  CanonicalFilePath Second = Cache.getCanonicalPath(Path, WorkDir);
  if (First != Second)
    abort();
  CanonicalFilePathRef Ref(First);
  (void)Ref.contains(CanonicalFilePathRef::getAsCanonicalPath(Path));
  return 0;
}
