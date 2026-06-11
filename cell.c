#include "cell.h"


type_builtin   global_builtin[] = {

    {.builtin_name="echo", .foo=cell_echo},
    {.builtin_name="env", .foo=cell_env},
    {.builtin_name="exit", .foo=cell_exit},
    {.builtin_name=NULL},
};

int intStatus = 0;

void cell_launch(char **args){
   
    if (Fork() == CELL_JR)
		// replace the current process image with a new process image
		//v for "vector", p for "path".
		//Takes an array of arguments and uses PATH to find the executable.
		//	char *args[] = {"ls", "-l", "-a", NULL};
		//	execvp("ls", args);
		Execvp(args[0], args);

    else
        Wait(&intStatus);
    
}


/*
is builtin?
    call it!
        -echo
        -env
        -exit

else
    fork->execvp->wait
*/
void cell_execute(char **args){
    int         i;
    const char *curr;

    if (!args || !args[0])
		return ;

    i = 0;
    while((curr = global_builtin[i].builtin_name)){

        if(!strcmp(curr, args[0])){
            intStatus = global_builtin[i].foo(args);
            return;
        }
        ++i;
    }

    cell_launch(args);      //fork->exec

}

//av
// ls -la file
//           token->>[ls]
//                ->>[-a]
//                ->>[file]

char **cell_split_line(char *line){
    char            **chTokens;
    unsigned int    uintPosition;
    size_t          stBuffsize;

    stBuffsize = BUFSIZ;
    uintPosition = 0;
    chTokens = Malloc(stBuffsize * sizeof *chTokens);

    for (char *token = strtok(line, DEL); token; token=strtok(NULL, DEL) ){
        
        chTokens[uintPosition++] = token;
        if (uintPosition > stBuffsize){
            stBuffsize *= 2;
            chTokens = Realloc(chTokens, stBuffsize * sizeof(*chTokens));
        }
    }

    chTokens[uintPosition] = NULL; // this is a sentinal value 
    return (chTokens);
}



char *cell_read_line(void){
    
    char    *chBuff;
    size_t   bufSize;
    char     cwd[BUFSIZ];
    
    chBuff = NULL; // getline() will take care of that
    bufSize = 0;

   //check if interactive mode

   if(isatty(fileno(stdin))){
        
        if(intStatus)
            p("⚛"C"[%s]"RED"[%d]"RST"⚛ > ", 
					Getcwd(cwd, BUFSIZ), 
					intStatus);
        else
			p("⚛"C"[%s]"RST" > ", 
					Getcwd(cwd, BUFSIZ));
   }

    GetLine(&chBuff, &bufSize, stdin);
    return (chBuff);
}

int main(){

    char    *chLine;
    char    **args;

    printBanner();
    // REPL
    // READ-> EVALUATE-> PRINT-> LOOP

    // 1) prompt + get line
    while((chLine = cell_read_line())){
        
        // 2) get the tokens gettok
        //              av->>[ls]
        //                ->>[-a]
        //                ->>[file]
        //              -> lexing->parsing EVALUATING
        args = cell_split_line(chLine);

        // for (int i = 0; args[i]; ++i)
        //     p("%s\n", args[i]);

        // 2.1) check if cd command
		if (args[0] && !strcmp(args[0], "cd"))
			Chdir(args[1]);


        // 3) Exec
        cell_execute(args);

        // 4) freeeee
        free(chLine);
        free(args);
        
    }
    return EXIT_SUCCESS;
}