#include "cell.h"

int cell_exit(char **args){

    (void)args;
    dbzSpinnerLoading();
    exit(EXIT_SUCCESS);
}

int cell_env(char **args){

    // extern -> this variable exist but it's defined somewhere else!
	//Because environ is defined in the C runtime and not directly in your program, you need to declare it as extern to tell the compiler:
    //"This variable exists somewhere else, not defined here, but I want to use it.
    extern char **environ;

    (void)args;

    if(!environ)
        return (1);

    for(int i  = 0; environ[i]; i++)
        p("%s\n", environ[i]);

    return(0);
}


int cell_echo(char **args){
    int intStart = -1;
    bool newLine = true;

    if(!args || !args[0])
        return(1);

    if(args[1] && !strcmp(args[1], "-n")){
        newLine = false;
        intStart = 2;
    }

    for (int i = intStart; args[i]; i++){
		p("%s", args[i]);
		if (args[i + 1])
			p(" ");
	}

    // Print newline if -n option is not present
	if (newLine)
		p("\n");

	return (0);
}