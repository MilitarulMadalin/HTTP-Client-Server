# Python + Flask makefile

VENV = .venv
VENV_PYTHON3 = $(VENV)/bin/python3

ADMIN ?= test:testpass
PROGRAM ?= ../client

all: venv deps

venv: $(VENV_PYTHON3)
$(VENV_PYTHON3):
	python3 -m venv "$(VENV)"

deps: venv
	$(VENV_PYTHON3) -m pip install -r requirements.txt

A ?= --debug --admin "$(ADMIN)"
run:
	$(VENV_PYTHON3) checker.py $(PROGRAM) $(A)

# C++ build rules
CXX = g++
CXXFLAGS = -std=c++11 -Wall

CPP_SOURCES = client.cpp helper.cpp requests.cpp buffer.cpp
CPP_OBJECTS = $(CPP_SOURCES:.cpp=.o)
CPP_EXEC = client

client: $(CPP_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(CPP_EXEC) $(CPP_OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean-cpp:
	del /Q *.o client.exe