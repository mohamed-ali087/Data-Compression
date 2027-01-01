#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * ifilename;
char * ofilename;
FILE * f_in;
FILE * f_out;

void decompress(){
    if(!f_in || !f_out){
        fprintf(stderr, "error opening files");
        exit(1);
    }
    printf("decompressing %s into %s\n", ifilename, ofilename);
    // 1- read character(c), and repitition(r), if found eof exit function.
    // 2- for (r) times whrite (c) to the output file, then go to 1.

    int c = getc(f_in);
    int r;
    while(c != EOF && (r = getc(f_in)) !=EOF){
        // note: if a character is not followed by it's repitition it's skipped
        // in other words: if the file is not fully made of character(1Byte) pairs, the last character is skipped.

        while(r--){
            putc(c, f_out);
        }
       c = getc(f_in);
    }


}

void compress(){
    if(!f_in || !f_out){
        fprintf(stderr, "error opening files\n");
        exit(1);
    }
    printf("compressing %s into %s\n", ifilename, ofilename);
    // 1- read character(c), if char == eof exit function.
    // 2- count that character repetition(r).
    // 3- write to the output file {cr}; then go to 1.
    int c = getc(f_in);
    while(c != EOF){
        int r = 1;
        int x;
        // the repetition of a character is only represented in 1Byte,
        // which means that the maximum number for r in order not to overflow is 255.
        while((x = getc(f_in)) == c && r < 255){ 
            r++;
        }
        putc(c, f_out); putc(r, f_out);
        c = x;
    }
}

int main(int argc, char* argv[]){
    if(argc > 1 && argc < 5){
        if(argc > 2){
            ifilename = argv[2];
            f_in = fopen(ifilename, "r");
        } else {
            ifilename = "stdin";
            f_in = stdin;
        }
        if(argc == 4){
            ofilename = argv[3];
            f_out = fopen(ofilename, "w");
        } else {
            ofilename = "stdout";
            f_out = stdout;
        }

        if(!strcmp(argv[1], "compress")){
            // call the compress function then exit.
            compress();
            exit(0);
        }
        else if(!strcmp(argv[1], "decompress")){
            // call the decompress function then exit.
            decompress();
            exit(0);
        }
    }
    // if the input did not match any program command.
    printf("Usage: %s [compress|decompress] input-file output-file\n", argv[0]);
    exit(-1);
}
