// Known-answer tests for the Support library, built with normal flags by build.sh and run by test.sh.
#include <IndexStoreDB_Support/Path.h>
#include <IndexStoreDB_Support/PatternMatching.h>
#include <cstdio>
#include <string>

using namespace IndexStoreDB;
static int Pass = 0, Fail = 0;
#define CHECK(c) do { if (c) ++Pass; else { ++Fail; fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); } } while (0)

int main() {
  // matchesPattern(Input, Pattern, AnchorStart, AnchorEnd, Subsequence, IgnoreCase)
  CHECK(matchesPattern("fooBar", "oB", false, false, false, false));
  CHECK(!matchesPattern("fooBar", "ob", false, false, false, false));
  CHECK(matchesPattern("fooBar", "ob", false, false, false, true));
  CHECK(matchesPattern("fooBar", "foo", true, false, false, false));
  CHECK(!matchesPattern("fooBar", "Bar", true, false, false, false));
  CHECK(matchesPattern("fooBar", "Bar", false, true, false, false));
  CHECK(matchesPattern("fooBar", "fooBar", true, true, false, false));
  CHECK(!matchesPattern("fooBar", "foo", true, true, false, false));
  CHECK(matchesPattern("fooBar", "fB", false, false, true, false));
  CHECK(!matchesPattern("fooBar", "Bf", false, false, true, false));
  CHECK(matchesPattern("fooBar", "FB", false, false, true, true));
  CHECK(!matchesPattern("fooBar", "oB", true, false, true, false));
  CHECK(!matchesPattern("", "a", false, false, true, false));

  CanonicalPathCache C;
  CHECK(C.getCanonicalPath("/tmp/../tmp/.").getPath() == "/tmp" || C.getCanonicalPath("/tmp/../tmp/.").getPath() == "/private/tmp");
  CHECK(C.getCanonicalPath("").empty());
  CHECK(C.getCanonicalPath("rel/path", "").empty());
  CHECK(C.getCanonicalPath("rel/path", "also/relative").empty());
  CHECK(C.getCanonicalPath("tmp", "/").getPath() == "/tmp");
  // Non-existent path falls back to the absolute path unchanged.
  CHECK(C.getCanonicalPath("/no/such/dir/x").getPath() == "/no/such/dir/x");
  CHECK(C.getCanonicalPath("/no/such/dir/x").getPath() == "/no/such/dir/x");

  printf("selftest: %d passed, %d failed\n", Pass, Fail);
  return Fail ? 1 : 0;
}
