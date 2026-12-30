//
// Copyright (c) 2019-2021 Kris Jusiak (kris at jusiak dot net)
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
#if defined(BOOST_UT_CXX_MODULES)
#define BOOST_UT_EXPORT export
#else
#pragma once
#define BOOST_UT_EXPORT
#endif

#if !defined(BOOST_UT_CXX_MODULES)
#include <version>
#endif

#if defined(_MSC_VER)
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#endif
// Before libc++ 17 had experimental support for format and it required a
// special build flag. Currently libc++ has not implemented all C++20 chrono
// improvements. Therefore doesn't define __cpp_lib_format, instead query the
// library version to detect the support status.
//
// MSVC STL and libstdc++ provide __cpp_lib_format.
#if defined(__cpp_lib_format) or \
    (defined(_LIBCPP_VERSION) and _LIBCPP_VERSION >= 170000)
#define BOOST_UT_HAS_FORMAT
#endif

#if not defined(__cpp_rvalue_references)
#error "[Boost::ext].UT requires support for rvalue references";
#elif not defined(__cpp_decltype)
#error "[Boost::ext].UT requires support for decltype";
#elif not defined(__cpp_return_type_deduction)
#error "[Boost::ext].UT requires support for return type deduction";
#elif not defined(__cpp_deduction_guides)
#error "[Boost::ext].UT requires support for return deduction guides";
#elif not defined(__cpp_generic_lambdas)
#error "[Boost::ext].UT requires support for generic lambdas";
#elif not defined(__cpp_constexpr)
#error "[Boost::ext].UT requires support for constexpr";
#elif not defined(__cpp_alias_templates)
#error "[Boost::ext].UT requires support for alias templates";
#elif not defined(__cpp_variadic_templates)
#error "[Boost::ext].UT requires support for variadic templates";
#elif not defined(__cpp_fold_expressions)
#error "[Boost::ext].UT requires support for return fold expressions";
#elif not defined(__cpp_static_assert)
#error "[Boost::ext].UT requires support for static assert";
#else
#define BOOST_UT_VERSION 2'3'1

#if defined(__has_builtin) and defined(__GNUC__) and (__GNUC__ < 10) and \
    not defined(__clang__)
#undef __has_builtin
#endif

#if not defined(__has_builtin)
#if defined(__GNUC__) and (__GNUC__ >= 9)
#define __has___builtin_FILE 1
#define __has___builtin_LINE 1
#endif
#define __has_builtin(...) __has_##__VA_ARGS__
#endif

#if !defined(BOOST_UT_CXX_MODULES)
#include <algorithm>
#include <array>
#include <chrono>
#include <concepts>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>
#if __has_include(<unistd.h>) and __has_include(<sys/wait.h>)
#include <sys/wait.h>
#include <unistd.h>
#endif
#if defined(__cpp_exceptions)
#include <exception>
#endif

#if __has_include(<format>)
#include <format>
#endif
#if __has_include(<source_location>)
#include <source_location>
#endif
#endif  // cxx modules

struct unique_name_for_auto_detect_prefix_and_suffix_length_0123456789_struct_ {
};

BOOST_UT_EXPORT
namespace boost::inline ext::ut::inline v2_3_1 {
namespace utility {
template <class>
class function;
template <class R, class... TArgs>
class function<R(TArgs...)> {
 public:
  constexpr function() = default;
  template <class T>
  constexpr /*explicit(false)*/ function(T data)
      : invoke_{invoke_impl<T>},
        destroy_{destroy_impl<T>},
        data_{new T{static_cast<T&&>(data)}} {}
  constexpr function(function&& other) noexcept
      : invoke_{static_cast<decltype(other.invoke_)&&>(other.invoke_)},
        destroy_{static_cast<decltype(other.destroy_)&&>(other.destroy_)},
        data_{static_cast<decltype(other.data_)&&>(other.data_)} {
    other.data_ = {};
  }
  constexpr function(const function&) = delete;
  ~function() { destroy_(data_); }

  constexpr function& operator=(const function&) = delete;
  constexpr function& operator=(function&&) = delete;
  [[nodiscard]] constexpr auto operator()(TArgs... args) -> R {
    return invoke_(data_, args...);
  }
  [[nodiscard]] constexpr auto operator()(TArgs... args) const -> R {
    return invoke_(data_, args...);
  }

 private:
  template <class T>
  [[nodiscard]] static auto invoke_impl(void* data, TArgs... args) -> R {
    return (*static_cast<T*>(data))(args...);
  }

  template <class T>
  static auto destroy_impl(void* data) -> void {
    delete static_cast<T*>(data);
  }

  R (*invoke_)(void*, TArgs...){};
  void (*destroy_)(void*){};
  void* data_{};
};

[[nodiscard]] inline auto is_match(std::string_view input,
                                   std::string_view pattern) -> bool {
  if (std::empty(pattern)) {
    return std::empty(input);
  }

  if (std::empty(input)) {
    return pattern[0] == '*' ? is_match(input, pattern.substr(1)) : false;
  }

  if (pattern[0] != '?' and pattern[0] != '*' and pattern[0] != input[0]) {
    return false;
  }

  if (pattern[0] == '*') {
    for (decltype(std::size(input)) i = 0u; i <= std::size(input); ++i) {
      if (is_match(input.substr(i), pattern.substr(1))) {
        return true;
      }
    }
    return false;
  }

  return is_match(input.substr(1), pattern.substr(1));
}

template <class TPattern, class TStr>
[[nodiscard]] constexpr auto match(const TPattern& pattern, const TStr& str)
    -> std::vector<TStr> {
  std::vector<TStr> groups{};
  auto pi = 0u;
  auto si = 0u;

  const auto matcher = [&](char b, char e, char c = 0) {
    const auto match = si;
    while (str[si] and str[si] != b and str[si] != c) {
      ++si;
    }
    groups.emplace_back(str.substr(match, si - match));
    while (pattern[pi] and pattern[pi] != e) {
      ++pi;
    }
    pi++;
  };

  while (pi < std::size(pattern) && si < std::size(str)) {
    if ((pattern[pi] == '\'' or pattern[pi] == '"') and
        str[si] == pattern[pi] and pattern[pi + 1] == '{') {
      ++si;
      matcher(pattern[pi], '}');
    } else if (pattern[pi] == '{') {
      matcher(' ', '}', ',');
    } else if (pattern[pi] != str[si]) {
      return {};
    }
    ++pi;
    ++si;
  }

  if (si < str.size() or pi < std::size(pattern)) {
    return {};
  }

  return groups;
}

template <class T = std::string_view, class TDelim>
[[nodiscard]] inline auto split(T input, TDelim delim) -> std::vector<T> {
  std::vector<T> output{};
  std::size_t first{};
  while (first < std::size(input)) {
    const auto second = input.find_first_of(delim, first);
    if (first != second) {
      output.emplace_back(input.substr(first, second - first));
    }
    if (second == T::npos) {
      break;
    }
    first = second + 1;
  }
  return output;
}
constexpr auto regex_match(const char* str, const char* pattern) -> bool {
  if (*pattern == '\0' && *str == '\0') {
    return true;
  }
  if (*pattern == '\0' && *str != '\0') {
    return false;
  }
  if (*str == '\0' && *pattern != '\0') {
    return false;
  }
  if (*pattern == '.') {
    return regex_match(str + 1, pattern + 1);
  }
  if (*pattern == *str) {
    return regex_match(str + 1, pattern + 1);
  }
  return false;
}
}  // namespace utility

namespace reflection {
#if defined(__cpp_lib_source_location) && !defined(_LIBCPP_APPLE_CLANG_VER)
using source_location = std::source_location;
#else
class source_location {
 public:
  [[nodiscard]] static constexpr auto current(
#if (__has_builtin(__builtin_FILE) and __has_builtin(__builtin_LINE))
      const char* file = __builtin_FILE(), int line = __builtin_LINE()
#else
      const char* file = "unknown", int line = {}
#endif
          ) noexcept {
    source_location sl{};
    sl.file_ = file;
    sl.line_ = line;
    return sl;
  }
  [[nodiscard]] constexpr auto file_name() const noexcept { return file_; }
  [[nodiscard]] constexpr auto line() const noexcept { return line_; }

 private:
  const char* file_{"unknown"};
  int line_{};
};
#endif
namespace detail {
template <typename TargetType>
[[nodiscard]] constexpr auto get_template_function_name_use_type()
    -> std::string_view {
// for over compiler need over macros
#if defined(_MSC_VER) && !defined(__clang__)
  return {&__FUNCSIG__[0], sizeof(__FUNCSIG__)};
#else
  return {&__PRETTY_FUNCTION__[0], sizeof(__PRETTY_FUNCTION__)};
#endif
}

// decay allows you to highlight a cleaner name
template <typename TargetType>
[[nodiscard]] constexpr auto get_template_function_name_use_decay_type()
    -> std::string_view {
  return get_template_function_name_use_type<std::decay_t<TargetType>>();
}

inline constexpr const std::string_view raw_type_name =
    get_template_function_name_use_decay_type<
        unique_name_for_auto_detect_prefix_and_suffix_length_0123456789_struct_>();

inline constexpr const std::size_t raw_length = raw_type_name.length();
inline constexpr const std::string_view need_name =
#if defined(_MSC_VER) and not defined(__clang__)
    "struct "
    "unique_name_for_auto_detect_prefix_and_suffix_length_0123456789_struct_";
#else
    "unique_name_for_auto_detect_prefix_and_suffix_length_0123456789_struct_";
#endif
inline constexpr const std::size_t need_length = need_name.length();
static_assert(need_length <= raw_length,
              "Auto find prefix and suffix length broken error 1");
inline constexpr const std::size_t prefix_length =
    raw_type_name.find(need_name);
static_assert(prefix_length != std::string_view::npos,
              "Auto find prefix and suffix length broken error 2");
static_assert(prefix_length <= raw_length,
              "Auto find prefix and suffix length broken error 3");
inline constexpr const std::size_t tail_length = raw_length - prefix_length;
static_assert(need_length <= tail_length,
              "Auto find prefix and suffix length broken error 4");
inline constexpr const std::size_t suffix_length = tail_length - need_length;

}  // namespace detail

template <typename TargetType>
[[nodiscard]] constexpr auto type_name() -> std::string_view {
  const std::string_view raw_type_name =
      detail::get_template_function_name_use_type<TargetType>();
  const std::size_t end = raw_type_name.length() - detail::suffix_length;
  const std::size_t len = end - detail::prefix_length;
  std::string_view result = raw_type_name.substr(detail::prefix_length, len);
  return result;
}

// decay allows you to highlight a cleaner name
template <typename TargetType>
[[nodiscard]] constexpr auto decay_type_name() -> std::string_view {
  const std::string_view raw_type_name =
      detail::get_template_function_name_use_decay_type<TargetType>();
  const std::size_t end = raw_type_name.length() - detail::suffix_length;
  const std::size_t len = end - detail::prefix_length;
  std::string_view result = raw_type_name.substr(detail::prefix_length, len);
  return result;
}
}  // namespace reflection

namespace math {
template <class T>
[[nodiscard]] constexpr auto abs(const T t) -> T {
  return t < T{} ? -t : t;
}

template <class T, class U>
[[nodiscard]] constexpr auto abs_diff(const T t, const U u)
    -> decltype(t < u ? u - t : t - u) {
  return t < u ? u - t : t - u;
}

template <class T>
[[nodiscard]] constexpr auto min_value(const T& lhs, const T& rhs) -> const T& {
  return (rhs < lhs) ? rhs : lhs;
}

template <class T, class TExp>
[[nodiscard]] constexpr auto pow(const T base, const TExp exp) -> T {
  return exp ? T(base * pow(base, exp - TExp(1))) : T(1);
}

template <class T, char... Cs>
[[nodiscard]] constexpr auto num() -> T {
  constexpr const std::array cs{Cs...};
  T result{};
  if constexpr (cs.size() > 2u and cs[0] == '0' and
                (cs[1] == 'x' or cs[1] == 'X')) {
    // The compiler only accepts hex digits, digit separators and, for floating
    // point literals, '.', 'p' and signs after the prefix.
    static_assert(((Cs != '.' and Cs != 'p' and Cs != 'P') and ...),
                  "hexadecimal floating point literals are not supported");
    for (auto i = 2u; i < cs.size(); ++i) {
      const char c = cs[i];
      if (c >= '0' and c <= '9') {
        result = result * T(16) + T(c - '0');
      } else if (c >= 'a' and c <= 'f') {
        result = result * T(16) + T(c - 'a' + 10);
      } else if (c >= 'A' and c <= 'F') {
        result = result * T(16) + T(c - 'A' + 10);
      }
    }
  } else {
    static_assert(
        ((Cs == '.' or Cs == '\'' or (Cs >= '0' and Cs <= '9')) and ...));
    for (const char c : cs) {
      if (c == '.') {
        break;
      }
      if (c >= '0' and c <= '9') {
        result = result * T(10) + T(c - '0');
      }
    }
  }
  return result;
}

template <class T, char... Cs>
[[nodiscard]] constexpr auto den() -> T {
  constexpr const std::array cs{Cs...};
  T result{};
  auto i = 0u;
  while (cs[i++] != '.') {
  }

  for (auto j = i; j < sizeof...(Cs); ++j) {
    result += pow(T(10), sizeof...(Cs) - j) * T(cs[j] - '0');
  }
  return result;
}

template <class T, char... Cs>
[[nodiscard]] constexpr auto den_size() -> T {
  constexpr const std::array cs{Cs...};
  T i{};
  while (cs[i++] != '.') {
  }

  return T(sizeof...(Cs)) - i + T(1);
}

template <class T, class TValue>
[[nodiscard]] constexpr auto den_size(TValue value) -> T {
  constexpr auto precision = TValue(1e-7);
  T result{};
  TValue tmp{};
  do {
    value *= 10;
    ++result;
    // Converting a value that does not fit in T is undefined (and in practice
    // never yields a zero remainder, so the loop would not terminate). Values
    // this large have no fractional digits left anyway.
    if (not(value < TValue(std::numeric_limits<T>::max() / 2 + 1))) {
      break;
    }
    tmp = value - T(value);
  } while (tmp > precision);

  return result;
}

}  // namespace math

namespace type_traits {
template <class...>
struct list {};

template <class T, class...>
struct identity {
  using type = T;
};

template <class T>
struct function_traits : function_traits<decltype(&T::operator())> {};

template <class R, class... TArgs>
struct function_traits<R (*)(TArgs...)> {
  using result_type = R;
  using args = list<TArgs...>;
};

template <class R, class... TArgs>
struct function_traits<R(TArgs...)> {
  using result_type = R;
  using args = list<TArgs...>;
};

template <class R, class T, class... TArgs>
struct function_traits<R (T::*)(TArgs...)> {
  using result_type = R;
  using args = list<TArgs...>;
};

template <class R, class T, class... TArgs>
struct function_traits<R (T::*)(TArgs...) const> {
  using result_type = R;
  using args = list<TArgs...>;
};

template <class T, class = void>
struct has_static_member_object_value : std::false_type {};

template <class T>
struct has_static_member_object_value<
    T, std::void_t<decltype(std::declval<T>().value)>>
    : std::bool_constant<!std::is_member_pointer_v<decltype(&T::value)> &&
                         !std::is_function_v<decltype(T::value)>> {};

template <class T>
inline constexpr bool has_static_member_object_value_v =
    has_static_member_object_value<T>::value;

template <class T, class = void>
struct has_static_member_object_epsilon : std::false_type {};

template <class T>
struct has_static_member_object_epsilon<
    T, std::void_t<decltype(std::declval<T>().epsilon)>>
    : std::bool_constant<!std::is_member_pointer_v<decltype(&T::epsilon)> &&
                         !std::is_function_v<decltype(T::epsilon)>> {};

template <class T>
inline constexpr bool has_static_member_object_epsilon_v =
    has_static_member_object_epsilon<T>::value;

}  // namespace type_traits

namespace concepts {

// std::convertible_to also requires implicit conversion to work
// See https://stackoverflow.com/a/76547623
template <class From, class To>
concept explicitly_convertible_to =
    requires { static_cast<To>(std::declval<From>()); };

template <class T>
concept ostreamable = requires(std::ostringstream& os, T t) { os << t; };

}  // namespace concepts

template <typename CharT, std::size_t SIZE>
struct fixed_string {
  constexpr static std::size_t N = SIZE;
  CharT _data[N + 1] = {};

