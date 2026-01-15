#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libtasn1.h>

// See notes at bottom of source file for more information

int main(void)
{

    const char* asn_file    = "asn/example.asn";        // ASN example file
    const char* binary_file = "bin/build/example";      // binary path
    const char* der_file    = "bin/der/example.der";    // der binary path
    asn1_node definitions   = NULL;                     // Structure definition used for the node of the tree that represents an ASN.1 DEFINITION.
    asn1_node answer        = NULL;                     // Instance of FooAnswer
    char error[ASN1_MAX_ERROR_DESCRIPTION_SIZE];        // String to write errors to
    unsigned char der[1024];                            // String to write the binary output of the DER encoding
    int der_len = sizeof(der);                          // size of der in bytes

    /* asn1_parser2tree loads a given .asn file and writes its output to the
       second argument while writing any possible error to the error string

       this generates a AST from the .asn file using the asn.1 parser
    */
    
    // int asn1_parser2tree(const char *file, asn1_node *definitions,char *error_desc); 
    int ret = asn1_parser2tree(asn_file, &definitions, error);
    if (ret != ASN1_SUCCESS) {
        fprintf(stderr, "ASN.1 parse error: %s\n", error);
        return 1;
    }

    /* asn1_create_element creates a node that we can write to with asn1_write_value. 
       You can think of this creating a reference to a class member that we 
       can use later.
    */
    // int asn1_create_element (asn1_node_const definitions, const char *source_name,asn1_node *element);
    ret = asn1_create_element(definitions, "FooProtocol.FooAnswer", &answer);
    if (ret != ASN1_SUCCESS) {
        fprintf(stderr, "Create element failed: %d\n", ret);
        return 1;
    }

    /* asn1_write_value assigns a value to a node in a given tree
       in our given tree we have the FooProtocol.FooAnswer node that we are writing to
       FooProtocol.FooAnswer has 
                questionNumber INTEGER,
                answer         BOOLEAN
       in this function we are writing questionNumber, we can see this in the second argument

       the first argument references the tree node we grabbed from the AST "FooProtocol.FooAnswer"
    */

    //int asn1_write_value (asn1_node node_root, const char *name, const void *ivalue, int len);
    ret = asn1_write_value(answer, "questionNumber", "42", 0); // INTEGER as string
    if (ret != ASN1_SUCCESS) {
        fprintf(stderr, "Failed to write questionNumber: %d\n", ret);
        return 1;
    }

    ret = asn1_write_value(answer, "answer", "TRUE", 1); // BOOLEAN as string
    if (ret != ASN1_SUCCESS) {
        fprintf(stderr, "Failed to write answer: %d\n", ret);
        return 1;
    }

    /* asn1_der_coding takes a node from the generated AST and writes the der encoding to a string
    
       answer is the node

       the second param is an empty string because we want to encode the
       entire node, we could write a field of the node to ONLY encode that
    */
    ret = asn1_der_coding(answer, "", der, &der_len, error);
    if (ret != ASN1_SUCCESS) {
        fprintf(stderr, "DER encoding failed: %s\n", error);
        return 1;
    }

    /* Write DER to file */
    FILE *f = fopen(der_file, "wb");
    if (!f) {
        perror("fopen");
        return 1;
    }

    fwrite(der, 1, der_len, f);
    fclose(f);


    // prints a node in a pretty-ish print
    asn1_print_structure (stdout,answer,"",ASN1_PRINT_ALL);  


    //cleanup answer node
    asn1_delete_structure(&answer);
    //cleanup AST
    asn1_delete_structure(&definitions);

    return 0;
}



/*
    If "libtasn1.h" is missing, run "sudo apt install libtasn1-3-dev" for debian or whatever install command it is for your package manager
        NOTE: libtasn1.h is not on ubuntu WSL and is most likely not on many WSL versions of distros so this command is needed

    You can also run "sudo apt install libtasn1-bin" for a binary of the parser the libtasn1 uses and can invoke it with asn1Parser

    easily compile with gcc src/example.c -o bin/build/example -ltasn1 
    
    ==============================================================================================================================================
    
    DOCS USED: 

        ASN.1:
            https://www.gnu.org/software//libtasn1/reference/libtasn1-libtasn1.html
            https://linux.die.net/man/3/asn1_parser2tree
            https://en.wikipedia.org/wiki/ASN.1#Module_and_constraint
            https://www.gnu.org/software/libtasn1/

        Encoding:
            https://en.wikipedia.org/wiki/X.690
            https://www.oss.com/asn1/resources/asn1-made-simple/asn1-quick-reference/distinguished-encoding-rules.html
    
    ==============================================================================================================================================
    
    Notes:


    FUNCTIONS:

        asn1_parser2tree()
            Function used to start the parse algorithm. Creates the structures needed to manage the definitions included in file file.

            layman's terms: parses asn file to an AST which can then be used to bind values to. 

        asn1_create_element()
            Creates a structure of type source_name . Example using "FooProtocol.FooAnswer":
            ret = asn1_create_element(definitions, "FooProtocol.FooAnswer", &answer);

            layman's terms: this is called create element but it's grabbing a node from the AST. It's called create element because its allowing us to create a reference to it in code

        asn1_write_value()

            writes a value to a nodes variable. In our example we write 42 to FooProtocol.FooAnswer.questionNumber
            since we reference the node and not the tree its actually writing to FooAnswer.questionNumber

            it is REQUIRED to reference the node to write to and the variable in that node to write to

            layman's terms: N/A

        asn1_der_coding()

            takes in a node to encode by the DER encoding standard. You can either specify what variable to encode in that node or you can leave an empty string to
            encode it all

            layman's terms: N/A

    VARIABLES:

        ASN1_MAX_ERROR_DESCRIPTION_SIZE - A number to denote the max size an error can be in length including the null terminator char : https://www.gnu.org/software/libtasn1/manual/html_node/Library-Notes.html

        ASN1_SUCCESS - A success return value as defined in the libtasn1 header file. This just means everything went to plan
*/