# u9.exe decompilation. `make help` lists what you can do.
PY   ?= $(shell test -x ../../.venv/bin/python && echo ../../.venv/bin/python || echo python3)
JOBS ?= 4
V    ?= 119
# gog is 1.19f with changes made in the finished program: built and compared as 1.19f, then versions/gog.edits is applied
export U9_VER := $(if $(filter gog,$(V)),119,$(V))

.PHONY: help build check full asm progress versions public clean

help:            ## this list
	@grep -E '^[a-z]+: .*##' $(MAKEFILE_LIST) | sed -E 's/:.*##/\t/' | expand -t 14

build:           ## compile changed files with VC5 (Wine), link, compare every function; V=103 105 107 118 118jp 119 gog chooses the version
	$(PY) tools/build.py -j $(JOBS)
ifeq ($(V),gog)
	mkdir -p build/gog
	$(PY) versions/versions.py make gog build/gog/u9.exe
endif

full:            ## the same, compiling everything again
	$(PY) tools/build.py -j $(JOBS) --full

asm:             ## assemble the renderer (src/render/software/*.s) and asm/dead.s, compare with u9.exe
	$(PY) tools/asmobj.py check --nolink
	$(PY) tools/deadgen.py check

check: asm build ## everything: assembly, C++, function lengths, freshness of the results
	$(PY) tools/truncated.py
	$(PY) tools/progress.py --check

progress:        ## write docs/PROGRESS.md from the last build
	$(PY) tools/progress.py

versions:        ## list the known versions of u9.exe (versions/versions.py make|use VERSION)
	$(PY) versions/versions.py list

public:          ## build the public view (documents and tools, no code) in ../../../u9-public; does not push
	$(PY) tools/public/build_public.py

clean:           ## delete build/
	rm -rf build