  constexpr explicit(false) fixed_string(const CharT (&str)[N + 1]) noexcept {
    if constexpr (N != 0) {
      for (std::size_t i = 0; i < N; ++i) {
        _data[i] = str[i];
      }
    }
  }

  [[nodiscard]] constexpr std::size_t size() const noexcept { return N; }
  [[nodiscard]] constexpr bool empty() const noexcept { return N == 0; }
  [[nodiscard]] constexpr explicit operator std::string_view() const noexcept {
    return {_data, N};
  }
  [[nodiscard]] explicit operator std::string() const noexcept {
    return {_data, N};
  }
  [[nodiscard]] operator const char*() const noexcept { return _data; }
  [[nodiscard]] constexpr bool operator==(
      const fixed_string& other) const noexcept {
    return std::string_view{_data, N} == std::string_view(other);
  }

  template <std::size_t N2>
  [[nodiscard]] friend constexpr bool operator==(
      const fixed_string&, const fixed_string<CharT, N2>&) {
    return false;
  }
};

template <typename CharT, std::size_t N>
fixed_string(const CharT (&str)[N]) -> fixed_string<CharT, N - 1>;

struct none {};

namespace events {
struct run_begin {
  int argc{};
  const char** argv{};
};
struct test_begin {
  std::string_view type{};
  std::string_view name{};
  reflection::source_location location{};
};
struct suite_begin {
  std::string_view type{};
  std::string_view name{};
  reflection::source_location location{};
};
struct suite_end {
  std::string_view type{};
  std::string_view name{};
  reflection::source_location location{};
};
template <class Test, class TArg = none>
struct test {
  std::string_view type{};
  std::string name{};  /// might be dynamic
  std::vector<std::string_view> tag{};
  reflection::source_location location{};
  TArg arg{};
  Test run{};

  constexpr auto operator()() { run_impl(static_cast<Test&&>(run), arg); }
  constexpr auto operator()() const { run_impl(static_cast<Test&&>(run), arg); }

 private:
  static constexpr auto run_impl(Test test, const none&) { test(); }

  template <class T>
  static constexpr auto run_impl(T test, const TArg& arg)
      -> decltype(test(arg), void()) {
    test(arg);
  }

  template <class T>
  static constexpr auto run_impl(T test, const TArg&)
      -> decltype(test.template operator()<TArg>(), void()) {
    test.template operator()<TArg>();
  }
};
template <class Test, class TArg>
test(std::string_view, std::string_view, std::string_view,
     reflection::source_location, TArg, Test) -> test<Test, TArg>;
template <class TSuite>
struct suite {
  TSuite run{};
  std::string_view name{};
  constexpr auto operator()() { run(); }
  constexpr auto operator()() const { run(); }
};
template <class TSuite>
suite(TSuite) -> suite<TSuite>;
struct test_run {
  std::string_view type{};
  std::string_view name{};
};
struct test_finish {
  std::string_view type{};
  std::string_view name{};
};
template <class TArg = none>
struct skip {
  std::string_view type{};
  std::string_view name{};
  TArg arg{};
};
template <class TArg>
skip(std::string_view, std::string_view, TArg) -> skip<TArg>;
struct test_skip {
  std::string_view type{};
  std::string_view name{};
};
template <class TExpr>
struct assertion {
  TExpr expr{};
  reflection::source_location location{};
};
template <class TExpr>
assertion(TExpr, reflection::source_location) -> assertion<TExpr>;
template <class TExpr>
struct assertion_pass {
  TExpr expr{};
  reflection::source_location location{};
};
template <class TExpr>
assertion_pass(TExpr) -> assertion_pass<TExpr>;
template <class TExpr>
struct assertion_fail {
  TExpr expr{};
  reflection::source_location location{};
};
template <class TExpr>
assertion_fail(TExpr) -> assertion_fail<TExpr>;
struct test_end {
  std::string_view type{};
  std::string_view name{};
};
template <class TMsg>
struct log {
  TMsg msg{};
};
template <class TMsg = std::string_view>
log(TMsg) -> log<TMsg>;
struct fatal_assertion : std::exception {};
struct exception {
  const char* msg{};
  [[nodiscard]] auto what() const -> const char* { return msg; }
};
struct summary {};
}  // namespace events

namespace detail {
struct op {};

template <class>
struct fatal_;

struct fatal {
  template <class T>
  [[nodiscard]] auto operator()(
      const T& t, const reflection::source_location& sl =
                      reflection::source_location::current()) const {
    return detail::fatal_{t, sl};
  }
};
struct cfg {
  using value_ref = std::variant<std::monostate, std::reference_wrapper<bool>,
                                 std::reference_wrapper<std::size_t>,
                                 std::reference_wrapper<std::string>>;
  using option = std::tuple<std::string, std::string, value_ref, std::string>;
  static inline reflection::source_location location{};
  static inline bool wip{};

#if defined(_MSC_VER)
  static inline int largc = __argc;
  static inline const char** largv = const_cast<const char**>(__argv);
#else
  static inline int largc = 0;
  static inline const char** largv = nullptr;
#endif

  static inline std::string executable_name = "unknown executable";
  static inline std::string query_pattern;           // <- done
  static inline bool invert_query_pattern = false;   // <- done
  static inline std::string query_regex_pattern;     // <- done
  static inline bool show_help = false;              // <- done
  static inline bool show_tests = false;             // <- done
  static inline bool list_tags = false;              // <- done
  static inline bool show_successful_tests = false;  // <- done
  static inline std::string output_filename;
  static inline std::string use_reporter = "console";  // <- done
  static inline std::string suite_name;
  static inline bool abort_early = false;  // <- done
  static inline std::size_t abort_after_n_failures =
      std::numeric_limits<std::size_t>::max();  // <- done
  static inline bool show_duration = false;     // <- done
  static inline std::size_t show_min_duration = 0;
  static inline std::string input_filename;
  static inline std::string feature_filename;  // <- done
  static inline bool show_test_names = false;  // <- done
  static inline bool show_reporters = false;   // <- done
  static inline std::string sort_order = "decl";
  static inline std::size_t rnd_seed = 0;        // 0: use time
  static inline std::string use_colour = "yes";  // <- done
  static inline bool show_lib_identity = false;  // <- done
  static inline std::string wait_for_keypress = "never";

  static inline const std::vector<option> options = {
      // clang-format off
  // <short long option name>, <option arg>, <ref to cfg>, <description>
  {"-? -h --help", "", std::ref(show_help), "display usage information"},
  {"-l --list-tests", "", std::ref(show_tests), "list all/matching test cases"},
  {"-t, --list-tags", "", std::ref(list_tags), "list all/matching tags"},
  {"-s, --success", "", std::ref(show_successful_tests), "include successful tests in output"},
  {"-o, --out", "<filename>", std::ref(output_filename), "output filename"},
  {"-r, --reporter", "<name>", std::ref(use_reporter), "reporter to use (defaults to console)"},
  {"-n, --name", "<name>", std::ref(suite_name), "suite name"},
  {"-a, --abort", "", std::ref(abort_early), "abort at first failure"},
  {"-x, --abortx", "<no. failures>", std::ref(abort_after_n_failures), "abort after x failures"},
  {"-d, --durations", "", std::ref(show_duration), "show test durations"},
  {"-D, --min-duration", "<seconds>", std::ref(show_min_duration), "show test durations for [...]"},
  {"-f, --input-file", "<filename>", std::ref(input_filename), "load test names to run from a file"},
  {"--list-test-names-only", "", std::ref(show_test_names), "list all/matching test cases names only"},
  {"--list-reporters", "", std::ref(show_reporters), "list all reporters"},
  {"--order <decl|lex|rand>", "", std::ref(sort_order), "test case order (defaults to decl)"},
  {"--rng-seed", "<'time'|number>", std::ref(rnd_seed), "set a specific seed for random numbers"},
  {"--use-colour", "<yes|no>", std::ref(use_colour), "should output be colourised"},
  {"--libidentify", "", std::ref(show_lib_identity), "report name and version according to libidentify standard"},
  {"--wait-for-keypress", "<never|start|exit|both>", std::ref(wait_for_keypress), "waits for a keypress before exiting"},
  {"--feature", "<filename>", std::ref(feature_filename), "gherkin feature file, see bdd::gherkin::feature_file()"}
      // clang-format on
  };

  static std::optional<cfg::option> find_arg(std::string_view arg) {
    for (const auto& option : cfg::options) {
      if (std::get<0>(option).find(arg) != std::string::npos) {
        return option;
      }
    }
    return std::nullopt;
  }

  static void print_usage() {
    std::size_t opt_width = 30;
    std::cout << cfg::executable_name
              << " [<test name|pattern|tags> ... ] options\n\nwith options:\n";
    for (const auto& [cmd, arg, val, description] : cfg::options) {
      std::string s = cmd;
      s.append(" ");
      s.append(arg);
      // pad fixed column width
      const auto pad_by = (s.size() <= opt_width) ? opt_width - s.size() : 0;
      s.insert(s.end(), pad_by, ' ');
      std::cout << "  " << s << description << std::endl;
    }
  }

  static void print_identity() {
    // according to: https://github.com/janwilmans/LibIdentify
    std::cout << "description:    A UT / μt test executable\n";
    std::cout << "category:       testframework\n";
    std::cout << "framework:      UT: C++20 μ(micro)/Unit Testing Framework\n";
    std::cout << "version:        " << BOOST_UT_VERSION << std::endl;
  }

  static void parse_arg_with_fallback(int argc, const char* argv[]) {
    //int before call main
    if (argc > 0 && argv != nullptr) {
      cfg::largc = argc;
      cfg::largv = argv;
    } else {
      cfg::largc = 0;
      cfg::largv = nullptr;
    }
    parse(cfg::largc, cfg::largv);
  }

  static void parse(int argc, const char* argv[]) {
    const std::size_t n_args = argc > 0 ? static_cast<std::size_t>(argc) : 0U;
    if (n_args > 0 && argv != nullptr) {
      executable_name = argv[0];
    }
    query_pattern = "";
    bool found_first_option = false;
    for (auto i = 1U; i < n_args && argv != nullptr; i++) {
      std::string cmd(argv[i]);
      auto cmd_option = find_arg(cmd);
      if (!cmd_option.has_value()) {
        if (found_first_option) {
          std::cerr << "unknown option: '" << cmd << "' run:" << std::endl;
          std::cerr << "'" << executable_name << " --help'" << std::endl;
          std::cerr << "for additional help" << std::endl;
          std::exit(-1);
        } else {
          if (i > 1U) {
            query_pattern.append(" ");
          }
          query_pattern.append(cmd);
        }
        continue;
      }
      found_first_option = true;
      auto var = std::get<value_ref>(*cmd_option);
      const bool has_option_arg = !std::get<1>(*cmd_option).empty();
      if (!has_option_arg &&
          std::holds_alternative<std::reference_wrapper<bool>>(var)) {
        std::get<std::reference_wrapper<bool>>(var).get() = true;
        continue;
      }
      if ((i + 1) >= n_args) {
        std::cerr << "missing argument for option " << argv[i] << std::endl;
        std::exit(-1);
      }
      i += 1;  // skip to next argv for parsing
      if (std::holds_alternative<std::reference_wrapper<std::size_t>>(var)) {
        // parse size argument
        std::size_t last;
        std::string argument(argv[i]);
        auto val = static_cast<std::size_t>(std::stoull(argument, &last));
        if (last != argument.length()) {
          std::cerr << "cannot parse option of " << argv[i - 1] << " "
                    << argv[i] << std::endl;
          std::exit(-1);
        }
        std::get<std::reference_wrapper<std::size_t>>(var).get() = val;
      }
      if (std::holds_alternative<std::reference_wrapper<std::string>>(var)) {
        // parse string argument
        std::get<std::reference_wrapper<std::string>>(var).get() = argv[i];
        continue;
      }
    }

    if (show_help) {
      print_usage();
      std::exit(0);
    }

    if (show_lib_identity) {
      print_identity();
      std::exit(0);
    }

    if (!query_pattern.empty()) {  // simple glob-like search
      query_regex_pattern = "";
      for (const char c : query_pattern) {
        if (c == '!') {
          invert_query_pattern = true;
        } else if (c == '*') {
          query_regex_pattern += ".*";
        } else if (c == '?') {
          query_regex_pattern += '.';
        } else if (c == '.') {
          query_regex_pattern += "\\.";
        } else if (c == '\\') {
          query_regex_pattern += "\\\\";
        } else {
          query_regex_pattern += c;
        }
      }
    }
  }
};

template <class T>
[[nodiscard]] constexpr auto get_impl(const T& t, int) -> decltype(t.get()) {
  return t.get();
}
template <class T>
[[nodiscard]] constexpr auto get_impl(const T& t, ...) -> decltype(auto) {
  return t;
}
template <class T>
[[nodiscard]] constexpr auto get(const T& t) {
  return get_impl(t, 0);
}

template <class T>
[[nodiscard]] constexpr auto printable_value(const T& t) {
  if constexpr (std::is_same_v<T, char32_t>) {
    // C++20 deletes char32_t insertion into narrow streams.
    return static_cast<std::uint_least32_t>(t);
  } else {
    return detail::get(t);
  }
}

template <class T>
struct type_ : op {
  template <class TOther>
  // NOLINTNEXTLINE(readability-const-return-type)
  [[nodiscard]] constexpr auto operator()(const TOther&) const
      -> const type_<TOther> {
    return {};
  }
  [[nodiscard]] constexpr auto operator==(type_<T>) -> bool { return true; }
  template <class TOther>
  [[nodiscard]] constexpr auto operator==(type_<TOther>) -> bool {
    return false;
  }
  template <class TOther>
  [[nodiscard]] constexpr auto operator==(const TOther&) -> bool {
    return std::is_same_v<TOther, T>;
  }
  [[nodiscard]] constexpr auto operator!=(type_<T>) -> bool { return false; }
  template <class TOther>
  [[nodiscard]] constexpr auto operator!=(type_<TOther>) -> bool {
    return true;
  }
  template <class TOther>
  [[nodiscard]] constexpr auto operator!=(const TOther&) -> bool {
    return not std::is_same_v<TOther, T>;
  }
};

template <class T, class = int>
struct value : op {
  using value_type = T;

  constexpr /*explicit(false)*/ value(const T& _value) : value_{_value} {}
  [[nodiscard]] constexpr explicit operator T() const { return value_; }
  [[nodiscard]] constexpr decltype(auto) get() const { return value_; }

  T value_{};
};

template <std::floating_point T>
struct value<T> : op {
  using value_type = T;
  static inline auto epsilon = T{};

  constexpr value(const T& _value, const T precision) : value_{_value} {
    epsilon = precision;
  }

