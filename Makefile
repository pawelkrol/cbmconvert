PREFIX      := $(DESTDIR)/usr
CC          := g++
CFLAGS      := -g -m64 -O3 -std=c++2c -Wall -Werror -Wextra
INCLUDES    := -I$(PREFIX)/include
LFLAGS      := -L$(PREFIX)/lib64
LIBS        := -lboost_filesystem -lboost_program_options -lc -lcbmgfx -lm -lpng
CC_OPTS     := $(CFLAGS) $(INCLUDES)
CC_LIBS     := $(LFLAGS) $(LIBS)
INSTALL_BIN := $(PREFIX)/bin

SRCS        := cbmconvert.cpp fileutils.cpp parseargs.cpp
OBJS        := $(SRCS:.cpp=.o)

MAIN_CPP    := main.cpp

CBMCONVERT  := cbmconvert
VERSION     := 1.1.0

TEST        := test
TEST_CPP    := $(TEST).cpp

DIST        := $(CBMCONVERT)-$(VERSION)
DIST_SPEC   := $(CBMCONVERT).spec
DIST_TAR_GZ := $(DIST).tar.gz

RPMBUILD         := $(HOME)/rpmbuild
RPMBUILD_SOURCES := $(RPMBUILD)/SOURCES
RPMBUILD_SPECS   := $(RPMBUILD)/SPECS

all: $(CBMCONVERT)

.PHONY: check clean dist distclean install uninstall

.cpp.o:
	$(CC) $(CC_OPTS) -c $< -o $@

$(CBMCONVERT): $(MAIN_CPP) $(OBJS)
	$(CC) $(CC_OPTS) -o $@ $^ $(CC_LIBS)
	strip $@

$(TEST): $(TEST_CPP) $(OBJS)
	$(CC) $(CC_OPTS) -o $@ $^ $(CC_LIBS) -lboost_regex
	strip $@

check: $(TEST)
	./$<

clean:
	$(RM) *.o
	$(RM) $(TEST)

dist: $(DIST_SPEC)
	cp -v $(word 1,$^) $(RPMBUILD_SPECS)/$(DIST_SPEC)
	mkdir -vp $(DIST)
	cp Makefile *.cpp *.h $(DIST)
	tar --create --file $(RPMBUILD_SOURCES)/$(DIST_TAR_GZ) --gzip --verbose $(DIST)
	rm -rf $(DIST)
	rpmbuild -ba $(RPMBUILD_SPECS)/$(DIST_SPEC)

distclean: clean
	$(RM) $(CBMCONVERT)

$(INSTALL_BIN):
	mkdir -vp $@

install: $(INSTALL_BIN)
	install -m 0755 $(CBMCONVERT) $(INSTALL_BIN)

uninstall:
	$(RM) $(INSTALL_BIN)/$(CBMCONVERT)
