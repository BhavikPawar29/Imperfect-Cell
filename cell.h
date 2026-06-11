#ifndef CELL_H
#define CELL_H

# include <unistd.h>
# include <stdbool.h>
# include <stdlib.h>
# include <stdio.h>
# include <errno.h>
# include <string.h>
# include <sys/wait.h>
# include <sysexits.h>

#define Y       "\033[1;33m"
#define G       "\033[1;32m"
#define C       "\033[1;36m"
#define RED     "\033[1;31m"
#define RST     "\033[0m"

#define p(...)	printf(__VA_ARGS__)

#define DEL "\n\t \v\f\r"
#define ERROR(msg) fprintf(stderr, RED msg RST "\n")
#define CELL_JR 0


enum{
	OK,     /* Operation succeeded */
	ERROR   /* Operation failed */
};

typedef struct s_builtitn{
    const char  *builtin_name;
    int (*foo)(char **);
}type_builtin;

/*
** Built-in command function prototypes
** Each returns 0 on success, non-zero on failure
*/
int	cell_echo(char **args);  /* Echo command implementation */
int	cell_env(char **args);   /* Environment variables display */
int	cell_exit(char **args);  /* Shell exit command */

/*
** Dragon Ball Z themed utility functions
*/
void 	dbzSpinnerLoading();  /* Animated loading spinner */
void	printBanner(void);    /* Shell banner display */

/*
** System call wrappers with error handling
** Each wrapper checks for errors and handles them appropriately
*/
void	Chdir(const char *path);      /* Change directory */
pid_t	Fork(void);                   /* Process creation */
void	Execvp(const char *file, char *const argv[]); /* Execute program */
pid_t	Wait(int *status);
pid_t	Waitpid(pid_t pid, int *status, int options); /* Wait for process */
void	*Malloc(size_t size);         /* Memory allocation */
void	*Realloc(void *ptr, size_t size); /* Memory reallocation */
char	*Getcwd(char *buf, size_t size); /* Get current directory */
void	GetLine(char **lineptr, size_t *n, FILE *stream); /* Read line */


#endif
