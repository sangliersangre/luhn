/*  system.h  */

/* Include this file  _after_ system headers if possible.  */

#ifndef SYSTEM_H
#define SYSTEM_H 1

#include <limits.h>

// #include <attribute.h> - only GNU
#include "attribute.h"

/* ISDIGIT differs from isdigit, as follows:
   - Its arg may be any int or unsigned int; it need not be an unsigned char
     or EOF.
   - It's typically faster.
   POSIX says that only '0' through '9' are digits.  Prefer ISDIGIT to
   isdigit unless it's important to use the locale's definition
   of 'digit' even when the host does not conform to POSIX.  */
#define ISDIGIT(c) ((unsigned int) (c) - '0' <= 9)

/* @TODO: Should do more efficient variant? */
#define ISSPACE(c) (((c) == ' ') || ((c) == '\t') || ((c) == '\n'))

/* Convert a possibly-signed character to an unsigned character.  This is
   a bit safer than casting to unsigned char, since it catches some type
   errors that the cast doesn't.  */
static inline unsigned char to_uchar (char ch) { return ch; }

/* Factor out some of the common --help and --version processing code.  */

/* These enum values cannot possibly conflict with the option values
   ordinarily used by commands, including CHAR_MAX + 1, etc.  Avoid
   CHAR_MIN - 1, as it may equal -1, the getopt end-of-options value.  */
enum
{
    GETOPT_HELP_CHAR    = (CHAR_MIN - 2),
    GETOPT_VERSION_CHAR = (CHAR_MIN - 3)
};

#define GETOPT_HELP_OPTION_DECL \
    "help", no_argument, NULL, GETOPT_HELP_CHAR
#define GETOPT_VERSION_OPTION_DECL \
    "version", no_argument, NULL, GETOPT_VERSION_CHAR
/* #define GETOPT_SELINUX_CONTEXT_OPTION_DECL \
    "context", optional_argument, NULL, 'Z' */

#define case_GETOPT_HELP_CHAR           \
    case GETOPT_HELP_CHAR:            \
        usage (EXIT_SUCCESS);         \
        break;


/* Program_name must be a literal string.
   Usually it is just PROGRAM_NAME.  */
#define USAGE_BUILTIN_WARNING \
    "\n" \
"NOTE: your shell may have its own version of %s, which usually supersedes\n" \
"the version described here.  Please refer to your shell's documentation\n" \
"for details about the options it supports.\n"

#define HELP_OPTION_DESCRIPTION \
"    --help      display this help and exit\n"
#define VERSION_OPTION_DESCRIPTION \
"       --version   output version information and exit\n"

#define proper_name(x) (x)

static inline const char *
proper_name_lite (const char *name_ascii, const char *name_utf8)
{
    // @TODO Check if terminal can accept Unicode symbols?
    return (strcmp (name_ascii, name_utf8) != 0) ? name_utf8 : name_ascii;
}

#include "version.h"

char *program_name = "--PROGRAM_NAME--";

static inline void
set_program_name (char *Program_name)
{
    extern char *program_name;


    /* Remove '/' and all previous symbols in filename string. */

    size_t len = strlen(Program_name);

    if (len > 0)
    {
        size_t  i = len - 1;

        while (Program_name[i] != '/' && i > 0)
            {  --i; }

        //if (i >= 0) ++i; // always true cause unsigned
                           // what would be if 'i' would be of int type?
        ++i;

        program_name = &Program_name[i];
    }
      //else program_name = PROGRAM_NAME
}

#define case_GETOPT_VERSION_CHAR(Program_name, Authors)         \
    case GETOPT_VERSION_CHAR:                     \
        fprintf (stdout, "%s: version %s, authors: %s\n", \
                 Program_name, VERSION, Authors);   \
        exit (EXIT_SUCCESS);                     \
        break;

/* Use a macro rather than an inline function, as this references
   the global program_name, which causes dynamic linking issues
   in libstdbuf.so on some systems where unused functions
   are not removed by the linker.  */
#define emit_try_help() \
    do \
    { \
        fprintf (stderr, "Try '%s --help' for more information.\n", \
                 program_name); \
    } \
    while (0)

void usage (int status) ATTRIBUTE_NORETURN;

#endif /*  SYSTEM_H  */
// end  system.h
/* vi: set et ts=4 sw=4: */
