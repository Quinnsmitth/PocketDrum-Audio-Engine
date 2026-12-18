# PocketDrum build.
#   make            build the live demo        (./pocketdrum)
#   make test       build and run all tests    (no audio device needed)
#   make render     render the demo beat to demo_loop.wav (no audio device needed)
#   make tsan       run the tests under ThreadSanitizer
#   make clean
#
# Compiler: clang by default; override with `make CXX=g++ CC=gcc`.
ifeq ($(origin CXX),default)
CXX := clang++
endif
ifeq ($(origin CC),default)
CC := clang
endif

BUILD    := build
OPT      ?= -O2
CXXFLAGS  = $(OPT) -std=c++17 -Wall -Wextra -Iinclude -Idemo -Ithird_party/miniaudio -MMD -MP
CFLAGS    = -O2 -Wall -Wextra -Ithird_party/miniaudio

ifeq ($(shell uname -s),Linux)
LDLIBS += -lpthread -ldl -lm
endif

# Engine sources that never touch the audio device (what the tests link against).
CORE_SRC = src/Instrument.cpp src/Pattern.cpp src/Sequencer.cpp src/Scheduler.cpp \
           src/AudioEngine.cpp src/Sample.cpp src/WavLoader.cpp src/Playback.cpp \
           src/Mixer.cpp src/AudioBuffer.cpp src/BufferMixer.cpp src/MultiMixer.cpp \
           src/Voice.cpp src/VoiceManager.cpp src/MasterBus.cpp src/AudioRenderer.cpp
DEVICE_SRC = src/AudioDevice.cpp

CORE_OBJ   = $(CORE_SRC:%.cpp=$(BUILD)/%.o)
DEVICE_OBJ = $(DEVICE_SRC:%.cpp=$(BUILD)/%.o)
MINIAUDIO  = $(BUILD)/miniaudio.o

all: pocketdrum

pocketdrum: $(CORE_OBJ) $(DEVICE_OBJ) $(BUILD)/demo/main.o $(MINIAUDIO)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

pocketdrum_render: $(CORE_OBJ) $(BUILD)/tools/render_wav.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

pocketdrum_tests: $(CORE_OBJ) $(BUILD)/test/test_legacy.o $(BUILD)/test/test_engine.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

test: pocketdrum_tests
	./pocketdrum_tests

render: pocketdrum_render
	./pocketdrum_render demo_loop.wav 2 120

tsan:
	$(MAKE) clean
	$(MAKE) test OPT="-O1 -g -fsanitize=thread" LDFLAGS="-fsanitize=thread"
	$(MAKE) clean

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(MINIAUDIO): third_party/miniaudio/miniaudio.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) pocketdrum pocketdrum_render pocketdrum_tests demo_loop.wav

-include $(shell find $(BUILD) -name '*.d' 2>/dev/null)
.PHONY: all test render tsan clean
