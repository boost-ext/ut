#
# Copyright (c) 2019-2020 Kris Jusiak (kris at jusiak dot net)
#
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
#
find_program(BOOST_UT_MEMORYCHECK_COMMAND valgrind QUIET)

function(example file target)
  add_executable(boost_ut_${target} ${file}.cpp)
  if(BOOST_UT_ENABLE_MEMCHECK AND BOOST_UT_MEMORYCHECK_COMMAND)
    ut_add_custom_command_or_test(
      TARGET
      boost_ut_${target}
      COMMAND
      ${BOOST_UT_MEMORYCHECK_COMMAND}
      --leak-check=full
      --error-exitcode=1
      ./boost_ut_${target}
      ${ARGN}
    )
  else()
    ut_add_custom_command_or_test(TARGET boost_ut_${target} COMMAND boost_ut_${target} ${ARGN})
  endif()
endfunction()

# Define a test program to detect libstdc++.
# When https://gitlab.kitware.com/cmake/cmake/-/work_items/20851 is complete,
# simply read CMAKE_CXX_STANDARD_LIBRARY variable
include(CheckCXXSourceCompiles)
check_cxx_source_compiles(
  [[
  #include <version>
  #ifndef __GLIBCXX__
    #error "not libstdc++"
  #endif
  int main(){}
  ]]
  using_glibcxx
)

example(cfg/printer printer)
example(cfg/runner runner)
example(cfg/reporter reporter)

if(using_glibcxx)
  # parallel_runner uses <execution>, for which libstdc++ requires TBB
  find_package(TBB QUIET)
  if(TBB_FOUND)
    example(cfg/parallel_runner parallel_runner)
    target_link_libraries(boost_ut_parallel_runner PRIVATE TBB::tbb)
  else()
    message(AUTHOR_WARNING "Disabling example/parallel_runner, as it requires TBB when using libstdc++, " "but TBB could not be found")
  endif()
else()
  example(cfg/parallel_runner parallel_runner)
endif()

if(NOT WIN32 AND NOT CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
  example(abort abort)
endif()

example(attr attr)
example(BDD BDD)
example(benchmark benchmark)
example(cli cli_pass "cli.pass")
example(cli cli_pass_no_colors "cli.pass" "0" "1")
example(cli cli_pass_dry_run "cli.pass" "1" "1")
example(cli cli_pass_not_dry_run "cli.pass" "1" "0")
example(cli cli_all_dry_run "\\*" "1" "1")
example(cli cli_fail_dry_run "cli.fail" "1" "1")
example(exception exception)
example(expect expect)
example(fatal fatal)
example(filter filter)

if(NOT WIN32 AND "${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang")
  example(gherkin gherkin)
  if(NOT CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
    example(gherkin gherkin_feature --feature "${CMAKE_CURRENT_SOURCE_DIR}/gherkin.feature")
  endif()
endif()

example(hello_world hello_world)
example(log log)
example(macro macro)
example(main main '')
example(minimal minimal)
example(mut mut)
example(matcher matcher)

if(NOT "${CMAKE_CXX_COMPILER_ID}" MATCHES "AppleClang")
  example(parameterized parameterized)
endif()

example(run run)
example(run_report run_report)
example(section section)
example(should should)
example(skip skip)
example(sl sl)
example(spec spec)
example(suite suite)
example(tag tag)
example(terse terse)
example(test _test)
example(tmp tmp)
example(tuple tuple)
example(using using)

if(TARGET Boost::ut_module)
  example(module module)
  target_compile_features(boost_ut_module PRIVATE cxx_std_23)
  target_link_libraries(boost_ut_module PRIVATE Boost::ut_module)
  set_target_properties(boost_ut_module PROPERTIES CXX_SCAN_FOR_MODULES ON)
endif()
