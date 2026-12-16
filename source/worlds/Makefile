BIN=../.tools/cc65-2.19/bin
CART=../dist/worlds.sfc
all: $(CART)
build/coords.inc: forge.py light.py planets.py script.py art.py atlas.py map.py sound.py score.py ../depth/brr.py
	mkdir -p build
	python3.12 forge.py
build/dawnposes.bin: dawn.py wordmark.py build/coords.inc
	python3.12 dawn.py
$(CART): main.s *.inc build/coords.inc build/dawnposes.bin cart.cfg
	$(BIN)/ca65 -g -l build/main.lst -o build/main.o main.s
	$(BIN)/ld65 -C cart.cfg -m build/main.map -Ln build/main.sym -o build/code.bin build/main.o
	mkdir -p ../dist
	python3.12 forge.py link
.PHONY: all
