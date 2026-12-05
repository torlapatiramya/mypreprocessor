compiler=cc

mypreprocessor: main.o comment_removal.o file_inclusion.o macro_handler.o
        $(compiler) main.o comment_removal.o file_inclusion.o macro_handler.o -o mypreprocessor

main.o: main.c
        $(compiler) -c main.c

comment_removal.o: comment_removal.c
        $(compiler) -c comment_removal.c

file_inclusion.o: file_inclusion.c
        $(compiler) -c file_inclusion.c

macro_handler.o: macro_handler.c
        $(compiler) -c macro_handler.c

clean:
        rm -f *.o mypreprocessor
