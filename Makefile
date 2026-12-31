GAME_NAME = heaven-hell-continuum
GAME_NAME_FULL = "Heaven-Hell Continuum"

GAME_VERSION_STABLE =
GAME_VERSION_BETA = 	-beta
GAME_VERSION_ALPHA = 	-alpha
GAME_VERSION_DEV = 	-dev

GAME_VERSION_MAJOR = 0
GAME_VERSION_MINOR = 7
GAME_VERSION_PATCH = 0
GAME_VERSION_BUILD = $(GAME_VERSION_BETA)

GAME_VERSION = $(GAME_VERSION_MAJOR).$(GAME_VERSION_MINOR).$(GAME_VERSION_PATCH)$(GAME_VERSION_BUILD)

EXT =

CFLAGS =
LDFLAGS =
LDLIBS =

# ---- section.start: platform ----------------------------------------------- #

UNAME_S =
UNAME_M =
ifneq ($(OS),Windows_NT)
	UNAME_S = $(shell uname -s)
endif

ifeq ($(OS),Windows_NT) # platform: Windows
	PLATFORM = windows
	PLATFORM_FULL = win64
	RPATH = %CD%
	CC = gcc
	EXT += .exe
else ifeq ($(UNAME_S),Linux) # platform: Linux
	UNAME_M = $(shell uname -m)
	PLATFORM = linux
	PLATFORM_FULL = $(PLATFORM)-$(UNAME_M)
	RPATH = $$ORIGIN
	CC = cc
	LDLIBS += -lmvec
else # unsupported platform
    $(error Unsupported platform)
endif # platform

# ---- section.end: platform ------------------------------------------------- #

OUT = hhc$(EXT)
DEPLOYMENT = $(GAME_NAME)-v$(GAME_VERSION)-$(PLATFORM_FULL)

DIR_SRC = src
DIR_OBJ = obj
DIR_OUT = $(GAME_NAME_FULL)

# ---- section.start: build type --------------------------------------------- #

ifeq ($(filter release,$(MAKECMDGOALS)),release)
	BUILD_TYPE = Release
	DIR_OBJ_BUILD = $(DIR_OBJ)/release
	CFLAGS += -DHHC_RELEASE_BUILD \
		  -DFSL_DEBUG_DISABLE_ASSERTIONS \
		  -DFSL_DEBUG_DISABLE_STATIC_ASSERTIONS \
		  -DFSL_DEBUG_DISABLE_DEBUG_LOGS \
		  -DFSL_DEBUG_DISABLE_TRACE_LOGS \
		  -Ofast
else
	BUILD_TYPE = Debug
	DIR_OBJ_BUILD = $(DIR_OBJ)/debug
	CFLAGS += -Wall \
		  -Wextra \
		  -Wpedantic \
		  -Wformat-truncation=0 \
		  -Werror=implicit-function-declaration \
		  -Wno-long-long \
		  -O0 \
		  -ggdb
endif

# ---- section.end: build type ----------------------------------------------- #

CFLAGS += -ffile-prefix-map=$(CURDIR)= -std=c89 -MMD -MP -I.
LDFLAGS += -Wl,-rpath,'$(RPATH)' -Llib/$(PLATFORM)/
LDLIBS += -lm -lglfw -lfossil

SRC = main.c \
      chunking/chunk_draw.c \
      chunking/chunk_work.c \
      chunking/chunking.c \
      gui/gui.c \
      gui/gui_callbacks.c \
      gui/gui_graphs.c \
      gui/gui_menus.c \
      plugins/chunking_debug_tools/chunk_gizmo.c \
      plugins/chunking_debug_tools/chunking_debug_tools.c \
      plugins/super_debugger/super_debugger.c \
      plugins/super_debugger/super_debugger_callbacks.c \
      settings/settings.c \
      terrain/biome.c \
      terrain/terrain.c \
      terrain/terrain_shapers/default/default.c \
      assets.c \
      common.c \
      dir.c \
      input.c \
      player.c \
      world.c

OBJ = $(patsubst %.c,$(DIR_OBJ_BUILD)/%.o,$(SRC))

.PHONY: all link release package archive-$(PLATFORM) clean

all: link package notify
$(DIR_OBJ_BUILD)/%.o: $(DIR_SRC)/%.c
	@cp -pr fossil/deps/ fossil/lib/ .
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MF $(@:.o=.d) -c $< -o $@

-include $(OBJ:.o=.d)

link: $(OBJ)
	@cp -pr fossil/deps/ fossil/lib/ .
	@mkdir -p $(GAME_NAME_FULL)
	$(CC) $(LDFLAGS) $^ -o $(DIR_OUT)/$(OUT) $(LDLIBS)

release: link package archive-$(PLATFORM) notify

package: link
	@cp -pr LICENSE	version.txt assets/	fossil/fossil/*	\
		$(GAME_NAME_FULL)/

archive-windows: package
	@cp -pr $(GAME_NAME_FULL) $(DEPLOYMENT)

archive-linux: package
	@cp -pr $(GAME_NAME_FULL) $(DEPLOYMENT)
	@tar -cf - $(DEPLOYMENT).tar $(DEPLOYMENT) | gzip -c > $(DEPLOYMENT).tar.gz
	@zip -ry $(DEPLOYMENT).zip $(DEPLOYMENT)

notify: package
	@echo --------
	@echo Heaven-Hell Continuum v$(GAME_VERSION) - $(PLATFORM_FULL) - $(shell date +"%F %a %T")
	@echo Build Type: $(BUILD_TYPE)

clean:
	rm -rf $(DIR_OBJ) $(GAME_NAME_FULL) $(GAME_NAME)*
