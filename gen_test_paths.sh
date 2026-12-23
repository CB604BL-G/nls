#!/bin/bash
rm -rf ./test_paths/

mkdir ./test_paths/

# Directory
mkdir ./test_paths/directory/

# Regular File
touch ./test_paths/regular

# Executable File
touch ./test_paths/executable
chmod +x ./test_paths/executable

# Symlink
ln -s directory ./test_paths/symlink

# Dangling Symlink
ln -s notexisted ./test_paths/dangling_symlink

# Named Pipe
mkfifo ./test_paths/named_pipe

# Socket
if command -v python3 >/dev/null 2>&1; then
	python3 -c "import socket; socket.socket(socket.AF_UNIX).bind('./test_paths/socket')"
else
	printf "failed to create a socket file:\n\tno 'python3'\n" >&2
	rm -rf ./test_paths/
fi
