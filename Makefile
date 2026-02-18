.PHONY: all test clean

all:
	scripts/build_all.sh

test:
	scripts/build_all.sh
	@echo "Ejecutando ejemplo R26..."
	@mkdir -p results
	@cd results && ../bin/R26_example

clean:
	rm -rf src/*/obj src/*/*.c lib results bin
