EE_BIN = OPNPS2LD.ELF

EE_OBJS = src/opl.o src/renderman.o src/fntsys.o src/pad.o src/texcache.o src/ioman.o

EE_INCS = -Iinclude -I$(PS2SDK)/ee/include -I$(PS2SDK)/common/include -I$(PS2DEV)/gsKit/include -I$(PS2SDK)/ports/include/freetype2

EE_LDFLAGS = -L$(PS2SDK)/ee/lib -L$(PS2DEV)/gsKit/lib -L$(PS2SDK)/ports/lib

EE_LIBS = -lgskit -ldmakit -lfreetype -lpad -lm -lc -lkernel

all: $(EE_BIN)

release: all

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
