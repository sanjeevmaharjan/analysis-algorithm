CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
CPPFLAGS += -Isrc
GTEST_LIBS ?= -lgtest_main -lgtest -pthread

ROOT_TEST_SOURCES := $(wildcard tests/*_test.cpp)
DP_TEST_SOURCES := $(shell find tests/dp -type f -name '*_test.cpp' | sort)
ROOT_TEST_BINARIES := $(patsubst tests/%.cpp,build/tests/%,$(ROOT_TEST_SOURCES))
DP_TEST_BINARIES := $(patsubst tests/%.cpp,build/tests/%,$(DP_TEST_SOURCES))
TEST_BINARIES := $(ROOT_TEST_BINARIES) $(DP_TEST_BINARIES)
DEPFLAGS = -MMD -MP -MF $@.d -MT $@

-include $(addsuffix .d,$(TEST_BINARIES))

ifeq ($(strip $(TEST)),)
SELECTED_TEST_BINARIES := $(TEST_BINARIES)
else
SELECTED_TEST_BINARIES := $(filter build/tests/$(TEST) build/tests/$(TEST)_test,$(TEST_BINARIES))
ifeq ($(strip $(SELECTED_TEST_BINARIES)),)
$(error No tests found for TEST='$(TEST)')
endif
endif

ifneq ($(strip $(CATEGORY)),)
SELECTED_DP_TESTS := $(filter build/tests/dp/$(CATEGORY)/%,$(DP_TEST_BINARIES))
ifeq ($(strip $(SELECTED_DP_TESTS)),)
$(error No DP tests found for CATEGORY='$(CATEGORY)')
endif
else
SELECTED_DP_TESTS := $(DP_TEST_BINARIES)
endif

.PHONY: all test test-dp clean

all: $(TEST_BINARIES)

build/tests/dp/%: tests/dp/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

build/tests/%: tests/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) $< $(LDFLAGS) $(GTEST_LIBS) $(LDLIBS) -o $@

test: $(SELECTED_TEST_BINARIES)
	@set -e; for test_binary in $(SELECTED_TEST_BINARIES); do ./$$test_binary; done

test-dp: $(SELECTED_DP_TESTS)
	@set -e; for test_binary in $(SELECTED_DP_TESTS); do \
		echo "Running $$test_binary"; \
		./$$test_binary; \
	done

clean:
	rm -rf build
