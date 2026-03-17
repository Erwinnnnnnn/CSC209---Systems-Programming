# Compiler and flags
CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# Output executable
TARGET = montecarlo

# Source directories
SRCDIR  = src
IPCDIR  = ipc
SIMDIR  = simulation
DATADIR = data

# Source files with paths
SRC = \
    $(SRCDIR)/main.c               \
    $(SRCDIR)/parent_controller.c  \
    $(SRCDIR)/worker.c             \
    $(IPCDIR)/protocol.c           \
    $(IPCDIR)/pipes.c              \
    $(SIMDIR)/simulation_dispatch.c \
    $(SIMDIR)/simulation_pi.c      \
    $(SIMDIR)/simulation_bootstrap.c \
    $(DATADIR)/dataset.c

# Object files (placed alongside their source)
OBJ = $(SRC:.c=.o)

# Include paths so headers are found across subdirectories
INCLUDES = -I$(SRCDIR) -I$(IPCDIR) -I$(SIMDIR) -I$(DATADIR)

# Default build
all: $(TARGET)

# Link
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) -o $(TARGET) $(OBJ) -lm

# Compile — pattern rule that works for any subdirectory
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Remove build artifacts
clean:
	rm -f $(OBJ) $(TARGET)

# Debug build
debug: CFLAGS += -DDEBUG
debug: clean all
