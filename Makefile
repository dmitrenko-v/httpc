all: prepare_bin_folder compile

prepare_bin_folder:
	mkdir bin
compile: src/server.c
	gcc src/server.c src/request_processor.c -Iinclude -o bin/server
clean:
	rm -rf bin/
