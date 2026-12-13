
CXX = clang++
CC = clang

CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -Ithird_party/miniaudio
CFLAGS = -Wall -Wextra -Ithird_party/miniaudio

SOURCES = test/main.cpp \
          src/Instrument.cpp \
          src/Pattern.cpp \
          src/Sequencer.cpp \
          src/Scheduler.cpp \
          src/AudioEngine.cpp \
          src/Sample.cpp \
          src/WavLoader.cpp \
          src/Playback.cpp \
          src/Mixer.cpp \
          src/AudioBuffer.cpp \
          src/BufferMixer.cpp \
          src/MultiMixer.cpp \
          src/Voice.cpp \
          src/VoiceManager.cpp \
          src/AudioRenderer.cpp \
          src/AudioDevice.cpp

OBJECTS = $(SOURCES:.cpp=.o)

TARGET = pocketdrum
MINIAUDIO = third_party/miniaudio/miniaudio.c

all: $(TARGET)

$(TARGET): $(OBJECTS) miniaudio.o
	$(CXX) $(OBJECTS) miniaudio.o -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

miniaudio.o: $(MINIAUDIO)
	$(CC) $(CFLAGS) -c $(MINIAUDIO) -o miniaudio.o

clean:
	rm -f $(TARGET) $(OBJECTS) miniaudio.o

.PHONY: all clean
