# Advanced MalSim — build from project root: make | make web
# Run from build/: ./malsim | ./malsim_web

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g
WEBFLAGS = -pthread
BUILDDIR = build

ifeq ($(OS),Windows_NT)
  WEBLIBS = -lws2_32 -lwsock32
else
  WEBLIBS =
endif

CORE_SRCS = \
	src/core/Payload.cpp \
	src/core/EvasionModule.cpp \
	src/core/InfectionLog.cpp \
	src/core/Malware.cpp \
	src/core/Virus.cpp \
	src/core/Ransomware.cpp \
	src/core/Worm.cpp \
	src/core/NetworkWorm.cpp \
	src/core/Trojan.cpp \
	src/core/RAT.cpp

ENGINE_SRCS = \
	src/engine/ForensicAnalyzer.cpp \
	src/engine/CampaignManager.cpp \
	src/engine/ConfigParser.cpp \
	src/engine/MalwareClassifier.cpp

CLI_TARGET  = $(BUILDDIR)/malsim
WEB_TARGET  = $(BUILDDIR)/malsim_web

.PHONY: all cli web clean rebuild run run-web

all: cli

cli: $(CLI_TARGET)

web: $(WEB_TARGET)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(CLI_TARGET): $(BUILDDIR) src/main.cpp src/cli/DisplayManager.cpp $(CORE_SRCS) $(ENGINE_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ src/main.cpp src/cli/DisplayManager.cpp $(CORE_SRCS) $(ENGINE_SRCS)

$(WEB_TARGET): $(BUILDDIR) src/web_main.cpp src/server/WebServerManager.cpp $(CORE_SRCS) $(ENGINE_SRCS)
	$(CXX) $(CXXFLAGS) $(WEBFLAGS) -o $@ src/web_main.cpp src/server/WebServerManager.cpp $(CORE_SRCS) $(ENGINE_SRCS) $(WEBLIBS)

clean:
	rm -f $(CLI_TARGET) $(WEB_TARGET)

rebuild: clean all

run: cli
	cd $(BUILDDIR) && ./malsim

run-web: web
	cd $(BUILDDIR) && ./malsim_web
