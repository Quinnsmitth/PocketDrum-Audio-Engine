CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

SOURCES = test/main.cpp \
          src/Instrument.cpp \
          src/Pattern.cpp \
          src/Sequencer.cpp \
          src/Scheduler.cpp \
		  src/AudioEngine.cpp \
          src/Sample.cpp \
          src/WavLoader.cpp\
          src/Playback.cpp\
          src/Mixer.cpp\
          src/AudioBuffer.cpp\
          src/BufferMixer.cpp\
          src/MultiMixer.cpp \
          src/Voice.cpp\
          src/VoiceManager.cpp\
          src/AudioRenderer.cpp

TARGET = pocketdrum

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
