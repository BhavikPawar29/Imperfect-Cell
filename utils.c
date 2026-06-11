#include "cell.h"

//  WRAPPERS


/**
 * Chdir - Changes current working directory with error handling
 * @path: Directory path to change to
 * Corner cases:
 * - NULL path: prints error
 * - Non-existent path: prints error
 * - Permission denied: prints error
 */

void Chdir(const char *path){
    if(!path){
        fprintf(stderr, RED"cd: path argument required\n"RST);
		return ;
    }

    if(chdir(path) == -1)
        perror(RED"cd falied"RST);
}

// void Getcwd(char  *buff, size_t size){

//     if(NULL == getcwd(buff, size))
//         perror(RED"getcwd FAILED"RST);
// }

void *Malloc(size_t size){
    void *ptr;

    if(size == 0)
        return(NULL);
    ptr = malloc(size);

    if(!ptr){
        perror(RED"Malloc Failed"RST);
        exit(EXIT_FAILURE);
    }

    return (ptr);
}

void *Realloc(void *ptr, size_t size){
    void *new_Ptr;

    new_Ptr = realloc(ptr, size);

    if(!new_Ptr && size != 0){
        perror(RED"Realloc Failed"RST);
        exit(EXIT_FAILURE);
    }
    return (new_Ptr);
}

/**
 * Fork - Creates a new process with error handling
 * Return: PID of child on success, -1 on failure
 * Corner cases:
 * - System resource limits: prints error and exits
 * - Process table full: prints error and exits
 */

pid_t Fork(void){
    pid_t   pid;

    pid = fork();

    if(pid<0){
        perror(RED"Fork Failed"RST);
        exit(EX_OSERR);
    }

    return (pid);
}


void Execvp(const char *file, char *const argv[]){
    if(!file || !argv){
        fprintf(stderr, RED"Execvp: invalid arguments\n"RST);
        exit(EXIT_FAILURE);
    }

    if(execvp(file, argv) == -1){
        perror(RED"💥CELL_Jr failed💥"RST);
		exit(EX_UNAVAILABLE);
    }
}

pid_t Wait(int *status){
    pid_t result;

    if(!status){
        fprintf(stderr, RED"Wait: status argument required\n"RST);
		return (-1);
    }

    result = wait(status);

    if(result == -1)
        perror(RED"Wait failed"RST);
    if(WIFEXITED(*status))
        *status = WEXITSTATUS(*status);

    return(result);
}

pid_t Waitpid(pid_t pid, int *status, int options){
    pid_t   result;

    if(!status)
        return (-1);
    result = waitpid(pid, status, options);

    if(result == -1)
        perror(RED"Waitpid failed"RST);

    if(WIFEXITED(*status))
        *status = WEXITSTATUS(*status);

    return (result);
    
}

void dbzSpinnerLoading(){
    const char *charging[] = {
        "[            ]",
        "[=           ]",
        "[==          ]",
        "[===         ]",
        "[====        ]",
        "[=====       ]",
        "[======      ]",
        "[=======     ]",
        "[========    ]",
        "[=========   ]",
        "[==========  ]",
        "[=========== ]",
        "[===========💥]",
    };
    const int frames = sizeof(charging) / sizeof(charging[0]);

	p(RED"Shutting down...\n"RST);

    // Loop through the "charging" animation for 3 seconds
    for (int i = 0; i < frames; i++) {
        p("\r" Y "%s" RST, charging[i]);
        fflush(stdout);  // Force update the console
        usleep(421337);  
    }
	p(C"\n✅ EXIT ✅\n"RST);
	exit(EX_OK);
}

void GetLine(char **lineptr, size_t *n, FILE *stream){
    if(!lineptr || !stream){
        fprintf(stderr, RED"Getline: invalid arguments\n"RST);
		return ;
    }

    if(getline(lineptr, n, stream) == -1){
        free(*lineptr);

        *lineptr = NULL;

        if(feof(stream))
            p(RED"[EOF]"RST"\n");

        else
            perror(RED"Getline failed"RST);
    }
}

char *Getcwd(char *buf, size_t size)
{
	char	*result;

	result = getcwd(buf, size);
	if (!result)
		perror(RED"Getcwd failed"RST);
	return (result);
}


void printBanner(void){
    /*  Optional informational text
    p(G"\n=== CELL TERMINAL INITIALIZED ===\n"RST);
    p(G"Imperfect Shell | v1.0 - the basic/simple idea of a shell\n"RST);
    p(G"Read–Evaluate/parse–Print/execute–Loop\n\n"RST);
    */

   p(
    G
    " ██████ ███████ ██      ██          ██    ██  ██     ██████  \n"
    "██      ██      ██      ██          ██    ██ ███    ██  ████ \n"
    "██      █████   ██      ██          ██    ██  ██    ██ ██ ██ \n"
    "██      ██      ██      ██           ██  ██   ██    ████  ██ \n"
    " ██████ ███████ ███████ ███████       ████    ██ ██  ██████  \n"
    "                                                             \n"
    RST
    );

}