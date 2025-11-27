
# Compiler to use for building the project
CC = gcc

# Build target: creates the final executable 'mp3_output'
# $^ = all prerequisites (main.c mp3_edit.c mp3_view.c)
# $@ = target name (mp3_output)

mp3_output: main.c mp3_edit.c mp3_view.c
	$(CC) $^ -o $@

