/*
FRONTEND (Query Processing):
	1. Tokenizer - Breaks SQL into pieces ("SELECT", "FROM"...)
	2. Parser - Checks if SQL is valid syntax
	3. Code Generator - Converts SQL into bytecode instructions
*/

/*
BACKEND (Data Storage and Exectuion)
	4. Virutal Machine - Executes bytecode
	5. B-Tree - Data structure that stores tables
	6. Pager - Manages reading/writing pages of data to disk
	7. OS Interface - Talks to the operating system to access files
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char* buffer; // Puntero a donde esta guardado el input
	size_t buffer_length; // Cuanta memoria esta alocada
	ssize_t input_length; // Cuantos caracteres se han escrito
} InputBuffer;


InputBuffer* new_input_buffer() {
	// malloc para reservar memoria y crear la instancia en el HEAP y no en el STACK
	InputBuffer* input_buffer = malloc(sizeof(InputBuffer));
	// Inicializar a 0 ya que malloc pone valores basura
	input_buffer->buffer = NULL;
	input_buffer->buffer_length = 0;
	input_buffer->input_length = 0;

	return input_buffer;
}

void print_prompt() { printf("db > "); }

void read_input(InputBuffer* input_buffer) {
	//ssize_t getline(char **lineptr, size_t *n, FILE *stream);
	ssize_t bytes_read = getline(&(input_buffer->buffer), 
		&(input_buffer->buffer_length), stdin);

    //Verficacion si hubo error
	if (bytes_read <= 0) {
		printf("Error reading input \n");
		exit(EXIT_FAILURE);
	}
    
    //Eliminar el salto de linea
    //length: "hola\n" = 5, 5-1 los caracteres.
    //buffer: "hola\n\0", quitar \n para comparar bien. "hola\0\0"
	input_buffer->input_length = bytes_read - 1;
	input_buffer->buffer[bytes_read - 1] = 0;
}

void close_input_buffer(InputBuffer* input_buffer) {
    free(input_buffer->buffer);
    free(input_buffer);
}

int main(int argc, char*argv[]) {
    InputBuffer* input_buffer = new_input_buffer();
    
    while (true) {
        print_prompt();
        read_input(input_buffer);

        if(strcmp(input_buffer->buffer, ".exit") == 0) {
            close_input_buffer(input_buffer);
            exit(EXIT_SUCCESS);
        } else {
            printf("Unrecognized command '%s'.\n", input_buffer->buffer);
        }

    }

}
