.PHONY: run clean serve

run:
	./littleTimeLeft

clean:
	rm -rf html littleTimeLeft

littleTimeLeft: src/**.cpp
	g++ src/**.cpp -lraylib -o littleTimeLeft

RAYLIB_WASM_PATH = "/home/infinitecoder/Downloads/raylib-6.0_webassembly"
html/index.html: src/**.cpp assets/** shell.html
	rm -rf html
	mkdir html

	em++ src/*.cpp src/entity/*.cpp -Isrc -o html/index.html \
		-L$(RAYLIB_WASM_PATH)/lib -I$(RAYLIB_WASM_PATH)/include -lraylib.web \
		-s USE_GLFW=3 -s ASYNCIFY -s ASSERTIONS -sALLOW_MEMORY_GROWTH \
		-s EXPORTED_FUNCTIONS=[_main,_on_resize] \
		-s EXPORTED_RUNTIME_METHODS=[cwrap] \
	    --shell-file shell.html --embed-file assets \
	    -DPLATFORM_WEB

serve: html/index.html
	python -m http.server -d html