  constexpr /*explicit(false)*/ value(const T& val)
      : value{val, T(1) / math::pow(T(10),
                                    math::den_size<unsigned long long>(val))} {}
  [[nodiscard]] constexpr explicit operator T() const { return value_; }
  [[nodiscard]] constexpr decltype(auto) get() const { return value_; }

  T value_{};
};

template <class T>
class value_location : public detail::value<T> {
 public:
  constexpr /*explicit(false)*/ value_location(
      const T& t, const reflection::source_location& sl =
                      reflection::source_location::current())
      : detail::value<T>{t} {
    cfg::location = sl;
  }

  constexpr value_location(const T& t, const T precision,
                           const reflection::source_location& sl =
                               reflection::source_location::current())
      : detail::value<T>{t, precision} {
    cfg::location = sl;
  }
};

template <auto N>
struct integral_constant : op {
  using value_type = decltype(N);
  static constexpr auto value = N;

  [[nodiscard]] constexpr auto operator-() const {
    return integral_constant<-N>{};
  }
  [[nodiscard]] constexpr explicit operator value_type() const { return N; }
  [[nodiscard]] constexpr auto get() const { return N; }
};

template <class T, auto N, auto D, auto Size, auto P = 1>
struct floating_point_constant : op {
  using value_type = T;

  static constexpr auto epsilon = T(1) / math::pow(T(10), Size - 1);
  static constexpr auto value = T(P) * (T(N) + (T(D) / math::pow(T(10), Size)));

