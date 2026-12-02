# Standard stuff

.SUFFIXES:

MAKEFLAGS+= --no-builtin-rules          # Disable the built-in implicit rules.
MAKEFLAGS+= --no-builtin-variables      # Disable the built-in variable settings.
MAKEFLAGS+= --warn-undefined-variables  # Warn when an undefined variable is referenced.

export hostSystemName=$(shell uname)
export GCOV=llvm-cov gcov
export CPM_USE_LOCAL_PACKAGES=YES

ifeq (${hostSystemName},Darwin)
  export LLVM_PREFIX:=$(shell brew --prefix llvm)
  export LLVM_DIR?=$(shell realpath ${LLVM_PREFIX})
  export PATH:=${LLVM_DIR}/bin:${PATH}
  export CC:=clang
  export CXX:=clang++

  ### to test g++-16:
  export CC:=gcc-16
  export CXX:=g++-16
  export CXXFLAGS:=-stdlib=libstdc++
else ifeq (${hostSystemName},Linux)
  export LLVM_DIR?=/usr/lib/llvm-23
  export PATH:=${LLVM_DIR}/bin:${PATH}
  export CXX:=clang++-23
endif

export CMAKE_PREFIX_PATH:=$(CURDIR)/stagedir:${CMAKE_PREFIX_PATH}
PRESET?=release
IMAGE?=ghcr.io/bemanproject/infra-containers-gcc:trunk

_build_path:=build/$(PRESET)

.PHONY: all ctest check distclean format dockerbuild

# default target rule
all: .init compile_commands.json ## Make all with cmake workflow preset
	ninja -C $(_build_path) -k 199

.init: # CMakeUserPresets.json CMakePresets.json CMakeLists.txt ## Configure cmake preset in VERBOSE mode
	cmake --version
	cmake -B $(_build_path) -G Ninja -S . \
		-D BOOST_UT_DISABLE_MODULE=NO \
		-D BOOST_UT_ENABLE_RUN_AFTER_BUILD=NO \
		-D CMAKE_BUILD_TYPE=Release \
		-D CMAKE_CXX_STANDARD=26 \
		-D CMAKE_SKIP_TEST_ALL_DEPENDENCY=NO \
		-D CMAKE_SKIP_INSTALL_ALL_DEPENDENCY=YES \
		--fresh --log-level=VERBOSE
	touch $@

check: .init compile_commands.json ## Run clang-tidy on examples
	run-clang-tidy examples

.PHONY: compile_commands.json
compile_commands.json: $(_build_path)/compile_commands.json
	if [ "X$(shell readlink compile_commands.json)" != "X$(_build_path)/compile_commands.json" ] ; then \
		ln -fs $< $@; \
	fi

CMakeUserPresets.json:: cmake/CMakeUserPresets.json
	-ln -fs $< $@

test_installed_version: # TODO: gmake install
	cmake -B build/$@ -G Ninja -S test \
		-D TEST_INSTALLED_VERSION=YES \
		-D BOOST_UT_ENABLE_RUN_AFTER_BUILD=NO \
		-D CMAKE_BUILD_TYPE=Release \
		-D CMAKE_CXX_STANDARD=26 \
		-D CMAKE_SKIP_TEST_ALL_DEPENDENCY=NO \
		--debug-find-pkg=ut
	ninja -C build/$@ test

distclean: ## Remove all build artifacts
	rm -rf build .cache
	rm -f CMakeUserPresets.json \
		compile_commands.json \
		.init
	find . -name '*~' -delete

format: distclean  ## Format all files with pre-commit
	-pre-commit autoupdate
	pre-commit run --all

dockerbuild: ## Start docker image interactive
	docker run -it -v $(CURDIR):/src $(IMAGE)

ctest:  ## Build and run ctests
	ninja -C $(_build_path) test || \
		ctest --test-dir $(_build_path) --rerun-failed --output-on-failure

# Helper targets
.PHONY: env info

env: ## Show env
	$(foreach v, $(.VARIABLES), $(info $(v) = $($(v))))

info: ## Show this help.
	@awk 'BEGIN {FS = ":.*?## "} /^[.a-zA-Z_-]+:.*?## / {printf "\033[36m%-30s\033[0m %s\n", $$1, $$2}' $(MAKEFILE_LIST) | sort

# NOTE: double-colon targets which has no prerequisites must always remade by gmake?
#  Prerequisite 'GNUmakefile' is newer than target '.init'.
#  -> Must remake target '.init'.
# NOTE: impizit handled by gmake! GNUmakefile :: ;
cmake/CMakeUserPresets.json :: ;

# Anything we don't know how to build will use this rule.
% ::
	ninja -C $(_build_path) $(@)
