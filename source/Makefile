.PHONY: all tools verify web replay
all:
	$(MAKE) -C worlds

tools:
	bash bootstrap.sh

verify: all web
	cmp dist/worlds.sfc ../data/worlds.sfc
	cd ../data && shasum -a 256 -c SHA256SUMS
	cmp build/site/index.html ../index.html
	cmp build/site/player.html ../player.html

web:
	python3.12 web/build.py

replay: all
	mkdir -p build
	python3.12 tests/replay.py "$(CORE)"