  [[nodiscard]] constexpr auto operator-() const {
    return floating_point_constant<T, N, D, Size, -1>{};
  }
  [[nodiscard]] constexpr explicit operator value_type() const { return value; }
  [[nodiscard]] constexpr auto get() const { return value; }
};

template <class TOther, class T>
[[nodiscard]] constexpr const T& comparison_arg(const T& arg) {
  return arg;
}

// Keep a copy for diagnostics without reading past the end of the array.
template <class TOther, std::size_t N>
  requires std::same_as<TOther, std::string> ||
           std::same_as<TOther, std::string_view>
[[nodiscard]] constexpr auto comparison_arg(const char (&arg)[N]) {
  return std::string(arg, std::find(arg, arg + N, '\0'));
}

template <class TLhs, class TRhs>
struct eq_ : op {
  constexpr eq_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs}, rhs_{rhs}, value_{[&] {
          using std::operator==;
          using std::operator<;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs>) {
            return lhs.value == rhs.value;
          } else if constexpr (type_traits::has_static_member_object_epsilon_v<
                                   TLhs> and
                               type_traits::has_static_member_object_epsilon_v<
                                   TRhs>) {
            return math::abs(get(lhs) - get(rhs)) <
                   math::min_value(TLhs::epsilon, TRhs::epsilon);
          } else if constexpr (type_traits::has_static_member_object_epsilon_v<
                                   TLhs>) {
            return math::abs(get(lhs) - get(rhs)) < TLhs::epsilon;
          } else if constexpr (type_traits::has_static_member_object_epsilon_v<
                                   TRhs>) {
            return math::abs(get(lhs) - get(rhs)) < TRhs::epsilon;
          } else {
            return get(lhs) == get(rhs);
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs, class TEpsilon>
struct approx_ : op {
  constexpr approx_(const TLhs& lhs = {}, const TRhs& rhs = {},
                    const TEpsilon& epsilon = {})
      : lhs_{lhs}, rhs_{rhs}, epsilon_{epsilon}, value_{[&] {
          using std::operator<;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs> and
                        type_traits::has_static_member_object_value_v<
                            TEpsilon>) {
            return math::abs_diff(TLhs::value, TRhs::value) < TEpsilon::value;
          } else {
            return math::abs_diff(get(lhs), get(rhs)) < get(epsilon);
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }
  [[nodiscard]] constexpr auto epsilon() const { return get(epsilon_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const TEpsilon epsilon_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct neq_ : op {
  constexpr neq_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs}, rhs_{rhs}, value_{[&] {
          using std::operator==;
          using std::operator!=;
          using std::operator>;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs>) {
            return lhs.value != rhs.value;
          } else if constexpr (type_traits::has_static_member_object_epsilon_v<
                                   TLhs> and
                               type_traits::has_static_member_object_epsilon_v<
                                   TRhs>) {
            return math::abs(get(lhs_) - get(rhs_)) >
                   math::min_value(TLhs::epsilon, TRhs::epsilon);
          } else if constexpr (type_traits::has_static_member_object_epsilon_v<
                                   TLhs>) {
            return math::abs(get(lhs_) - get(rhs_)) > TLhs::epsilon;
          } else if constexpr (type_traits::has_static_member_object_epsilon_v<
                                   TRhs>) {
            return math::abs(get(lhs_) - get(rhs_)) > TRhs::epsilon;
          } else {
            return get(lhs_) != get(rhs_);
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct gt_ : op {
  constexpr gt_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs}, rhs_{rhs}, value_{[&] {
          using std::operator>;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs>) {
            return lhs.value > rhs.value;
          } else {
            return get(lhs_) > get(rhs_);
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct ge_ : op {
  constexpr ge_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs}, rhs_{rhs}, value_{[&] {
          using std::operator>=;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs>) {
            return lhs.value >= rhs.value;
          } else {
            return get(lhs_) >= get(rhs_);
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct lt_ : op {
  constexpr lt_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs}, rhs_{rhs}, value_{[&] {
          using std::operator<;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs>) {
#if defined(_MSC_VER) && !defined(__clang__)
            // Keep the MSVC workaround for qualified static member access.
            // Parentheses keep '<' from starting a template argument list.
            return (lhs.value) < (rhs.value);
#else
            return TLhs::value < TRhs::value;
#endif
          } else {
            return get(lhs_) < get(rhs_);
          }
        }()} {
  }

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

 private:
  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct le_ : op {
  constexpr le_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs}, rhs_{rhs}, value_{[&] {
          using std::operator<=;

          if constexpr (type_traits::has_static_member_object_value_v<TLhs> and
                        type_traits::has_static_member_object_value_v<TRhs>) {
            return lhs.value <= rhs.value;
          } else {
            return get(lhs_) <= get(rhs_);
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct and_ : op {
  constexpr and_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs},
        rhs_{rhs},
        value_{static_cast<bool>(lhs) and static_cast<bool>(rhs)} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class TLhs, class TRhs>
struct or_ : op {
  constexpr or_(const TLhs& lhs = {}, const TRhs& rhs = {})
      : lhs_{lhs},
        rhs_{rhs},
        value_{static_cast<bool>(lhs) or static_cast<bool>(rhs)} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto lhs() const { return get(lhs_); }
  [[nodiscard]] constexpr auto rhs() const { return get(rhs_); }

  const TLhs lhs_{};
  const TRhs rhs_{};
  const bool value_{};
};

template <class T>
struct not_ : op {
  explicit constexpr not_(const T& t = {})
      : t_{t}, value_{not static_cast<bool>(t)} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }
  [[nodiscard]] constexpr auto value() const { return get(t_); }

  const T t_{};
  const bool value_{};
};

template <class>
struct fatal_;

#if defined(__cpp_exceptions)
template <class TExpr, class TException = void>
struct throws_ : op {
  constexpr explicit throws_(const TExpr& expr)
      : value_{[&expr] {
          try {
            expr();
            return false;
          } catch (const TException&) {
            return true;
          } catch (...) {
            return false;
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }

  const bool value_{};
};

template <class TExpr>
struct throws_<TExpr, void> : op {
  constexpr explicit throws_(const TExpr& expr)
      : value_{[&expr] {
          try {
            expr();
            return false;
          } catch (...) {
            return true;
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }

  const bool value_{};
};

template <class TExpr>
struct nothrow_ : op {
  constexpr explicit nothrow_(const TExpr& expr)
      : value_{[&expr] {
          try {
            expr();
            return true;
          } catch (...) {
            return false;
          }
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }

  const bool value_{};
};
#endif

#if __has_include(<unistd.h>) and __has_include(<sys/wait.h>)
template <class TExpr>
struct aborts_ : op {
  constexpr explicit aborts_(const TExpr& expr)
      : value_{[&expr]() -> bool {
          if (const auto pid = fork(); not pid) {
            expr();
            std::exit(0);
          }
          auto exit_status = 0;
          wait(&exit_status);
          return exit_status;
        }()} {}

  [[nodiscard]] constexpr operator bool() const { return value_; }

  const bool value_{};
};
#endif
}  // namespace detail

namespace type_traits {
template <class T>
concept is_op = std::derived_from<T, detail::op>;

template <typename T, typename = void>
struct is_stream_insertable : std::false_type {};

template <typename T>
struct is_stream_insertable<
    T, std::void_t<decltype(std::declval<std::ostream&>()
                            << detail::printable_value(std::declval<T>()))>>
    : std::true_type {};
template <typename T>
inline constexpr bool is_stream_insertable_v = is_stream_insertable<T>::value;
}  // namespace type_traits

struct colors {
  std::string_view none = "\033[0m";
  std::string_view pass = "\033[32m";
  std::string_view fail = "\033[31m";
  std::string_view skip = "\033[33m";
};

class printer {
  [[nodiscard]] auto color(const bool cond) {
    return cond ? colors_.pass : colors_.fail;
  }

 public:
  printer() = default;
  /*explicit(false)*/ printer(const colors colors) : colors_{colors} {}

  template <class T>
  auto& operator<<(const T& t) {
    decltype(auto) value = detail::printable_value(t);

    if constexpr (concepts::ostreamable<decltype(value)>) {
      out_ << value;
    } else if constexpr (requires { static_cast<bool>(value); }) {
      out_ << static_cast<bool>(value);
    } else {
      out_ << "<unprintable>";
    }

    return *this;
  }

  template <class T>
    requires std::ranges::range<T> && (!concepts::ostreamable<T>)
  auto& operator<<(T&& t) {
    *this << '{';
    auto first = true;
    for (const auto& arg : t) {
      *this << (first ? "" : ", ") << arg;
      first = false;
    }
    *this << '}';
    return *this;
  }

  auto& operator<<(std::string_view sv) {
    out_ << sv;
    return *this;
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::eq_<TLhs, TRhs>& op) {
    return (*this << color(op) << op.lhs() << " == " << op.rhs()
                  << colors_.none);
  }

  template <class TLhs, class TRhs, class TEpsilon>
  auto& operator<<(const detail::approx_<TLhs, TRhs, TEpsilon>& op) {
    return (*this << color(op) << op.lhs() << " ~ (" << op.rhs() << " +/- "
                  << op.epsilon() << ')' << colors_.none);
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::neq_<TLhs, TRhs>& op) {
    return (*this << color(op) << op.lhs() << " != " << op.rhs()
                  << colors_.none);
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::gt_<TLhs, TRhs>& op) {
    return (*this << color(op) << op.lhs() << " > " << op.rhs()
                  << colors_.none);
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::ge_<TLhs, TRhs>& op) {
    return (*this << color(op) << op.lhs() << " >= " << op.rhs()
                  << colors_.none);
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::lt_<TRhs, TLhs>& op) {
    return (*this << color(op) << op.lhs() << " < " << op.rhs()
                  << colors_.none);
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::le_<TRhs, TLhs>& op) {
    return (*this << color(op) << op.lhs() << " <= " << op.rhs()
                  << colors_.none);
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::and_<TLhs, TRhs>& op) {
    return (*this << color(op) << '(' << op.lhs() << color(op) << " and "
                  << op.rhs() << color(op) << ')')
           << colors_.none;
  }

  template <class TLhs, class TRhs>
  auto& operator<<(const detail::or_<TLhs, TRhs>& op) {
    return (*this << color(op) << '(' << op.lhs() << color(op) << " or "
                  << op.rhs() << color(op) << ')')
           << colors_.none;
  }

  template <class T>
  auto& operator<<(const detail::not_<T>& op) {
    return (*this << color(op) << "not " << op.value() << colors_.none);
  }

  template <class T>
  auto& operator<<(const detail::fatal_<T>& fatal) {
    return (*this << fatal.get());
  }

#if defined(__cpp_exceptions)
  template <class TExpr, class TException>
  auto& operator<<(const detail::throws_<TExpr, TException>& op) {
    return (*this << color(op) << "throws<"
                  << reflection::type_name<TException>() << ">"
                  << colors_.none);
  }

  template <class TExpr>
  auto& operator<<(const detail::throws_<TExpr, void>& op) {
    return (*this << color(op) << "throws" << colors_.none);
  }

  template <class TExpr>
  auto& operator<<(const detail::nothrow_<TExpr>& op) {
    return (*this << color(op) << "nothrow" << colors_.none);
  }
#endif

#if __has_include(<unistd.h>) and __has_include(<sys/wait.h>)
  template <class TExpr>
  auto& operator<<(const detail::aborts_<TExpr>& op) {
    return (*this << color(op) << "aborts" << colors_.none);
  }
#endif

  template <class T>
  auto& operator<<(const detail::type_<T>&) {
    return (*this << reflection::type_name<T>());
  }

  auto str() const { return out_.str(); }
  const auto& colors() const { return colors_; }

 private:
  ut::colors colors_{};
  std::ostringstream out_{};
};

template <class TPrinter = printer>
class reporter {
 public:
  constexpr auto operator=(TPrinter printer) {
    printer_ = static_cast<TPrinter&&>(printer);
  }

  auto on(events::run_begin) -> void {}

  auto on(events::test_begin test_begin) -> void {
    printer_ << "Running \"" << test_begin.name << "\"...";
    fails_ = asserts_.fail;
  }

  auto on(events::test_run test_run) -> void {
    printer_ << "\n \"" << test_run.name << "\"...";
  }

  auto on(events::test_skip test_skip) -> void {
    printer_ << test_skip.name << "...SKIPPED\n";
    ++tests_.skip;
  }

  auto on(events::test_end) -> void {
    if (asserts_.fail > fails_) {
      ++tests_.fail;
      printer_ << '\n'
               << printer_.colors().fail << "FAILED" << printer_.colors().none
               << '\n';
    } else {
      ++tests_.pass;
      printer_ << printer_.colors().pass << "PASSED" << printer_.colors().none
               << '\n';
    }
  }

  template <class TMsg>
  auto on(events::log<TMsg> l) -> void {
    printer_ << l.msg;
  }

  auto on(events::exception exception) -> void {
    printer_ << "\n  " << printer_.colors().fail
             << "Unexpected exception with message:\n"
             << exception.what() << printer_.colors().none;
    ++asserts_.fail;
  }

  template <class TExpr>
  auto on(events::assertion_pass<TExpr>) -> void {
    ++asserts_.pass;
  }

  template <class TExpr>
  auto on(events::assertion_fail<TExpr> assertion) -> void {
    constexpr auto short_name = [](std::string_view name) {
      return name.rfind('/') != std::string_view::npos
                 ? name.substr(name.rfind('/') + 1)
                 : name;
    };
    printer_ << "\n  " << short_name(assertion.location.file_name()) << ':'
             << assertion.location.line() << ':' << printer_.colors().fail
             << "FAILED" << printer_.colors().none << " [" << std::boolalpha
             << assertion.expr << printer_.colors().none << ']';
    ++asserts_.fail;
  }

  auto on(const events::fatal_assertion&) -> void {}

  auto on(events::summary) -> void {
    if (tests_.fail or asserts_.fail) {
      printer_ << "\n========================================================"
                  "=======================\n"
               << "tests:   " << (tests_.pass + tests_.fail) << " | "
               << printer_.colors().fail << tests_.fail << " failed"
               << printer_.colors().none << '\n'
               << "asserts: " << (asserts_.pass + asserts_.fail) << " | "
               << asserts_.pass << " passed"
               << " | " << printer_.colors().fail << asserts_.fail << " failed"
               << printer_.colors().none << '\n';
      std::cerr << printer_.str() << std::endl;
    } else {
      std::cout << printer_.colors().pass << "All tests passed"
                << printer_.colors().none << " (" << asserts_.pass
                << " asserts in " << tests_.pass << " tests)\n";

      if (tests_.skip) {
        std::cout << tests_.skip << " tests skipped\n";
      }

      std::cout.flush();
    }
  }

 protected:
  struct {
    std::size_t pass{};
    std::size_t fail{};
    std::size_t skip{};
  } tests_{};

  struct {
    std::size_t pass{};
    std::size_t fail{};
  } asserts_{};

  std::size_t fails_{};

  TPrinter printer_{};
};

template <class TPrinter = printer>
class reporter_junit {
  using clock_ref = std::chrono::high_resolution_clock;
  using timePoint = std::chrono::time_point<clock_ref>;
  using timeDiff = std::chrono::milliseconds;
  enum class ReportType : std::uint8_t { CONSOLE, JUNIT } report_type_;
  static constexpr ReportType CONSOLE = ReportType::CONSOLE;
  static constexpr ReportType JUNIT = ReportType::JUNIT;
  enum class StatusType : std::uint8_t { UNDEFINED, PASSED, FAILED, SKIPPED };
  static constexpr StatusType UNDEFINED = StatusType::UNDEFINED;
  static constexpr StatusType PASSED = StatusType::PASSED;
  static constexpr StatusType FAILED = StatusType::FAILED;
  static constexpr StatusType SKIPPED = StatusType::SKIPPED;
  inline static const std::string statusStrings[4] = {"UNDEFINED", "FAILED",
                                                      "SKIPPED", "PASSED"};

  struct test_result {
    std::string test_name;
    test_result* parent = nullptr;
    StatusType status = UNDEFINED;
    timePoint run_start = clock_ref::now();
    timePoint run_stop = clock_ref::now();
    std::size_t n_tests = 0LU;
    std::size_t fail_tests = 0LU;
    std::size_t assertions = 0LU;
    std::size_t skipped = 0LU;
    std::size_t fails = 0LU;
    std::string report_string{};
    std::vector<std::unique_ptr<test_result>> children;

    explicit test_result(std::string name, test_result* p = nullptr)
        : test_name(std::move(name)), parent(p) {}
    test_result(const test_result&) = delete;
    test_result& operator=(const test_result&) = delete;
    test_result(test_result&&) noexcept = default;
    test_result& operator=(test_result&&) noexcept = default;
    test_result& add_child(std::string name) {
      children.emplace_back(
          std::make_unique<test_result>(std::move(name), this));
      return *children.back();
    }
  };
  inline static int layer_ = 0;
  colors color_{};
  std::vector<std::unique_ptr<test_result>> suites_results_;
  test_result* current_node_ = nullptr;

  std::streambuf* cout_save = std::cout.rdbuf();
  std::ostream lcout_;
  TPrinter printer_;
  std::stringstream ss_out_{};

  void reset_printer() {
    ss_out_.str("");
    ss_out_.clear();
  }

  void add_node(std::string node_name) {
    if (current_node_->parent == nullptr) {
      reset_printer();
    }
    layer_++;
    current_node_ = &current_node_->add_child(node_name);
  }

  void count_result() {
    current_node_->run_stop = clock_ref::now();
    current_node_->status = current_node_->fails > 0
                                ? FAILED
                                : (current_node_->skipped ? SKIPPED : PASSED);
    auto parent = current_node_->parent;
    if (parent != nullptr) {
      parent->n_tests += 1LU;
      if ((current_node_->fails > 0 || current_node_->fail_tests > 0)) {
        parent->fail_tests++;
      }
      parent->assertions += current_node_->assertions;
      parent->skipped += current_node_->skipped;
      parent->fails += current_node_->fails;
    }
    current_node_ = parent;
    layer_--;
  }

  inline std::string getLeadingSpace() {
    return layer_ > 0 ? "\n" + std::string(2 * (layer_ - 1), ' ') : "\n";
  }

 public:
  constexpr auto operator=(TPrinter printer) {
    printer_ = static_cast<TPrinter&&>(printer);
  }
  reporter_junit() : lcout_(std::cout.rdbuf()) {
    suites_results_.emplace_back(std::make_unique<test_result>("global"));
    current_node_ = suites_results_.front().get();
  }
  ~reporter_junit() { std::cout.rdbuf(cout_save); }

  auto on(events::run_begin run) {
    ::boost::ut::detail::cfg::parse_arg_with_fallback(run.argc, run.argv);

    if (detail::cfg::show_reporters) {
      std::cout << "available reporter:\n";
      std::cout << "  console (default)\n";
      std::cout << "  junit" << std::endl;
      std::exit(0);
    }
    if (detail::cfg::use_reporter.starts_with("junit")) {
      report_type_ = JUNIT;
    } else {
      report_type_ = CONSOLE;
    }
    if (!detail::cfg::use_colour.starts_with("yes")) {
      color_ = {"", "", "", ""};
    }
    if (!detail::cfg::show_tests && !detail::cfg::show_test_names) {
      std::cout.rdbuf(ss_out_.rdbuf());
    }
  }

  auto on(events::suite_begin suite) -> void {
    suites_results_.emplace_back(
        std::make_unique<test_result>((std::string)suite.name));
    current_node_ = suites_results_.back().get();
  }

  auto on(events::suite_end) -> void {
    current_node_ = suites_results_.front().get();
  }

  auto on(events::test_begin test_event) -> void {  // starts outermost test
    add_node((std::string)test_event.name);
    if (report_type_ == CONSOLE) {
      ss_out_ << getLeadingSpace();
      ss_out_ << "Running " << test_event.type << " \"" << test_event.name
              << "\"... ";
    }
  }

  auto on(events::test_end test_event) -> void {
    current_node_->report_string += ss_out_.str();
    if (report_type_ == CONSOLE) {
      if (current_node_->fails > 0) {
        lcout_ << ss_out_.str();
      } else if (detail::cfg::show_successful_tests) {
        if (!current_node_->children.empty()) {
          ss_out_ << getLeadingSpace();
          ss_out_ << "Running test \"" << test_event.name << "\" ... ";
        }
        ss_out_ << color_.pass << "PASSED " << color_.none;
        print_duration(ss_out_);
        lcout_ << ss_out_.str();
      }
    }
    reset_printer();
    count_result();
  }

  auto on(events::test_run test_event) -> void {  // starts nested test
    on(events::test_begin{.type = test_event.type, .name = test_event.name});
  }

  auto on(events::test_finish test_event) -> void {  // finishes nested test
    on(events::test_end{.type = test_event.type, .name = test_event.name});
  }

  auto on(events::test_skip test_event) -> void {
    ss_out_.clear();
    add_node((std::string)test_event.name);
    current_node_->status = SKIPPED;
    current_node_->skipped += 1;
    if (report_type_ == CONSOLE) {
      lcout_ << getLeadingSpace();
      lcout_ << "Running \"" << test_event.name << "\"... ";
      lcout_ << color_.skip << "SKIPPED" << color_.none;
    }
    reset_printer();
    count_result();
  }

  template <class TMsg>
  auto on(events::log<TMsg> log) -> void {
    ss_out_ << log.msg;
  }

  auto on(events::exception exception) -> void {
    current_node_->fails++;
    current_node_->assertions++;
    // Keep all failures for JUnit, but only print the new one on the console.
    const auto start = current_node_->report_string.size();
    current_node_->report_string += color_.fail;
    current_node_->report_string += "Unexpected exception with message:\n";
    current_node_->report_string += exception.what();
    current_node_->report_string += color_.none;
    if (report_type_ == CONSOLE) {
      lcout_ << getLeadingSpace();
      lcout_ << "Running test \"" << current_node_->test_name << "\"... ";
      lcout_ << color_.fail << "FAILED " << color_.none;
      print_duration(lcout_);
      lcout_ << '\n';
      lcout_ << std::string_view{current_node_->report_string}.substr(start)
             << '\n';
    }
    if (detail::cfg::abort_early ||
        current_node_->fails >= detail::cfg::abort_after_n_failures) {
      std::cerr << "early abort for test : " << current_node_->test_name
                << "after ";
      std::cerr << current_node_->fails << " failures total." << std::endl;
      std::exit(-1);
    }
  }

  template <class TExpr>
  auto on(events::assertion_pass<TExpr>) -> void {
    current_node_->assertions++;
  }

  template <class TExpr>
  auto on(events::assertion_fail<TExpr> assertion) -> void {
    TPrinter ss{};
    ss << ss_out_.str();
    if (report_type_ == CONSOLE) {
      ss << getLeadingSpace();
      ss << color_.fail << "FAILED " << color_.none;
      print_duration(ss);
    }
    ss << "in: " << assertion.location.file_name() << ':'
       << assertion.location.line();
    ss << color_.fail << " - test condition: ";
    ss << '[' << std::boolalpha << assertion.expr;
    ss << color_.fail << ']' << color_.none;
    current_node_->report_string += ss.str();
    current_node_->fails++;
    current_node_->assertions++;
    reset_printer();
    if (report_type_ == CONSOLE) {
      lcout_ << ss.str();
    }
    if (detail::cfg::abort_early ||
        current_node_->fails >= detail::cfg::abort_after_n_failures) {
      std::cerr << "early abort for test : " << current_node_->test_name
                << "after ";
      std::cerr << current_node_->fails << " failures total." << std::endl;
      std::exit(-1);
    }
  }

  auto on(const events::fatal_assertion&) -> void {
    TPrinter ss{};
    ss << ss_out_.str() << "\n=> " << color_.fail
       << "terminated for the fatal issue" << color_.none;
    current_node_->report_string += ss.str();
    reset_printer();
    if (report_type_ == CONSOLE) {
      lcout_ << ss.str();
    }
    while (current_node_->parent != nullptr) {
      count_result();
    }
  }

  auto on(events::summary) -> void {
    std::cout.flush();
    std::cout.rdbuf(cout_save);
    std::ofstream maybe_of;
    if (detail::cfg::output_filename != "") {
      maybe_of = std::ofstream(detail::cfg::output_filename);
    }

    if (report_type_ == JUNIT) {
      print_junit_summary(detail::cfg::output_filename != "" ? maybe_of
                                                             : std::cout);
      return;
    }
    lcout_ << ss_out_.str();
    print_console_summary(
        detail::cfg::output_filename != "" ? maybe_of : std::cout,
        detail::cfg::output_filename != "" ? maybe_of : std::cerr);
  }

 protected:
  inline double get_duration(test_result* test_node) const {
    std::int64_t time_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            test_node->run_stop - test_node->run_start)
            .count();
    return static_cast<double>(time_ms) / 1000.0;
  }

  inline void print_duration(auto& printer) const noexcept {
    if (detail::cfg::show_duration) {
      // Console diagnostics are emitted before count_result records run_stop.
      const std::chrono::duration<double> elapsed =
          clock_ref::now() - current_node_->run_start;
      printer << "after " << elapsed.count() << " seconds ";
    }
  }

  void print_console_summary(std::ostream& out_stream,
                             std::ostream& err_stream) {
    for (const auto& suite_result : suites_results_) {
      if (suite_result->fails) {
        err_stream
            << "\n========================================================"
               "=======================\n"
            << "Suite " << suite_result->test_name << '\n'
            << "tests:   " << (suite_result->n_tests) << " | "
            << (suite_result->fail_tests > 0 ? color_.fail : color_.none)
            << suite_result->fail_tests << " failed" << color_.none << '\n'
            << "asserts: " << (suite_result->assertions) << " | "
            << (suite_result->assertions - suite_result->fails) << " passed"
            << " | " << color_.fail << suite_result->fails << " failed"
            << color_.none;
      } else if (suite_result->assertions || suite_result->n_tests ||
                 suite_result->skipped) {
        out_stream << color_.pass << "\nSuite '" << suite_result->test_name
                   << "': all tests passed" << color_.none << " ("
                   << suite_result->assertions << " asserts in "
                   << suite_result->n_tests << " tests)";
      }
      if (suite_result->skipped) {
        std::cout << "; " << color_.skip << suite_result->skipped
                  << " tests skipped" << color_.none;
      }
      std::cout.flush();
    }
  }

  void print_junit_summary(std::ostream& stream) {
    // aggregate results
    std::size_t n_tests = 0;
    std::size_t n_fails = 0;
    double total_time = 0.0;
    for (const auto& suite_result : suites_results_) {
      n_tests += suite_result->assertions;
      n_fails += suite_result->fails;
      total_time += get_duration(suite_result.get());
    }

    // mock junit output:
    stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    stream << "<testsuites";
    stream << " name=\"all\"";
    stream << " tests=\"" << n_tests << '\"';
    stream << " failures=\"" << n_fails << '\"';
    stream << " time=\"" << total_time << '\"';
    stream << ">\n";

    for (const auto& suite_result : suites_results_) {
      stream << "<testsuite";
      stream << " classname=\"" << detail::cfg::executable_name << '\"';
      stream << " name=\"" << suite_result->test_name << '\"';
      stream << " tests=\"" << suite_result->assertions << '\"';
      stream << " errors=\"" << suite_result->fails << '\"';
      stream << " failures=\"" << suite_result->fails << '\"';
      stream << " skipped=\"" << suite_result->skipped << '\"';
      stream << " time=\"" << get_duration(suite_result.get()) << '\"';
      stream << " version=\"" << BOOST_UT_VERSION << "\">\n";
      print_result(stream, suite_result->test_name, " ", *suite_result);
      stream << "</testsuite>\n";
      stream.flush();
    }
    stream << "</testsuites>";
  }
  void print_result(std::ostream& stream, const std::string& suite_name,
                    const std::string& indent, const test_result& test_node) {
    for (const auto& child_result : test_node.children) {
      stream << indent;
      stream << "<testcase classname=\"" << suite_name << '\"';
      stream << " name=\"" << child_result->test_name << '\"';
      stream << " tests=\"" << child_result->assertions << '\"';
      stream << " errors=\"" << child_result->fails << '\"';
      stream << " failures=\"" << child_result->fails << '\"';
      stream << " skipped=\"" << child_result->skipped << '\"';
      stream << " time=\"" << get_duration(child_result.get()) << "\"";
      stream << " status=\"" << statusStrings[(int)child_result->status]
             << '\"';
      if (child_result->report_string.empty() &&
          child_result->children.empty()) {
        stream << " />\n";
      } else if (!child_result->children.empty()) {
        stream << " />\n";
        print_result(stream, suite_name, indent + "  ", *child_result);
        stream << indent << "</testcase>\n";
      } else if (!child_result->report_string.empty()) {
        stream << ">\n";
        stream << indent << indent << "<system-out>\n";
        stream << child_result->report_string << "\n";
        stream << indent << indent << "</system-out>\n";
        stream << indent << "</testcase>\n";
      }
    }
  }
};

struct options {
  std::string_view filter{};
  std::vector<std::string_view> tag{};
  ut::colors colors{};
  bool dry_run{};
};

struct run_cfg {
  bool report_errors{false};
  int argc{0};
  const char** argv{nullptr};
};

template <class TReporter = reporter<printer>, auto MaxPathSize = 16>
class runner {
  class filter {
    static constexpr auto delim = ".";

   public:
    constexpr /*explicit(false)*/ filter(std::string_view _filter = {})
        : path_{utility::split(_filter, delim)} {}

    template <class TPath>
    constexpr auto operator()(const std::size_t level, const TPath& path) const
        -> bool {
      for (auto i = 0u; i < math::min_value(level + 1, std::size(path_)); ++i) {
        if (not utility::is_match(path[i], path_[i])) {
          return false;
        }
      }
      return true;
    }

   private:
    std::vector<std::string_view> path_{};
  };

 public:
  constexpr runner() {
    std::cout
        << "UT starts ========================================================"
           "=============";
  }
  constexpr runner(TReporter reporter, std::size_t suites_size)
      : reporter_{std::move(reporter)}, suites_(suites_size) {}

  ~runner() {
    const auto should_run = not run_;
    if (should_run) {
      static_cast<void>(run());
    }

    if (not dry_run_) {
      report_summary();
    }
    std::cout << "\nCompleted =============================================="
                 "=======================\n";
    if (should_run and fails_) {
      std::exit(-1);
    }
  }

  auto operator=(const options& options) {
    filter_ = options.filter;
    tag_ = options.tag;
    dry_run_ = options.dry_run;
    reporter_ = {options.colors};
  }

  template <class TSuite>
  auto on(events::suite<TSuite> suite) {
    suites_.emplace_back(suite.run, suite.name);
  }

  template <class... Ts>
  auto on(events::test<Ts...> test) {
    path_[level_] = test.name;

    if (detail::cfg::list_tags) {
      std::for_each(test.tag.cbegin(), test.tag.cend(), [](const auto& tag) {
        std::cout << "tag: " << tag << std::endl;
      });
      return;
    }

    auto execute = std::empty(test.tag);
    for (const auto& tag_element : test.tag) {
      if (utility::is_match(tag_element, "skip") && !detail::cfg::show_tests &&
          !detail::cfg::show_test_names) {
        on(events::skip<>{.type = test.type, .name = test.name});
        return;
      }

      for (const auto& ftag : tag_) {
        if (utility::is_match(tag_element, ftag)) {
          execute = true;
          break;
        }
      }
    }

    if (!detail::cfg::query_pattern.empty()) {
      const static auto regex = detail::cfg::query_regex_pattern;
      bool matches = utility::regex_match(test.name.data(), regex.c_str());
      for (const auto& tag2 : test.tag) {
        matches |= utility::regex_match(tag2.data(), regex.c_str());
      }
      if (level_ and not detail::cfg::invert_query_pattern) {
        // nested tests are run together with the selected test
      } else if (matches) {
        execute = !detail::cfg::invert_query_pattern;
      } else {
        execute = detail::cfg::invert_query_pattern;
      }
    }

    if (detail::cfg::show_tests || detail::cfg::show_test_names) {
      if (!detail::cfg::show_test_names) {
        std::cout << "matching test: ";
      }
      std::cout << test.name << std::endl;
      return;
    }

    if (not execute) {
      on(events::skip<>{.type = test.type, .name = test.name});
      return;
    }

    if (filter_(level_, path_)) {
      if (not level_++) {
        reporter_.on(events::test_begin{
            .type = test.type, .name = test.name, .location = test.location});
      } else {
        reporter_.on(events::test_run{.type = test.type, .name = test.name});
      }

      if (dry_run_) {
        for (auto i = 0u; i < level_; ++i) {
          std::cout << (i ? "." : "") << path_[i];
        }
        std::cout << '\n';
      }

#if defined(__cpp_exceptions)
      try {
#endif
        test();
#if defined(__cpp_exceptions)
      } catch (const std::exception& exception) {
        ++fails_;
        reporter_.on(events::exception{exception.what()});
      } catch (...) {
        ++fails_;
        reporter_.on(events::exception{"Unknown exception"});
      }
#endif

      if (not --level_) {
        reporter_.on(events::test_end{.type = test.type, .name = test.name});
      } else {  // N.B. prev. only root-level tests were signalled on finish
        if constexpr (requires {
                        reporter_.on(events::test_finish{.type = test.type,
                                                         .name = test.name});
                      }) {
          reporter_.on(
              events::test_finish{.type = test.type, .name = test.name});
        }
      }
    }
  }

  template <class... Ts>
  auto on(events::skip<Ts...> test) {
    reporter_.on(events::test_skip{.type = test.type, .name = test.name});
  }

  template <class TExpr>
  [[nodiscard]] auto on(events::assertion<TExpr> assertion) -> bool {
    if (dry_run_) {
      return true;
    }

    if (static_cast<bool>(assertion.expr)) {
      reporter_.on(events::assertion_pass<TExpr>{
          .expr = assertion.expr, .location = assertion.location});
      return true;
    }

    ++fails_;
    reporter_.on(events::assertion_fail<TExpr>{.expr = assertion.expr,
                                               .location = assertion.location});
    return false;
  }

  auto on(events::fatal_assertion fatal_assertion) {
    reporter_.on(fatal_assertion);
    std::exit(-1);
  }

  template <class TMsg>
  auto on(events::log<TMsg> l) {
    reporter_.on(l);
  }

  [[nodiscard]] auto run(run_cfg rc = {}) -> bool {
    run_ = true;
    reporter_.on(events::run_begin{.argc = rc.argc, .argv = rc.argv});
    for (const auto& [suite, suite_name] : suites_) {
      // add reporter in/out
      if constexpr (requires { reporter_.on(events::suite_begin{}); }) {
        reporter_.on(events::suite_begin{.type = "suite", .name = suite_name});
      }
      suite();
      if constexpr (requires { reporter_.on(events::suite_end{}); }) {
        reporter_.on(events::suite_end{.type = "suite", .name = suite_name});
      }
    }
    suites_.clear();

    if (rc.report_errors) {
      report_summary();
    }

    return fails_ > 0;
  }

  auto report_summary() -> void {
    if (static auto once = true; once) {
      once = false;
      reporter_.on(events::summary{});
    }
  }

 protected:
  TReporter reporter_{};
  std::vector<std::pair<void (*)(), std::string_view>> suites_{};
  std::size_t level_{};
  bool run_{};
  std::size_t fails_{};
  std::array<std::string_view, MaxPathSize> path_{};
  filter filter_{};
  std::vector<std::string_view> tag_{};
  bool dry_run_{};
};

struct override {};

template <class = override, class...>
//[[maybe_unused]] inline auto cfg = runner<reporter<printer>>{};// alt reporter
[[maybe_unused]] inline auto cfg = runner<reporter_junit<printer>>{};

namespace detail {
struct tag {
  std::vector<std::string_view> name{};
};

template <class... Ts, class TEvent>
[[nodiscard]] constexpr decltype(auto) on(TEvent&& event) {
  return ut::cfg<typename type_traits::identity<override, Ts...>::type>.on(
      static_cast<TEvent&&>(event));
}

template <class Test>
struct test_location {
  template <class T>
  constexpr test_location(const T& t,
                          const reflection::source_location& sl =
                              reflection::source_location::current())
      : test{t}, location{sl} {}

  Test test{};
  reflection::source_location location{};
};

struct test {
  std::string_view type{};
  std::optional<std::string> backingName;
  std::string_view name{};
  std::vector<std::string_view> tag{};

  test(std::string_view t, std::string_view sv) : type(t), name(sv) {}
  test(std::string_view t, const std::string& s) : type(t), name(s) {}
  test(std::string_view t, const char* s) : type(t), name(s) {}
  template <std::size_t N>
  test(std::string_view t, const char (&s)[N]) : type(t), name(s) {}
  test(std::string_view t, std::string&& s)
      : type(t), backingName(std::move(s)), name(*backingName) {}

  template <class... Ts>
  constexpr auto operator=(test_location<void (*)()> _test) {
    on<Ts...>(events::test<void (*)()>{.type = type,
                                       .name = std::string{name},
                                       .tag = tag,
                                       .location = _test.location,
                                       .arg = none{},
                                       .run = _test.test});
    return _test.test;
  }

  template <class Test>
    requires std::invocable<Test> && (!std::convertible_to<Test, void (*)()>)
  constexpr auto operator=(Test _test) {
    on<Test>(events::test<Test>{.type = type,
                                .name = std::string{name},
                                .tag = tag,
                                .location = {},
                                .arg = none{},
                                .run = static_cast<Test&&>(_test)});
    return _test;
  }

  constexpr void operator=(void (*_test)(std::string_view,
                                         std::string_view)) const {
    _test(type, name);
  }

  template <class Test>
    requires std::invocable<Test, std::string_view, std::string_view> &&
             (!std::convertible_to<Test, void (*)(std::string_view,
                                                  std::string_view)>)
  constexpr auto operator=(Test _test) {
    if constexpr (requires { _test(type, name, tag); }) {
      return _test(type, name, tag);
    } else {
      return _test(type, name);
    }
  }
};

struct log {
  struct next {
    template <class TMsg>
    auto& operator<<(const TMsg& msg) {
      on<TMsg>(events::log{' '});
      on<TMsg>(events::log{msg});
      return *this;
    }
  };

  template <class TMsg>
  auto operator<<(const TMsg& msg) -> next {
    on<TMsg>(events::log{'\n'});
    on<TMsg>(events::log{msg});
    return next{};
  }

#if defined(BOOST_UT_HAS_FORMAT)
#if __cpp_lib_format >= 202207L
  template <class... Args>
  void operator()(std::format_string<Args...> fmt, Args&&... args) {
    on<std::string>(
        events::log{std::vformat(fmt.get(), std::make_format_args(args...))});
  }
#else
  template <class... Args>
  void operator()(std::string_view fmt, Args&&... args) {
    on<std::string>(
        events::log{std::vformat(fmt, std::make_format_args(args...))});
  }
#endif
#endif
};

template <class TExpr>
class terse_ {
 public:
  constexpr explicit terse_(const TExpr& expr) : expr_{expr} { cfg::wip = {}; }

  ~terse_() noexcept(false) {
    if (static auto once = true; once and not cfg::wip) {
      once = {};
    } else {
      return;
    }

    cfg::wip = true;

    void(detail::on<TExpr>(
        events::assertion<TExpr>{.expr = expr_, .location = cfg::location}));
  }

 private:
  const TExpr& expr_;
};

struct that_ {
  template <class T>
  struct expr {
    using type = expr;

    constexpr explicit expr(const T& t) : t_{t} {}

    [[nodiscard]] constexpr auto operator!() const { return not_{*this}; }

    template <class TRhs>
    [[nodiscard]] constexpr auto operator==(const TRhs& rhs) const {
      return eq_{t_, rhs};
    }

    template <class TRhs>
    [[nodiscard]] constexpr auto operator!=(const TRhs& rhs) const {
      return neq_{t_, rhs};
    }

    template <class TRhs>
    [[nodiscard]] constexpr auto operator>(const TRhs& rhs) const {
      return gt_{t_, rhs};
    }

    template <class TRhs>
    [[nodiscard]] constexpr auto operator>=(const TRhs& rhs) const {
      return ge_{t_, rhs};
    }

    template <class TRhs>
    [[nodiscard]] constexpr auto operator<(const TRhs& rhs) const {
      return lt_{t_, rhs};
    }

    template <class TRhs>
    [[nodiscard]] constexpr auto operator<=(const TRhs& rhs) const {
      return le_{t_, rhs};
    }

    [[nodiscard]] constexpr operator bool() const {
      return static_cast<bool>(t_);
    }

    const T t_{};
  };

  template <class T>
  [[nodiscard]] constexpr auto operator%(const T& t) const {
    return expr{t};
  }
};

template <class TExpr>
struct fatal_ : op {
  using type = fatal_;

  constexpr explicit fatal_(const TExpr& expr) : expr_{expr} {}
  constexpr explicit fatal_(const TExpr& expr,
                            const reflection::source_location& sl)
      : expr_{expr}, location{sl} {}

  [[nodiscard]] constexpr operator bool() const {
    if (static_cast<bool>(expr_)) {
    } else {
      cfg::wip = true;
      void(on<TExpr>(
          events::assertion<TExpr>{.expr = expr_, .location = location}));
      on<TExpr>(events::fatal_assertion{});
    }
    return static_cast<bool>(expr_);
  }

  [[nodiscard]] constexpr decltype(auto) get() const { return expr_; }

  TExpr expr_{};
  reflection::source_location location{};
};

template <class T>
struct expect_ {
  constexpr explicit expect_(bool value) : value_{value} { cfg::wip = {}; }

  template <class TMsg>
  auto& operator<<(const TMsg& msg) {
    if (not value_) {
      on<T>(events::log{' '});
      if constexpr (requires {
                      requires std::invocable<TMsg> and
                                   not std::is_void_v<
                                       std::invoke_result_t<TMsg>>;
                    }) {
        on<T>(events::log{std::invoke(msg)});
      } else {
        on<T>(events::log{msg});
      }
    }
    return *this;
  }

  auto& operator<<(detail::fatal) {
    if (not value_) {
      on<T>(events::fatal_assertion{});
    }
    return *this;
  }

  [[nodiscard]] constexpr operator bool() const { return value_; }

  bool value_{};
};
}  // namespace detail

namespace literals {
[[nodiscard]] inline auto operator""_test(const char* name, std::size_t size) {
  return detail::test{"test", std::string_view{name, size}};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_i() {
  return detail::integral_constant<math::num<int, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_s() {
  return detail::integral_constant<math::num<short, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_c() {
  return detail::integral_constant<math::num<char, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_sc() {
  return detail::integral_constant<math::num<signed char, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_l() {
  return detail::integral_constant<math::num<long, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_ll() {
  return detail::integral_constant<math::num<long long, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_u() {
  return detail::integral_constant<math::num<unsigned, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_uc() {
  return detail::integral_constant<math::num<unsigned char, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_us() {
  return detail::integral_constant<math::num<unsigned short, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_ul() {
  return detail::integral_constant<math::num<unsigned long, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_ull() {
  return detail::integral_constant<math::num<unsigned long long, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_i8() {
  return detail::integral_constant<math::num<std::int8_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_i16() {
  return detail::integral_constant<math::num<std::int16_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_i32() {
  return detail::integral_constant<math::num<std::int32_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_i64() {
  return detail::integral_constant<math::num<std::int64_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_u8() {
  return detail::integral_constant<math::num<std::uint8_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_u16() {
  return detail::integral_constant<math::num<std::uint16_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_u32() {
  return detail::integral_constant<math::num<std::uint32_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_u64() {
  return detail::integral_constant<math::num<std::uint64_t, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_f() {
  return detail::floating_point_constant<
      float, math::num<unsigned long, Cs...>(),
      math::den<unsigned long, Cs...>(),
      math::den_size<unsigned long, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_d() {
  return detail::floating_point_constant<
      double, math::num<unsigned long, Cs...>(),
      math::den<unsigned long, Cs...>(),
      math::den_size<unsigned long, Cs...>()>{};
}

template <char... Cs>
[[nodiscard]] constexpr auto operator""_ld() {
  return detail::floating_point_constant<
      long double, math::num<unsigned long long, Cs...>(),
      math::den<unsigned long long, Cs...>(),
      math::den_size<unsigned long long, Cs...>()>{};
}

constexpr auto operator""_b(const char* name, decltype(sizeof("")) size) {
  struct named : std::string_view, detail::op {
    using value_type = bool;
    [[nodiscard]] constexpr operator value_type() const { return true; }
    [[nodiscard]] constexpr auto operator==(const named&) const { return true; }
    [[nodiscard]] constexpr auto operator==(const bool other) const {
      return other;
    }
  };
  return named{{name, size}, {}};
}
}  // namespace literals

[[nodiscard]] constexpr auto get_ordinal_suffix(int number) {
  // See https://stackoverflow.com/a/13627586
  const auto last_digit = number % 10;
  const auto last_two_digits = number % 100;
  if (last_digit == 1 && last_two_digits != 11) {
    return "st";
  }
  if (last_digit == 2 && last_two_digits != 12) {
    return "nd";
  }
  if (last_digit == 3 && last_two_digits != 13) {
    return "rd";
  }
  return "th";
}

template <class TArg>
inline std::string format_test_parameter([[maybe_unused]] const TArg& arg,
                                         const int counter) {
  return std::to_string(counter) + get_ordinal_suffix(counter) + " parameter";
}

template <class F>
  requires(std::integral<F> || std::floating_point<F>) &&
          (!std::same_as<F, bool>)
inline std::string format_test_parameter(const F& arg,
                                         [[maybe_unused]] const int counter) {
  std::ostringstream oss;
  oss << arg;
  return oss.str();
}

inline std::string format_test_parameter(const bool& arg,
                                         [[maybe_unused]] const int counter) {
  return arg ? "true" : "false";
}

namespace operators {
[[nodiscard]] constexpr auto operator==(std::string_view lhs,
                                        std::string_view rhs) {
  return detail::eq_{lhs, rhs};
}

[[nodiscard]] constexpr auto operator!=(std::string_view lhs,
                                        std::string_view rhs) {
  return detail::neq_{lhs, rhs};
}

template <std::ranges::range T>
[[nodiscard]] constexpr auto operator==(T&& lhs, T&& rhs) {
  return detail::eq_{static_cast<T&&>(lhs), static_cast<T&&>(rhs)};
}

template <std::ranges::range T>
[[nodiscard]] constexpr auto operator!=(T&& lhs, T&& rhs) {
  return detail::neq_{static_cast<T&&>(lhs), static_cast<T&&>(rhs)};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator==(const TLhs& lhs, const TRhs& rhs) {
  return detail::eq_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator!=(const TLhs& lhs, const TRhs& rhs) {
  return detail::neq_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator>(const TLhs& lhs, const TRhs& rhs) {
  return detail::gt_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator>=(const TLhs& lhs, const TRhs& rhs) {
  return detail::ge_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator<(const TLhs& lhs, const TRhs& rhs) {
  return detail::lt_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator<=(const TLhs& lhs, const TRhs& rhs) {
  return detail::le_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator and(const TLhs& lhs, const TRhs& rhs) {
  return detail::and_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
[[nodiscard]] constexpr auto operator or(const TLhs& lhs, const TRhs& rhs) {
  return detail::or_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
[[nodiscard]] constexpr auto operator not(const T& t) {
  return detail::not_{t};
}

template <class T>
[[nodiscard]] inline auto operator>>(
    const T& t, const detail::value_location<detail::fatal>&) {
  return detail::fatal_{t};
}

template <class Test>
[[nodiscard]] auto operator/(const detail::tag& tag, Test test) {
  for (const auto& name : tag.name) {
    test.tag.push_back(name);
  }
  return test;
}

[[nodiscard]] inline auto operator/(const detail::tag& lhs,
                                    const detail::tag& rhs) {
  std::vector<std::string_view> tag;
  tag.reserve(lhs.name.size() + rhs.name.size());
  for (const auto& name : lhs.name) {
    tag.push_back(name);
  }
  for (const auto& name : rhs.name) {
    tag.push_back(name);
  }
  return detail::tag{tag};
}

template <class F, class T>
  requires std::ranges::range<T>
[[nodiscard]] constexpr auto operator|(const F& f, const T& t) {
  return [f, t](std::string_view type, std::string_view name,
                const std::vector<std::string_view>& tags = {}) {
    for (int counter = 1; const auto& arg : t) {
      detail::on<F>(events::test<F, decltype(arg)>{
          .type = type,
          .name = std::string{name} + " (" +
                  format_test_parameter(arg, counter) + ")",
          .tag = tags,
          .location = {},
          .arg = arg,
          .run = f});
      ++counter;
    }
  };
}

template <class F, template <class...> class T, class... Ts>
  requires(!std::ranges::range<T<Ts...>>)
[[nodiscard]] constexpr auto operator|(const F& f, const T<Ts...>& t) {
  constexpr auto unique_name = []<class TArg>(std::string_view name,
                                              const TArg& arg, int& counter) {
    auto ret = std::string{name} + " (";
    if (std::invocable<F, TArg>) {
      ret += format_test_parameter(arg, counter) + ", ";
    }
    ret += std::string(reflection::type_name<TArg>()) + ")";
    ++counter;
    return ret;
  };

  return [f, t, unique_name](std::string_view type, std::string_view name,
                             const std::vector<std::string_view>& tags = {}) {
    int counter = 1;
    apply(
        [=, &counter](const auto&... args) {
          (detail::on<F>(events::test<F, Ts>{
               .type = type,
               .name = unique_name.template operator()<Ts>(name, args, counter),
               .tag = tags,
               .location = {},
               .arg = args,
               .run = f}),
           ...);
        },
        t);
  };
}

namespace terse {
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-comparison"
#endif

[[maybe_unused]] inline constexpr struct placeholder_gcc_t {
} _t;

template <class T>
constexpr auto operator%(const T& t, const placeholder_gcc_t&) {
  return detail::value<T>{t};
}

template <class T>
inline auto operator>>(const T& t,
                       const detail::value_location<detail::fatal>&) {
  using fatal_t = detail::fatal_<T>;
  struct fatal_ : fatal_t, detail::log {
    using type = fatal_t;
    using fatal_t::fatal_t;
    const detail::terse_<type> _{*this};
  };
  return fatal_{t};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator==(
    const T& lhs, const detail::value_location<typename T::value_type>& rhs) {
  using eq_t = detail::eq_<T, detail::value_location<typename T::value_type>>;
  struct eq_ : eq_t, detail::log {
    using type = eq_t;
    using eq_t::eq_t;
    const detail::terse_<type> _{*this};
  };
  return eq_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator==(
    const detail::value_location<typename T::value_type>& lhs, const T& rhs) {
  using eq_t = detail::eq_<detail::value_location<typename T::value_type>, T>;
  struct eq_ : eq_t, detail::log {
    using type = eq_t;
    using eq_t::eq_t;
    const detail::terse_<type> _{*this};
  };
  return eq_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator!=(
    const T& lhs, const detail::value_location<typename T::value_type>& rhs) {
  using neq_t = detail::neq_<T, detail::value_location<typename T::value_type>>;
  struct neq_ : neq_t, detail::log {
    using type = neq_t;
    using neq_t::neq_t;
    const detail::terse_<type> _{*this};
  };
  return neq_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator!=(
    const detail::value_location<typename T::value_type>& lhs, const T& rhs) {
  using neq_t = detail::neq_<detail::value_location<typename T::value_type>, T>;
  struct neq_ : neq_t {
    using type = neq_t;
    using neq_t::neq_t;
    const detail::terse_<type> _{*this};
  };
  return neq_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator>(
    const T& lhs, const detail::value_location<typename T::value_type>& rhs) {
  using gt_t = detail::gt_<T, detail::value_location<typename T::value_type>>;
  struct gt_ : gt_t, detail::log {
    using type = gt_t;
    using gt_t::gt_t;
    const detail::terse_<type> _{*this};
  };
  return gt_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator>(
    const detail::value_location<typename T::value_type>& lhs, const T& rhs) {
  using gt_t = detail::gt_<detail::value_location<typename T::value_type>, T>;
  struct gt_ : gt_t, detail::log {
    using type = gt_t;
    using gt_t::gt_t;
    const detail::terse_<type> _{*this};
  };
  return gt_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator>=(
    const T& lhs, const detail::value_location<typename T::value_type>& rhs) {
  using ge_t = detail::ge_<T, detail::value_location<typename T::value_type>>;
  struct ge_ : ge_t, detail::log {
    using type = ge_t;
    using ge_t::ge_t;
    const detail::terse_<type> _{*this};
  };
  return ge_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator>=(
    const detail::value_location<typename T::value_type>& lhs, const T& rhs) {
  using ge_t = detail::ge_<detail::value_location<typename T::value_type>, T>;
  struct ge_ : ge_t, detail::log {
    using type = ge_t;
    using ge_t::ge_t;
    const detail::terse_<type> _{*this};
  };
  return ge_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator<(
    const T& lhs, const detail::value_location<typename T::value_type>& rhs) {
  using lt_t = detail::lt_<T, detail::value_location<typename T::value_type>>;
  struct lt_ : lt_t, detail::log {
    using type = lt_t;
    using lt_t::lt_t;
    const detail::terse_<type> _{*this};
  };
  return lt_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator<(
    const detail::value_location<typename T::value_type>& lhs, const T& rhs) {
  using lt_t = detail::lt_<detail::value_location<typename T::value_type>, T>;
  struct lt_ : lt_t, detail::log {
    using type = lt_t;
    using lt_t::lt_t;
    const detail::terse_<type> _{*this};
  };
  return lt_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator<=(
    const T& lhs, const detail::value_location<typename T::value_type>& rhs) {
  using le_t = detail::le_<T, detail::value_location<typename T::value_type>>;
  struct le_ : le_t, detail::log {
    using type = le_t;
    using le_t::le_t;
    const detail::terse_<type> _{*this};
  };
  return le_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator<=(
    const detail::value_location<typename T::value_type>& lhs, const T& rhs) {
  using le_t = detail::le_<detail::value_location<typename T::value_type>, T>;
  struct le_ : le_t {
    using type = le_t;
    using le_t::le_t;
    const detail::terse_<type> _{*this};
  };
  return le_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
constexpr auto operator and(const TLhs& lhs, const TRhs& rhs) {
  using and_t = detail::and_<typename TLhs::type, typename TRhs::type>;
  struct and_ : and_t, detail::log {
    using type = and_t;
    using and_t::and_t;
    const detail::terse_<type> _{*this};
  };
  return and_{lhs, rhs};
}

template <class TLhs, class TRhs>
  requires type_traits::is_op<TLhs> || type_traits::is_op<TRhs>
constexpr auto operator or(const TLhs& lhs, const TRhs& rhs) {
  using or_t = detail::or_<typename TLhs::type, typename TRhs::type>;
  struct or_ : or_t, detail::log {
    using type = or_t;
    using or_t::or_t;
    const detail::terse_<type> _{*this};
  };
  return or_{lhs, rhs};
}

template <class T>
  requires type_traits::is_op<T>
constexpr auto operator not(const T& t) {
  using not_t = detail::not_<typename T::type>;
  struct not_ : not_t, detail::log {
    using type = not_t;
    using not_t::not_t;
    const detail::terse_<type> _{*this};
  };
  return not_{t};
}

}  // namespace terse
}  // namespace operators

template <class TExpr>
  requires type_traits::is_op<TExpr> ||
           concepts::explicitly_convertible_to<TExpr, bool>
constexpr auto expect(const TExpr& expr,
                      const reflection::source_location& sl =
                          reflection::source_location::current()) {
  return detail::expect_<TExpr>{detail::on<TExpr>(
      events::assertion<TExpr>{.expr = expr, .location = sl})};
}

[[maybe_unused]] inline constexpr auto fatal = detail::fatal{};

#if defined(__cpp_nontype_template_parameter_class)
template <auto Constant>
#else
template <bool Constant>
#endif
constexpr auto constant = Constant;

#if defined(__cpp_exceptions)
template <class TException, class TExpr>
[[nodiscard]] constexpr auto throws(const TExpr& expr) {
  return detail::throws_<TExpr, TException>{expr};
}

template <class TExpr>
[[nodiscard]] constexpr auto throws(const TExpr& expr) {
  return detail::throws_<TExpr>{expr};
}

template <class TExpr>
[[nodiscard]] constexpr auto nothrow(const TExpr& expr) {
  return detail::nothrow_{expr};
}
#endif

#if __has_include(<unistd.h>) and __has_include(<sys/wait.h>)
template <class TExpr>
[[nodiscard]] constexpr auto aborts(const TExpr& expr) {
  return detail::aborts_{expr};
}
#endif

using _b = detail::value<bool>;
using _c = detail::value<char>;
using _sc = detail::value<signed char>;
using _s = detail::value<short>;
using _i = detail::value<int>;
using _l = detail::value<long>;
using _ll = detail::value<long long>;
using _u = detail::value<unsigned>;
using _uc = detail::value<unsigned char>;
using _us = detail::value<unsigned short>;
using _ul = detail::value<unsigned long>;
using _ull = detail::value<unsigned long long>;
using _i8 = detail::value<std::int8_t>;
using _i16 = detail::value<std::int16_t>;
using _i32 = detail::value<std::int32_t>;
using _i64 = detail::value<std::int64_t>;
using _u8 = detail::value<std::uint8_t>;
using _u16 = detail::value<std::uint16_t>;
using _u32 = detail::value<std::uint32_t>;
using _u64 = detail::value<std::uint64_t>;
using _f = detail::value<float>;
using _d = detail::value<double>;
using _ld = detail::value<long double>;

template <class T>
struct _t : detail::value<T> {
  constexpr explicit _t(const T& t) : detail::value<T>{t} {}
};

template <fixed_string suite_name = "unnamed suite">
struct suite {
  reflection::source_location location{};
  std::string_view name = std::string_view(suite_name);
  template <class TSuite>
  constexpr /*explicit(false)*/ suite(TSuite _suite) {
    static_assert(1 == sizeof(_suite));
    detail::on<decltype(+_suite)>(
        events::suite<decltype(+_suite)>{.run = +_suite, .name = name});
  }
};

[[maybe_unused]] inline auto log = detail::log{};
[[maybe_unused]] inline auto that = detail::that_{};
[[maybe_unused]] inline constexpr auto test = [](auto&& name) {
  return detail::test{"test", std::forward<decltype(name)>(name)};
};
[[maybe_unused]] inline constexpr auto should = test;
[[maybe_unused]] inline auto tag = [](const auto& name) {
  return detail::tag{{name}};
};
[[maybe_unused]] inline auto skip = tag("skip");
template <class T = void>
[[maybe_unused]] constexpr auto type = detail::type_<T>();

template <class TLhs, class TRhs>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto eq(const TLhs& lhs, const TRhs& rhs) {
  return detail::eq_{detail::comparison_arg<TRhs>(lhs),
                     detail::comparison_arg<TLhs>(rhs)};
}
template <class TLhs, class TRhs, class TEpsilon>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto approx(const TLhs& lhs, const TRhs& rhs,
                                    const TEpsilon& epsilon) {
  return detail::approx_{lhs, rhs, epsilon};
}
template <class TLhs, class TRhs>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto neq(const TLhs& lhs, const TRhs& rhs) {
  return detail::neq_{detail::comparison_arg<TRhs>(lhs),
                      detail::comparison_arg<TLhs>(rhs)};
}
template <class TLhs, class TRhs>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto gt(const TLhs& lhs, const TRhs& rhs) {
  return detail::gt_{detail::comparison_arg<TRhs>(lhs),
                     detail::comparison_arg<TLhs>(rhs)};
}
template <class TLhs, class TRhs>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto ge(const TLhs& lhs, const TRhs& rhs) {
  return detail::ge_{detail::comparison_arg<TRhs>(lhs),
                     detail::comparison_arg<TLhs>(rhs)};
}
template <class TLhs, class TRhs>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto lt(const TLhs& lhs, const TRhs& rhs) {
  return detail::lt_{detail::comparison_arg<TRhs>(lhs),
                     detail::comparison_arg<TLhs>(rhs)};
}
template <class TLhs, class TRhs>
  requires type_traits::is_stream_insertable_v<TLhs> &&
           type_traits::is_stream_insertable_v<TRhs>
[[nodiscard]] constexpr auto le(const TLhs& lhs, const TRhs& rhs) {
  return detail::le_{detail::comparison_arg<TRhs>(lhs),
                     detail::comparison_arg<TLhs>(rhs)};
}

template <class T>
[[nodiscard]] constexpr auto mut(const T& t) noexcept -> T& {
  return const_cast<T&>(t);
}

namespace bdd {
[[maybe_unused]] inline constexpr auto feature = [](auto&& name) {
  return detail::test{"feature", std::forward<decltype(name)>(name)};
};
[[maybe_unused]] inline constexpr auto scenario = [](auto&& name) {
  return detail::test{"scenario", std::forward<decltype(name)>(name)};
};
[[maybe_unused]] inline constexpr auto given = [](auto&& name) {
  return detail::test{"given", std::forward<decltype(name)>(name)};
};
[[maybe_unused]] inline constexpr auto when = [](auto&& name) {
  return detail::test{"when", std::forward<decltype(name)>(name)};
};
[[maybe_unused]] inline constexpr auto then = [](auto&& name) {
  return detail::test{"then", std::forward<decltype(name)>(name)};
};

/**
 * Gherkin - https://cucumber.io/docs/gherkin/reference (English keywords)
 */
namespace gherkin {
/// Doc String step argument, passed as the last argument of a step definition
struct doc_string {
  std::string content{};
  std::string content_type{};
};

/// Data Table step argument, passed as the last argument of a step definition
struct table {
  using row_t = std::vector<std::string>;

  [[nodiscard]] auto empty() const -> bool { return std::empty(rows); }
  [[nodiscard]] auto size() const -> std::size_t { return std::size(rows); }
  [[nodiscard]] auto operator[](std::size_t index) const -> const row_t& {
    return rows[index];
  }
  [[nodiscard]] auto begin() const { return std::cbegin(rows); }
  [[nodiscard]] auto end() const { return std::cend(rows); }

  std::vector<row_t> rows{};
};

namespace ast {
/// `And`, `But` and `*` take the type of the preceding step
enum class step_type { unknown, given, when, then };

struct step {
  std::size_t line{};
  std::string keyword{};
  step_type type{};
  std::string text{};
  std::optional<gherkin::doc_string> doc{};
  std::optional<gherkin::table> data{};
};

struct examples {
  std::size_t line{};
  std::vector<std::string> tags{};
  std::string keyword{};
  std::string name{};
  std::string description{};
  gherkin::table data{};  /// first row is the header
};

struct background {
  std::size_t line{};
  std::string name{};
  std::string description{};
  std::vector<step> steps{};
};

struct scenario {
  std::size_t line{};
  std::vector<std::string> tags{};
  std::string keyword{};
  std::string name{};
  std::string description{};
  std::vector<step> steps{};
  std::vector<ast::examples> examples{};
};

struct rule {
  std::size_t line{};
  std::vector<std::string> tags{};
  std::string name{};
  std::string description{};
  std::optional<ast::background> background{};
  std::vector<scenario> scenarios{};
};

struct feature {
  std::size_t line{};
  std::vector<std::string> tags{};
  std::string name{};
  std::string description{};
  std::optional<ast::background> background{};
  std::vector<scenario> scenarios{};  /// scenarios outside of any rule
  std::vector<rule> rules{};
};

struct error {
  std::size_t line{};
  std::string message{};
};

struct document {
  std::optional<ast::feature> feature{};
  std::vector<error> errors{};
};
}  // namespace ast

/// Runnable scenario: background steps prepended, outline row substituted,
/// tags inherited
struct pickle {
  std::size_t line{};
  std::string feature{};
  std::optional<std::string> rule{};
  std::string keyword{};
  std::string name{};
  std::vector<std::string> tags{};
  std::vector<ast::step> steps{};
};

class parser {
  static constexpr std::string_view whitespace = " \t\r\v\f";
  static constexpr std::string_view quotes = "\"\"\"";
  static constexpr std::string_view backticks = "```";

 public:
  [[nodiscard]] auto parse(std::string_view text) -> ast::document {
    if (text.starts_with("\xEF\xBB\xBF")) {
      text.remove_prefix(3);  /// UTF-8 byte order mark
    }

    for (std::size_t first{};;) {
      const auto last = text.find('\n', first);
      ++line_;
      on_line(text.substr(
          first, last == std::string_view::npos ? last : last - first));
      if (last == std::string_view::npos) {
        break;
      }
      first = last + 1;
    }

    if (doc_string_) {
      error(opened_, "unterminated Doc String");
    }
    reject_tags();
    close();

    std::stable_sort(
        std::begin(document_.errors), std::end(document_.errors),
        [](const auto& lhs, const auto& rhs) { return lhs.line < rhs.line; });

    return std::move(document_);
  }

 private:
  [[nodiscard]] static auto trim(std::string_view str) -> std::string_view {
    const auto first = str.find_first_not_of(whitespace);
    if (first == std::string_view::npos) {
      return {};
    }
    return str.substr(first, str.find_last_not_of(whitespace) - first + 1);
  }

  [[nodiscard]] static auto title(std::string_view line,
                                  std::string_view keyword)
      -> std::optional<std::string_view> {
    if (line.starts_with(keyword) and std::size(line) > std::size(keyword) and
        line[std::size(keyword)] == ':') {
      return trim(line.substr(std::size(keyword) + 1));
    }
    return {};
  }

  [[nodiscard]] static auto unescape(std::string_view cell) -> std::string {
    std::string result{};
    for (std::size_t i{}; i < std::size(cell); ++i) {
      if (cell[i] == '\\' and i + 1 < std::size(cell)) {
        const auto next = cell[i + 1];
        if (next == 'n' or next == '|' or next == '\\') {
          result += next == 'n' ? '\n' : next;
          ++i;
          continue;
        }
      }
      result += cell[i];
    }
    return result;
  }

  [[nodiscard]] static auto cells(std::string_view line, table::row_t& row)
      -> bool {
    std::size_t first{1};
    for (auto i = first; i < std::size(line); ++i) {
      if (line[i] == '\\') {
        ++i;
      } else if (line[i] == '|') {
        row.push_back(unescape(trim(line.substr(first, i - first))));
        first = i + 1;
      }
    }
    return first == std::size(line) and not std::empty(row);
  }

  auto error(std::size_t line, std::string message) -> void {
    document_.errors.push_back({line, std::move(message)});
  }

  auto reject_tags() -> void {
    if (not std::empty(tags_)) {
      error(tags_line_,
            "tags must be followed by Feature, Rule, Scenario, Scenario "
            "Outline or Examples");
      tags_.clear();
    }
  }

  [[nodiscard]] auto take_tags() { return std::exchange(tags_, {}); }

  auto describe(std::string* description) -> void {
    description_ = description;
    blank_ = {};
  }

  /// leaves the current Background/Scenario
  auto close() -> void {
    if (scenario_ and outline_ and std::empty(scenario_->examples)) {
      error(scenario_->line,
            "Scenario Outline must contain one or more Examples");
    }
    scenario_ = {};
    examples_ = {};
    steps_ = {};
    step_ = {};
    describe({});
  }

  auto on_line(std::string_view raw) -> void {
    if (doc_string_) {
      return on_doc_string_line(raw);
    }

    const auto line = trim(raw);
    if (std::empty(line)) {
      blank_ += description_ and not std::empty(*description_);
      return;
    }
    if (line.front() == '#') {
      return;
    }
    if (line.front() == '@') {
      return on_tags(line);
    }
    if (const auto name = title(line, "Feature")) {
      return on_feature(*name);
    }
    if (not document_.feature) {
      if (not std::exchange(missing_feature_, true)) {
        error(line_, "expected 'Feature:'");
      }
      return;
    }
    if (const auto name = title(line, "Rule")) {
      return on_rule(*name);
    }
    if (const auto name = title(line, "Background")) {
      return on_background(*name);
    }
    for (const std::string_view keyword : {"Example", "Scenario"}) {
      if (const auto name = title(line, keyword)) {
        return on_scenario(keyword, *name, false);
      }
    }
    for (const std::string_view keyword :
         {"Scenario Outline", "Scenario Template"}) {
      if (const auto name = title(line, keyword)) {
        return on_scenario(keyword, *name, true);
      }
    }
    for (const std::string_view keyword : {"Examples", "Scenarios"}) {
      if (const auto name = title(line, keyword)) {
        return on_examples(keyword, *name);
      }
    }
    if (line.front() == '|') {
      return on_row(line);
    }
    if (line.starts_with(quotes) or line.starts_with(backticks)) {
      return on_doc_string(raw, line);
    }
    for (const std::string_view keyword :
         {"Given", "When", "Then", "And", "But", "*"}) {
      if (line.starts_with(keyword) and std::size(line) > std::size(keyword) and
          (line[std::size(keyword)] == ' ' or
           line[std::size(keyword)] == '\t')) {
        return on_step(keyword, trim(line.substr(std::size(keyword))));
      }
    }
    on_other(line);
  }

  auto on_tags(std::string_view line) -> void {
    if (std::empty(tags_)) {
      tags_line_ = line_;
    }
    for (auto first = line.find_first_not_of(whitespace);
         first != std::string_view::npos;
         first = line.find_first_not_of(whitespace, first)) {
      const auto last = math::min_value(line.find_first_of(whitespace, first),
                                        std::size(line));
      const auto word = line.substr(first, last - first);
      if (word.front() == '#') {
        break;
      }
      if (word.front() != '@' or std::size(word) == 1) {
        error(line_, "invalid tag '" + std::string{word} + "'");
      } else {
        tags_.emplace_back(word.substr(1));
      }
      first = last;
    }
  }

  auto on_feature(std::string_view name) -> void {
    if (document_.feature) {
      tags_.clear();
      return error(line_, "only one Feature is allowed per document");
    }
    auto& added = document_.feature.emplace();
    added.line = line_;
    added.tags = take_tags();
    added.name = name;
    describe(&added.description);
  }

  auto on_rule(std::string_view name) -> void {
    close();
    rule_ = &document_.feature->rules.emplace_back();
    rule_->line = line_;
    rule_->tags = take_tags();
    rule_->name = name;
    describe(&rule_->description);
  }

  auto on_background(std::string_view name) -> void {
    reject_tags();
    close();
    auto& target = rule_ ? rule_->background : document_.feature->background;
    const auto& scenarios =
        rule_ ? rule_->scenarios : document_.feature->scenarios;
    if (target) {
      error(line_, "only one Background is allowed per Feature or Rule");
    } else if (not std::empty(scenarios)) {
      error(line_, "Background must be placed before the first Scenario");
    } else {
      target.emplace();
      target->line = line_;
      target->name = name;
      steps_ = &target->steps;
      return describe(&target->description);
    }
    ignored_steps_.clear();
    steps_ = &ignored_steps_;
  }

  auto on_scenario(std::string_view keyword, std::string_view name,
                   bool outline) -> void {
    close();
    scenario_ = &(rule_ ? rule_->scenarios : document_.feature->scenarios)
                     .emplace_back();
    scenario_->line = line_;
    scenario_->tags = take_tags();
    scenario_->keyword = keyword;
    scenario_->name = name;
    outline_ = outline;
    steps_ = &scenario_->steps;
    describe(&scenario_->description);
  }

  auto on_examples(std::string_view keyword, std::string_view name) -> void {
    if (not scenario_) {
      tags_.clear();
      return error(line_, "Examples must follow the steps of a Scenario");
    }
    examples_ = &scenario_->examples.emplace_back();
    examples_->line = line_;
    examples_->tags = take_tags();
    examples_->keyword = keyword;
    examples_->name = name;
    steps_ = {};
    step_ = {};
    describe(&examples_->description);
  }

  auto on_step(std::string_view keyword, std::string_view text) -> void {
    if (not steps_) {
      reject_tags();
      return error(line_,
                   "steps are only allowed in Background, Scenario or "
                   "Scenario Outline");
    }
    reject_tags();
    describe({});
    const auto type = keyword == "Given"    ? ast::step_type::given
                      : keyword == "When"   ? ast::step_type::when
                      : keyword == "Then"   ? ast::step_type::then
                      : std::empty(*steps_) ? ast::step_type::unknown
                                            : steps_->back().type;
    step_ = &steps_->emplace_back();
    step_->line = line_;
    step_->keyword = keyword;
    step_->type = type;
    step_->text = text;
  }

  auto on_row(std::string_view line) -> void {
    if (not examples_ and not step_) {
      if (description_) {
        return on_other(line);
      }
      reject_tags();
      return error(line_, "table row must follow a step or Examples");
    }
    reject_tags();
    describe({});
    if (step_ and step_->doc) {
      return error(line_, "a step takes either a Doc String or a Data Table");
    }
    auto& target = examples_     ? examples_->data
                   : step_->data ? *step_->data
                                 : step_->data.emplace();
    table::row_t row{};
    if (not cells(line, row)) {
      return error(line_, "table row must be delimited by '|'");
    }
    if (not std::empty(target.rows) and
        std::size(row) != std::size(target.rows.front())) {
      return error(line_, "inconsistent number of cells in the table row");
    }
    target.rows.push_back(std::move(row));
  }

  auto on_doc_string(std::string_view raw, std::string_view line) -> void {
    if (not step_ and description_) {
      return on_other(line);
    }
    reject_tags();
    describe({});
    ignored_doc_string_ = {};
    doc_string_ = &ignored_doc_string_;
    if (not step_) {
      error(line_, "Doc String must follow a step");
    } else if (step_->doc or step_->data) {
      error(line_, "a step takes either a Doc String or a Data Table");
    } else {
      doc_string_ = &step_->doc.emplace();
    }
    doc_string_->content_type = trim(line.substr(std::size(quotes)));
    separator_ = line.substr(0, std::size(quotes));
    indent_ = raw.find_first_not_of(" \t");
    opened_ = line_;
    first_ = true;
  }

  auto on_doc_string_line(std::string_view raw) -> void {
    if (trim(raw) == separator_) {
      doc_string_ = {};
      return;
    }
    if (not std::empty(raw) and raw.back() == '\r') {
      raw.remove_suffix(1);
    }
    /// dedent according to the opening delimiter
    raw.remove_prefix(math::min_value(
        indent_,
        math::min_value(raw.find_first_not_of(" \t"), std::size(raw))));

    if (not std::exchange(first_, false)) {
      doc_string_->content += '\n';
    }
    const std::string_view escaped =
        separator_ == quotes ? "\\\"\\\"\\\"" : "\\`\\`\\`";
    for (auto first = raw.find(escaped);; first = raw.find(escaped)) {
      doc_string_->content += raw.substr(0, first);
      if (first == std::string_view::npos) {
        break;
      }
      doc_string_->content += separator_;
      raw.remove_prefix(first + std::size(escaped));
    }
  }

  auto on_other(std::string_view line) -> void {
    reject_tags();
    if (not description_) {
      return error(line_, "unexpected '" + std::string{line} + "'");
    }
    if (not std::empty(*description_)) {
      description_->append(blank_ + 1, '\n');
    }
    description_->append(line);
    blank_ = {};
  }

  ast::document document_{};
  std::size_t line_{};
  bool missing_feature_{};

  std::vector<std::string> tags_{};
  std::size_t tags_line_{};

  std::string* description_{};
  std::size_t blank_{};

  ast::rule* rule_{};
  ast::scenario* scenario_{};
  bool outline_{};
  ast::examples* examples_{};
  std::vector<ast::step>* steps_{};
  ast::step* step_{};
  std::vector<ast::step> ignored_steps_{};

  doc_string* doc_string_{};
  doc_string ignored_doc_string_{};
  std::string_view separator_{};
  std::size_t indent_{};
  std::size_t opened_{};
  bool first_{};
};

/// Parses a Gherkin document; syntax errors are reported in `errors`
[[nodiscard]] inline auto parse(std::string_view text) -> ast::document {
  return parser{}.parse(text);
}

/// Compiles a feature into runnable scenarios
[[nodiscard]] inline auto compile(const ast::feature& source)
    -> std::vector<pickle> {
  using row_t = table::row_t;

  const auto substitute = [](std::string_view text, const row_t& header,
                             const row_t& values) {
    std::string result{};
    for (std::size_t i{}; i < std::size(text);) {
      if (text[i] == '<') {
        if (const auto last = text.find('>', i + 1);
            last != std::string_view::npos) {
          const auto index = static_cast<std::size_t>(
              std::find(std::cbegin(header), std::cend(header),
                        text.substr(i + 1, last - i - 1)) -
              std::cbegin(header));
          if (index < std::size(header) and index < std::size(values)) {
            result += values[index];
            i = last + 1;
            continue;
          }
        }
      }
      result += text[i++];
    }
    return result;
  };

  const auto append = [](auto& to, const auto& from) {
    to.insert(std::end(to), std::cbegin(from), std::cend(from));
  };

  std::vector<pickle> pickles{};

  const auto add = [&](const ast::rule* rule, const ast::scenario& item) {
    pickle base{};
    base.line = item.line;
    base.feature = source.name;
    base.keyword = item.keyword;
    base.name = item.name;
    append(base.tags, source.tags);
    if (rule) {
      base.rule = rule->name;
      append(base.tags, rule->tags);
    }
    append(base.tags, item.tags);
    if (not std::empty(item.steps)) {
      if (source.background) {
        append(base.steps, source.background->steps);
      }
      if (rule and rule->background) {
        append(base.steps, rule->background->steps);
      }
    }

    if (std::empty(item.examples)) {
      append(base.steps, item.steps);
      pickles.push_back(std::move(base));
      return;
    }

    for (const auto& block : item.examples) {
      for (std::size_t row{1}; row < std::size(block.data.rows); ++row) {
        const auto& header = block.data.rows.front();
        const auto& values = block.data.rows[row];
        auto current = base;
        current.name = substitute(item.name, header, values);
        append(current.tags, block.tags);
        for (auto step : item.steps) {
          step.text = substitute(step.text, header, values);
          if (step.doc) {
            step.doc->content = substitute(step.doc->content, header, values);
            step.doc->content_type =
                substitute(step.doc->content_type, header, values);
          }
          if (step.data) {
            for (auto& cells : step.data->rows) {
              for (auto& cell : cells) {
                cell = substitute(cell, header, values);
              }
            }
          }
          current.steps.push_back(std::move(step));
        }
        pickles.push_back(std::move(current));
      }
    }
  };

  for (const auto& item : source.scenarios) {
    add(nullptr, item);
  }
  for (const auto& rule : source.rules) {
    for (const auto& item : rule.scenarios) {
      add(&rule, item);
    }
  }

  return pickles;
}

/// Feature file given on the command line with `--feature <filename>`, empty
/// if there is none. The command line is parsed when the test suites are run,
/// see `cfg<>.run({.argc = argc, .argv = argv})`
[[nodiscard]] inline auto feature_file() -> const std::string& {
  return detail::cfg::feature_filename;
}

class steps {
  enum class level { feature, rule, scenario, step };

  /// Feature, Rule or Scenario header or a step of the running scenario
  struct item {
    std::string title{};
    std::string text{};
    std::size_t line{};
    ast::step_type keyword{};
    const ast::step* step{};
  };

  struct header {
    item value{};
    bool present{};  /// part of the running scenario
    bool defined{};  /// there is a definition of that level
    bool entered{};  /// there is a definition which matched
  };

  using steps_t = void (*)(steps&);
  using call_t = utility::function<void(const item&)>;

  struct definition_t {
    ast::step_type keyword{};
    std::string pattern{};
    call_t call;
  };

  /// step definitions live as long as the definition which registered them
  struct scope {
    explicit scope(steps& self)
        : self_{self}, size_{std::size(self.definitions_)} {}
    scope(const scope&) = delete;
    auto operator=(const scope&) -> scope& = delete;
    ~scope() {
      while (std::size(self_.definitions_) > size_) {
        self_.definitions_.pop_back();
      }
    }

    steps& self_;
    std::size_t size_{};
  };

  /// braced initialization evaluates the arguments in order
  struct invoker {
    template <class TExpr, class... TArgs>
    explicit invoker(const TExpr& expr, TArgs&&... args) {
      expr(static_cast<TArgs&&>(args)...);
    }
  };

  class definition {
   public:
    definition(steps& self, level type, ast::step_type keyword,
               const std::string& pattern)
        : steps_{self}, type_{type}, keyword_{keyword}, pattern_{pattern} {}

    template <class TExpr>
    auto operator=(const TExpr& expr) -> void {
      using args_t = typename type_traits::function_traits<TExpr>::args;

      if (type_ == level::step) {
        steps_.definitions_.push_back(
            {keyword_, pattern_,
             call_t{[expr, pattern = pattern_](const item& current) {
               call(expr, pattern, current, args_t{});
             }}});
        return steps_.next();
      }

      /// Feature, Rule and Scenario definitions are optional
      auto& current = steps_.headers_[static_cast<std::size_t>(type_)];
      current.defined = true;
      if (current.present and matches(pattern_, current.value.text)) {
        current.entered = true;
        const scope guard{steps_};
        call(expr, pattern_, current.value, args_t{});
      }
    }

   private:
    template <class T>
    static constexpr auto is_argument_v =
        std::is_same_v<T, table> or std::is_same_v<T, doc_string>;

    template <class TExpr, class... TArgs>
    static auto call(const TExpr& expr, const std::string& pattern,
                     const item& current, type_traits::list<TArgs...>) -> void {
      const auto values = utility::match(pattern, current.text);
      const auto expected =
          (std::size_t{} + ... +
           std::size_t{not is_argument_v<std::remove_cvref_t<TArgs>>});
      const auto expects = [](const bool expected_argument, const bool argument,
                              const std::string_view name) {
        if (expected_argument == argument) {
          return std::string{};
        }
        return (expected_argument ? "definition expects a "
                                  : "definition does not accept the ") +
               std::string{name};
      };

      auto message =
          std::size(values) < expected
              ? "definition takes more values than '" + pattern + "' captures"
              : std::string{};
      if (std::empty(message)) {
        message = expects(
            (false or ... or std::is_same_v<std::remove_cvref_t<TArgs>, table>),
            current.step and current.step->data, "Data Table");
      }
      if (std::empty(message)) {
        message =
            expects((false or ... or
                     std::is_same_v<std::remove_cvref_t<TArgs>, doc_string>),
                    current.step and current.step->doc, "Doc String");
      }

      typename type_traits::identity<detail::log, TExpr>::type{}
          << current.title;
      if (not std::empty(message)) {
        return fail<TExpr>(current.line,
                           message + " in '" + current.title + "'");
      }

      [[maybe_unused]] std::size_t i{};
      invoker{expr, convert<std::remove_cvref_t<TArgs>>(current, values, i)...};
    }

    template <class T>
    [[nodiscard]] static auto convert(const item& current,
                                      const std::vector<std::string>& values,
                                      std::size_t& i) -> decltype(auto) {
      if constexpr (std::is_same_v<T, table>) {
        return (*current.step->data);
      } else if constexpr (std::is_same_v<T, doc_string>) {
        return (*current.step->doc);
      } else {
        return lexical_cast<T>(values[i++]);
      }
    }

    template <class T>
    [[nodiscard]] static auto lexical_cast(const std::string& str) {
      T t{};
      std::istringstream iss{};
      iss.str(str);
      if constexpr (std::is_same_v<T, std::string>) {
        t = iss.str();
      } else {
        iss >> t;
      }
      return t;
    }

    steps& steps_;
    level type_{};
    ast::step_type keyword_{};
    std::string pattern_{};
  };

 public:
  template <class TSteps>
  constexpr /*explicit(false)*/ steps(const TSteps& _steps) : steps_{_steps} {}

  template <class TGherkin>
  auto operator|(const TGherkin& gherkin) {
    const std::string text(gherkin);
    auto document = parse(text);
    auto scenarios =
        document.feature ? compile(*document.feature) : std::vector<pickle>{};
    if (not document.feature and std::empty(document.errors)) {
      document.errors.push_back({1, "expected 'Feature:'"});
    }

    /// tests of the scenarios which share a name are numbered
    std::vector<std::string> names{};
    for (const auto& current : scenarios) {
      const auto count = [&](const auto last) {
        return std::count_if(
            std::cbegin(scenarios), last,
            [&](const auto& other) { return other.name == current.name; });
      };
      names.push_back(current.name);
      if (count(std::cend(scenarios)) > 1) {
        const auto index = static_cast<std::ptrdiff_t>(std::size(names));
        names.back() +=
            " (" + std::to_string(count(std::cbegin(scenarios) + index)) + ")";
      }
    }

    return [this, errors = std::move(document.errors),
            pickles = std::move(scenarios), names = std::move(names)] {
      for (const auto& error : errors) {
        fail<TGherkin>(error.line, error.message);
      }
      if (not std::empty(errors)) {
        return;
      }
      for (std::size_t index{}; index < std::size(pickles); ++index) {
        const auto& current = pickles[index];
        detail::test nested{"scenario", names[index]};
        if (std::find(std::cbegin(current.tags), std::cend(current.tags),
                      "skip") != std::cend(current.tags)) {
          nested.tag.emplace_back("skip");
        }
        nested = [this, &current] { run<TGherkin>(current); };
      }
    };
  }

  auto feature(const std::string& pattern) {
    return definition{*this, level::feature, ast::step_type::unknown, pattern};
  }
  auto rule(const std::string& pattern) {
    return definition{*this, level::rule, ast::step_type::unknown, pattern};
  }
  auto scenario(const std::string& pattern) {
    return definition{*this, level::scenario, ast::step_type::unknown, pattern};
  }
  auto given(const std::string& pattern) {
    return definition{*this, level::step, ast::step_type::given, pattern};
  }
  auto when(const std::string& pattern) {
    return definition{*this, level::step, ast::step_type::when, pattern};
  }
  auto then(const std::string& pattern) {
    return definition{*this, level::step, ast::step_type::then, pattern};
  }
  /// keyword agnostic step
  auto step(const std::string& pattern) {
    return definition{*this, level::step, ast::step_type::unknown, pattern};
  }

 private:
  /// Everything which emits an event depends on a template parameter, so that
  /// including the header does not instantiate cfg<override> and it can still
  /// be specialized
  template <class T>
  static auto fail(std::size_t line, const std::string& message) -> void {
    expect(typename type_traits::identity<bool, T>::type{})
        << "gherkin:" + std::to_string(line) + ": " + message;
  }

  [[nodiscard]] static auto matches(const std::string& pattern,
                                    const std::string& text) -> bool {
    return utility::is_match(text, pattern) or
           not std::empty(utility::match(pattern, text));
  }

  template <class T>
  auto run(const pickle& current) -> void {
    const auto set = [this, &current](const level type,
                                      const std::string_view keyword,
                                      const std::string& name) {
      headers_[static_cast<std::size_t>(type)] = {
          {std::string{keyword} + ": " + name, name, current.line,
           ast::step_type::unknown, nullptr},
          true,
          false,
          false};
    };

    headers_ = {};
    set(level::feature, "Feature", current.feature);
    if (current.rule) {
      set(level::rule, "Rule", *current.rule);
    }
    set(level::scenario, current.keyword, current.name);

    items_.clear();
    for (const auto& _step : current.steps) {
      items_.push_back({_step.keyword + " " + _step.text, _step.text,
                        _step.line, _step.type, &_step});
    }
    position_ = {};
    definitions_.clear();

    steps_(*this);

    if (position_ < std::size(items_)) {
      for (const auto& [value, present, defined, entered] : headers_) {
        if (present and defined and not entered) {
          return fail<T>(value.line,
                         "no definition matches '" + value.title + "'");
        }
      }
      fail<T>(items_[position_].line,
              "undefined step '" + items_[position_].title + "'");
    }
  }

  /// runs the pending steps for as long as there are definitions for them
  auto next() -> void {
    while (position_ < std::size(items_)) {
      const auto& current = items_[position_];
      const auto index = find(current);
      if (index == std::size(definitions_)) {
        break;
      }
      ++position_;
      const scope guard{*this};
      definitions_[index].call(current);
    }
  }

  /// keywords are not taken into account when looking for a step definition
  /// unless there are multiple definitions which match
  [[nodiscard]] auto find(const item& current) const -> std::size_t {
    auto found = std::size(definitions_);
    for (auto index = found; index-- > 0;) {
      if (not matches(definitions_[index].pattern, current.text)) {
        continue;
      }
      if (definitions_[index].keyword == current.keyword) {
        return index;
      }
      if (found == std::size(definitions_)) {
        found = index;
      }
    }
    return found;
  }

  steps_t steps_{};
  std::array<header, 3> headers_{};
  std::vector<item> items_{};
  std::vector<definition_t> definitions_{};
  std::size_t position_{};
};
}  // namespace gherkin
}  // namespace bdd

namespace spec {
[[maybe_unused]] inline constexpr auto describe = [](auto&& name) {
  return detail::test{"describe", std::forward<decltype(name)>(name)};
};
[[maybe_unused]] inline constexpr auto it = [](auto&& name) {
  return detail::test{"it", std::forward<decltype(name)>(name)};
};
}  // namespace spec

using literals::operator""_test;

using literals::operator""_b;
using literals::operator""_i;
using literals::operator""_s;
using literals::operator""_c;
using literals::operator""_sc;
using literals::operator""_l;
using literals::operator""_ll;
using literals::operator""_u;
using literals::operator""_uc;
using literals::operator""_us;
using literals::operator""_ul;
using literals::operator""_i8;
using literals::operator""_i16;
using literals::operator""_i32;
using literals::operator""_i64;
using literals::operator""_u8;
using literals::operator""_u16;
using literals::operator""_u32;
using literals::operator""_u64;
using literals::operator""_f;
using literals::operator""_d;
using literals::operator""_ld;
using literals::operator""_ull;

using operators::operator==;
using operators::operator!=;
using operators::operator>;
using operators::operator>=;
using operators::operator<;
using operators::operator<=;
using operators::operator and;
using operators::operator or;
using operators::operator not;
using operators::operator|;
using operators::operator/;
using operators::operator>>;
}  // namespace boost::inline ext::ut::inline v2_3_1

#if (defined(__GNUC__) || defined(__clang__) || defined(__INTEL_COMPILER)) && \
    !defined(__EMSCRIPTEN__) && !defined(__APPLE__)
__attribute__((constructor(101))) inline void cmd_line_args(
    int argc, const char* argv[]) {
  ::boost::ut::detail::cfg::largc = argc;
  ::boost::ut::detail::cfg::largv = argv;
}
#else
// For MSVC, largc/largv are initialized with __argc/__argv
#endif

#if defined(_MSC_VER)
#pragma pop_macro("min")
#pragma pop_macro("max")
#endif

#endif
