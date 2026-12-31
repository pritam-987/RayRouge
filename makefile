WEB_INC := deps/web/include
WEB_LIB := deps/web/lib
WEB_SHELL := external/raylib/src/shell.html
CMAKE := $(shell command -v cmake)
TMX_DIR := /mnt/d/Developer/raylib-tmx/build/_deps/tmx-src/src
#WEB_SOUND_FLAGS := -sFORCE_FILESYSTEM=1 \
  # --preload-file sounds/fail.wav@sounds/fail.wav \
  #--preload-file sounds/powerup.wav@sounds/powerup.wav \
  #--preload-file sounds/laser_hit.wav@sounds/laser_hit.wav \
  #--preload-file sounds/impact.wav@sounds/impact.wav

TMX_SRC =	$(TMX_DIR)/tmx.c \
		$(TMX_DIR)/tmx_err.c \
		$(TMX_DIR)/tmx_hash.c \
		$(TMX_DIR)/tmx_mem.c \
		$(TMX_DIR)/tmx_utils.c \
		$(TMX_DIR)/tmx_xml.c \
		
		

.PHONY: default web web-lib serve-web clean-web

default:
	gcc  main.c $(TMX_SRC) \
	    -Iinclude \
	    -I$(TMX_DIR) \
	    -I /mnt/d/Developer/raylib/src/ \
	    -I /mnt/d/Developer/raytmx/external/ \
	    -Llib \
	    $$(pkg-config --cflags libxml-2.0) \
	    -lraylib \
	    $$(pkg-config --libs libxml-2.0) \
	    -lz \
	    -lGL -lm -lpthread -ldl -lrt -lX11 \
	    -o main

web: web-lib
	mkdir -p web
	emcc -std=gnu99 -DPLATFORM_WEB \
		-include $(WEB_INC)/raylib.h \
		-I$(WEB_INC) \
		main.c -o web/index.html \
		-L$(WEB_LIB) -lraylib \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s ALLOW_MEMORY_GROWTH=1 \
		-s EXPORTED_RUNTIME_METHODS=ccall \
		-s MINIFY_HTML=0 \
		$(WEB_SOUND_FLAGS) \
		--shell-file $(WEB_SHELL)

web-lib:
	emcmake cmake -S external/raylib -B build/raylib-web \
		-DPLATFORM=Web \
		-DCMAKE_INSTALL_PREFIX=$(CURDIR)/deps/web
	$(CMAKE) --build build/raylib-web --target install

serve-web:
	emrun web

windows:
	gcc main.c -o breakout.exe \
		-Iinclude \
		-Llib \
		-lraylib \
		-lgdi32 -lwinmm -lopengl32


clean-web:
	rm -rf web
