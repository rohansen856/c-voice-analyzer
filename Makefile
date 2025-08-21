CC=gcc
CFLAGS=-Wall -O2 -std=c99 -Iinclude
ANALYZER_LIBS=-lmpg123 -laubio -lfftw3f -lfftw3 -lm
SYNTHESIZER_LIBS=-lm

ANALYZER_TARGET=voice_features
SYNTHESIZER_TARGET=voice_synthesizer

SRCDIR=src
INCDIR=include
BUILDDIR=build
OUTPUTDIR=output

# Source files for analyzer (exclude synthesis modules)
ANALYZER_SOURCES=$(filter-out $(SRCDIR)/synthesizer.c $(SRCDIR)/csv_reader.c $(SRCDIR)/audio_synthesis.c $(SRCDIR)/synthesis_types.c, $(wildcard $(SRCDIR)/*.c))
ANALYZER_OBJECTS=$(ANALYZER_SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)

# Source files for synthesizer (only needed modules)
SYNTHESIZER_SOURCES=$(SRCDIR)/synthesizer.c $(SRCDIR)/csv_reader.c $(SRCDIR)/audio_synthesis.c $(SRCDIR)/synthesis_types.c
SYNTHESIZER_OBJECTS=$(SYNTHESIZER_SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)

HEADERS=$(wildcard $(INCDIR)/*.h)

all: $(BUILDDIR) $(OUTPUTDIR) $(ANALYZER_TARGET) $(SYNTHESIZER_TARGET)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(OUTPUTDIR):
	mkdir -p $(OUTPUTDIR)

$(ANALYZER_TARGET): $(ANALYZER_OBJECTS)
	$(CC) $(CFLAGS) -o $(ANALYZER_TARGET) $(ANALYZER_OBJECTS) $(ANALYZER_LIBS)

$(SYNTHESIZER_TARGET): $(SYNTHESIZER_OBJECTS)
	$(CC) $(CFLAGS) -o $(SYNTHESIZER_TARGET) $(SYNTHESIZER_OBJECTS) $(SYNTHESIZER_LIBS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(ANALYZER_TARGET) $(SYNTHESIZER_TARGET) $(BUILDDIR) $(OUTPUTDIR)/*.csv $(OUTPUTDIR)/*.wav

install-deps:
	sudo apt-get update
	sudo apt-get install libmpg123-dev libaubio-dev libfftw3-dev

.PHONY: all clean install-deps
