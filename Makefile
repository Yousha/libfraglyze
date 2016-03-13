CC = x86_64-w64-mingw32-gcc
CFLAGS = -O2 -Wall -Wextra -std=c11
LDFLAGS = -lkernel32

LIB_NAME = libfraglyze
DLL_NAME = $(LIB_NAME).dll
IMP_LIB = $(LIB_NAME).a
HEADER = include/$(LIB_NAME).h

SRC = src/fraglyze.c
TEST_SRC = examples/test.c
TEST_EXE = test.exe

.PHONY: all clean test

all: $(DLL_NAME) $(IMP_LIB) $(TEST_EXE)

$(DLL_NAME): $(SRC) $(HEADER)
	$(CC) $(CFLAGS) -Iinclude -shared -DLIBFRAGLYZE_EXPORTS -o $@ $< $(LDFLAGS) -Wl,--out-implib,$(IMP_LIB)

$(TEST_EXE): $(TEST_SRC) $(IMP_LIB)
	$(CC) $(CFLAGS) -Iinclude -L. -o $@ $< -l$(LIB_NAME)

clean:
	del $(DLL_NAME) $(IMP_LIB) $(TEST_EXE) 2>nul

test: $(TEST_EXE)
	$(TEST_EXE) "C:\Windows\explorer.exe"
