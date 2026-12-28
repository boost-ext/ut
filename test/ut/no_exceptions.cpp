// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
#include <boost/ut.hpp>

int main() {
  using namespace boost::ut;

  int calls = 0;
  "runs without exceptions"_test = [&] { ++calls; };
  // An assertion inside a skipped test would never run.
  return calls == 1 ? 0 : 1;
}
