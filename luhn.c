/*  luhn.c  */
/*
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 *
 *  Counts control digit using Luhn algorithm.
 *  Start date: December 2026
 *
 *  URL: https://github.com/sangliersangre/luhn
 *
 *  Please do compile with option: -std=c2x
 *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 */

/*
 * -----------------------------------------------------------------
 *   USAGE:
 *
 *    1. luhn 1234567
 *       Output:
 *         1234567x
 *
 *    1.a. luhn 1234567 7654321 ...
 *       Output:
 *         1234567x
 *         7654321y
 *         ...
 *
 *    2. luhn -s 1234567                (or: luhn --single 1234567)
 *       Output:
 *         x
 *
 *    2.a. luhn -s 1234567 7654321 ...
 *       Output:
 *         x
 *         y
 *         ...
 *
 *    3. luhn -v 1234567                (or: luhn --verbose 1234567)
 *       Output:
 *         Input parameter [1]: 1234567
 *             Counted Luhn algorithm digit: x
 *             Concatenated string: 1234567x
 *
 *    3.a. luhn -v 1234567 7654321
 *       Output:
 *         Input parameter [1]: 1234567
 *             Counted Luhn algorithm digit: x
 *             Concatenated string: 1234567x
 *         Input parameter [2]: 7654321
 *             Counted Luhn algorithm digit: y
 *             Concatenated string: 7654321y
 *         ...
 *
 *    4. luhn -c[v/s/i] 1234567 [...]     (or: luhn --color 1234567)
 *       Coloured output.
 *
 *    5. cat filename1.txt | luhn -i        (or: ... | luhn --stdin)
 *       Output:
 *         1234567x
 *         7654321y
 *         ...
 *
 *    6. luhn -i < filename1.txt > filename2.txt
 *       Input:  <-<-<  filename1.txt
 *       Output: >->->  filename2.txt
 *
 * -----------------------------------------------------------------
 */

// #if 0
// by-passing Clang restrictions for "#if 0" permanent comments
#undef CLANG_IFDEF_0
#ifdef CLANG_IFDEF_0
//**============================================================================

    " \
    Luhn Algorithm  \
    "

    The "Luhn algorithm" or "Luhn formula" (creator: IBM scientist Hans Peter Luhn),
    also known as the "modulus 10" or "mod 10" algorithm, is a simple check digit
    formula used to validate a variety of identification numbers.
    The purpose is to design a numbering scheme in such a way that when a human
    is entering a number, a computer can quickly check it for errors.

    It is not intended to be a cryptographically secure hash function; it was
    designed to protect against accidental errors, not malicious attacks. Most
    credit card numbers and many government identification numbers use the
    algorithm as a simple method of distinguishing valid numbers from mistyped
    or otherwise incorrect numbers.

    " \
    Description \
    "

    The check digit is computed as follows:

    1. Drop the check digit from the number (if it''s already present). This
       leaves the payload.
    2. Start with the payload digits and double every second digit (a digit in
       an odd position in reversed order) when numbered from the left.
    3. Process the payload from right-to-left. If a doubled digit exceeds 9,
       subtract 9 from the digit.
    4. Sum all the resulting digits (including the ones that were not doubled).
    5. The check digit is calculated by
       " (10 − (s mod 10)) mod 10 ",
       where s is the sum from step 4.
       This is the smallest number (possibly zero) that must be added to s
       to make a multiple of 10.

    " \
    Example for computing check digit \
    "

    Assume an example of an account number 1789372997 (just the "payload",
    check digit not yet included):

    Digits reversed:  |  7  |  9  |  9  |  2  |  7  |  3  |  9  |  8  |  7  |  1  |
    Multipliers:      |  2  |  1  |  2  |  1  |  2  |  1  |  2  |  1  |  2  |  1  |
                      |  =  |  =  |  =  |  =  |  =  |  =  |  =  |  =  |  =  |  =  |
                      | 14  |  9  | 18  |  2  | 14  |  3  | 18  |  8  | 14  |  1  |
    Sum digits        |  5  |  9  |  9  |  2  |  5  |  3  |  9  |  8  |  5  |  1  |
                 /*   |(1+4)|     |(1+8)|     |(1+4)|     |(1+8)|     |(1+4)|     |   */

    The sum of the resulting digits is 56.

    The check digit is equal to
    (10 − (56 mod 10)) mod 10 = 4.

    This makes the full account number read 17893729974.

//**============================================================================
#endif


#include <stdio.h>
#include <stdlib.h>                             // needed for EXIT_SUCCESS, EXIT_FAILURE, etc.
#include <getopt.h>                             // getopt_long()
#include <string.h>                             // strlen()
#include <stdbool.h>

#include "system.h"
#include "termtxt.h"

/* The official name of this program.  */
#define PROGRAM_NAME "luhn"

#define AUTHORS proper_name_lite ("sangliersangre", \
                                  "\360\237\220\227 Sanglier \360\237\252\242  Sangre \360\237\251\270")
//#define AUTHORS proper_name ("sangliersangre")

/* For long options that have no equivalent short option, use a
   non-character as a pseudo short option, starting with CHAR_MAX + 1.  */

enum
{
    CHECK = CHAR_MAX + 1
};

static struct option const long_options[] =
{
    {"color",   no_argument, NULL, 'c'},
    {"verbose", no_argument, NULL, 'v'},
    {"single",  no_argument, NULL, 's'},
    {"stdin",   no_argument, NULL, 'i'},
    {"check",   no_argument, NULL, CHECK},
    {GETOPT_HELP_OPTION_DECL},
    {GETOPT_VERSION_OPTION_DECL},
    {NULL, 0, NULL, 0}
};

typedef unsigned char byte;

#define MIN_STR_LEN     2
#define MAX_STR_LEN     254

#define WARN_UNCORR_LEN       "[ERR]: Too short or too long input string!\n"
#define WARN_UNCORR_SYM       "[ERR]: Uncorrect symbol in input string on [pos]: [%d]\n"


void
usage (int status) {
    if (status != EXIT_SUCCESS)
        emit_try_help ();
    else
    {
        printf ("\
Usage: %s [OPTION]... NUMERIC STRING [NUMERIC STRING 2 ... NUMERIC STRING N]\n\
  or:  %s  OPTION\n\
",
                program_name, program_name);
        fputs ("\
   -c, --color     color output\n\
   -v, --verbose   verbose output\n\
   -s, --single    single digit output\n\
   -i, --stdin     get input data from STDIN\n\
       --check     check number with added last Luhn digit\n\
   ", stdout);
        fputs (HELP_OPTION_DESCRIPTION, stdout);
        fputs (VERSION_OPTION_DESCRIPTION, stdout);
    }
    exit (status);
}

/* Checks the size of input string.  */
ATTRIBUTE_ALWAYS_INLINE
ATTRIBUTE_UNSEQUENCED
static inline bool
is_approp_sz (const char chk_str[restrict static 1])                                   //(const char * const chk_str)
{
    size_t size_chs = strlen (chk_str);                                                // length without ending '\0'

    return ( (size_chs >= MIN_STR_LEN) && (size_chs <= MAX_STR_LEN) );
}

/* returns -(symbol position) if there was unsufficient symbol in input string */
ATTRIBUTE_ALWAYS_INLINE
ATTRIBUTE_UNSEQUENCED                                                                  // Pure function, attribute [[unsequenced]]
static inline short int                                                                // 'static' - trying to force 'inline'
makeLuhn (const char inval[restrict static MIN_STR_LEN])
{
    const size_t length = strlen (inval);

    const bool parity = (length % 2 == 0);

    register size_t sum = 0;

    for (size_t i = 0; i < length; ++i)
    {
        const char ch = inval[i];

        register byte digit;

        if (ISDIGIT (ch))                                                                // (ch >= '0' && ch <= '9')
        {
            digit = inval[i] - '0';
        }
        else
        {
            return -(i + 1);
        }

        if ( (i % 2 == 0) != parity )
        {
            digit *= 2;

            if (digit > 9)
            {
                digit -= 9;
            }
        }

        sum += digit;
    }

    return ( (sum % 10 == 0)
             ? 0
             : 10 - sum % 10 );

}

void
prepare_result (const char inval[restrict static MIN_STR_LEN],
                const bool color, const bool verbose,
                const bool single, const bool check,
                int str_num)
{
    if (is_approp_sz (inval))
    {
        if (check) 
        {
            
            size_t i = MIN_STR_LEN;                                       // no sense to use 0
            while (inval[i] != '\0')
                { ++i; }
            --i;

            char buffer[MAX_STR_LEN] = {0};
            
            size_t j;
            for (j = 0; j < i; ++j) 
            {
                buffer[j] = inval[j];
            }

            buffer[j+1] = '\0';

            const short int cld = makeLuhn (buffer);

            if (cld >= 0)
            {

                if ( ISDIGIT (inval[i]) )
                {
                    const short int checked_digit = inval[i] - '0';

                    if (cld == checked_digit)
                    {
                        if (color)
                        {
                            if (str_num % 2)
                            {
                                fprintf (stdout, "%c%c%d%c%s%s" \
                                                 "%c%c%d%c%d%s ",
                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_YELLOW,
                                                  C_FIN,
                                              buffer,
                                                  S_RESET,

                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_RED,
                                                  C_FIN,
                                              checked_digit,
                                                  S_RESET
                                                  );
                            }
                            else
                            {
                                 fprintf (stdout, "%c%c%d%c%s%s" \
                                                 "%c%c%d%c%d%s ",
                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_GREEN,
                                                  C_FIN,
                                              buffer,
                                                  S_RESET,

                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_BLUE,
                                                  C_FIN,
                                              checked_digit,
                                                  S_RESET
                                                  );
                            }

                            fprintf (stdout, "%c%c%d%cis valid%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_CYAN,
                                              C_FIN,
                                              S_RESET
                                              );
                        }
                        else // (!color)
                            fprintf (stdout, "%s is valid\n", inval);
                    }
                    else // (cld != checked_digit)
                    {
                        if (color)
                        {
                            if (str_num % 2)
                            {
                                fprintf (stdout, "%c%c%d%c%s%s" \
                                                 "%c%c%d%c%d%s ",
                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_YELLOW,
                                                  C_FIN,
                                              buffer,
                                                  S_RESET,

                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_RED,
                                                  C_FIN,
                                              checked_digit,
                                                  S_RESET
                                                  );
                            }
                            else
                            {
                                 fprintf (stdout, "%c%c%d%c%s%s" \
                                                 "%c%c%d%c%d%s ",
                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_GREEN,
                                                  C_FIN,
                                              buffer,
                                                  S_RESET,

                                                  C_ESC,
                                                  C_LBR,
                                                  I_FG + I_BLUE,
                                                  C_FIN,
                                              checked_digit,
                                                  S_RESET
                                                  );
                            }

                            fprintf (stdout, "%c%c%d%c%d%cis NOT VALID!%s",
                                              C_ESC,
                                              C_LBR,
                                              I_BOLD,
                                              C_SPR,
                                              I_FG + I_RED,
                                              C_FIN,
                                              S_RESET
                                              );
                            
                            fprintf (stdout, " (Last digit should be: ");
                            fprintf (stdout, "%c%c%d%c%d%c" \
                                             "%d" \
                                             "%s",
                                              C_ESC,
                                              C_LBR,
                                              I_BOLD,
                                              C_SPR,
                                              I_FG + I_RED,
                                              C_FIN,
                                        cld,
                                              S_RESET
                                              );
                            fprintf (stdout, ")\n");
                        }
                        else // (!color)
                            fprintf (stdout, "%s is NOT VALID! (Last digit should be: %d)\n", inval, cld);
                    }
                }
                else
                {
                    //print [ERR] wrong symbol on pos [i], e.g. (i+1) 
                    /* Uncorrect symbol in input string (not a digit) [ IN THE LAST CHECKED DIGIT ] */
                    /* print: "Uncorrect symbol in input string on [pos]: [%d]\n", (i+1)); */

                    if (color)
                        fprintf (stdout, \
                                         "%c%c%d%c%d%c" \
                                 WARN_UNCORR_SYM \
                                         "%s",

                                          C_ESC,
                                          C_LBR,
                                          I_BOLD,
                                          C_SPR,
                                          I_FG + I_RED,
                                          C_FIN,
                                 ((int) i + 1),
                                          S_RESET
                                          );
                    else
                        fprintf (stdout, WARN_UNCORR_SYM, ((int) i + 1));
                }

            }
            else  /* Uncorrect symbol in input string (not a digit) [ BEFORE CHECKED DIGIT ] */
            {
                /* print: "Uncorrect symbol in input string on [pos]: [%d]\n", (-cld)); */

                if (color)
                    fprintf (stdout, \
                                     "%c%c%d%c%d%c" \
                             WARN_UNCORR_SYM \
                                     "%s",

                                      C_ESC,
                                      C_LBR,
                                      I_BOLD,
                                      C_SPR,
                                      I_FG + I_RED,
                                      C_FIN,
                             (-cld),
                                      S_RESET
                                      );
                else
                    fprintf (stdout, WARN_UNCORR_SYM, (-cld));
            }
        }
        else /* !check : Other options.  */
        {

            const short int ld = makeLuhn (inval);

            if (ld >= 0)
            {
                if (single)
                    if (color)
                        if (str_num % 2)
                            fprintf (stdout, "%c%c%d%c%d%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_RED,
                                              C_FIN,
                                          ld,
                                              S_RESET
                                              );

                        else
                            fprintf (stdout, "%c%c%d%c%d%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_BLUE,
                                              C_FIN,
                                          ld,
                                              S_RESET
                                              );
                    else
                        fprintf (stdout, "%d\n", ld);
                else if (verbose)
                {
                    if (color)
                    {
                        fprintf (stdout, "Input parameter [" \
                                             "%c%c%d%c%d%c%d%s]: " \
                                             "%c%c%d%c%d%c%s%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_BOLD,
                                              C_SPR,
                                              I_FG + I_GREEN,
                                              C_FIN,
                                          str_num,
                                              S_RESET,

                                              C_ESC,
                                              C_LBR,
                                              I_FAINT,
                                              C_SPR,
                                              I_FG + I_YELLOW,
                                              C_FIN,
                                          inval,
                                              S_RESET
                                              );

                        fprintf (stdout, "    Counted Luhn algorithm digit: " \
                                             "%c%c%d%c%d%c%d%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_BOLD,
                                              C_SPR,
                                              I_FG + I_RED,
                                              C_FIN,
                                          ld,
                                              S_RESET
                                              );

                        fprintf (stdout, "    Concatenated string: " \
                                             "%c%c%d%c%s%s" \
                                             "%c%c%d%c%d%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_YELLOW,
                                              C_FIN,
                                          inval,
                                              S_RESET,

                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_RED,
                                              C_FIN,
                                          ld,
                                              S_RESET
                                              );
                    }
                    else
                    {
                        fprintf (stdout, "Input parameter [%d]: %s\n", str_num, inval);
                        fprintf (stdout, "    Counted Luhn algorithm digit: %d\n", ld);
                        fprintf (stdout, "    Concatenated string: %s%d\n", inval, ld);
                    }
                }
                else  /* Standart output.  */
                    if (color)
                        if (str_num % 2)
                            fprintf (stdout, "%c%c%d%c%s%s" \
                                             "%c%c%d%c%d%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_YELLOW,
                                              C_FIN,
                                          inval,
                                              S_RESET,

                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_RED,
                                              C_FIN,
                                          ld,
                                              S_RESET
                                              );
                        else
                            fprintf (stdout, "%c%c%d%c%s%s" \
                                             "%c%c%d%c%d%s\n",
                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_GREEN,
                                              C_FIN,
                                          inval,
                                              S_RESET,

                                              C_ESC,
                                              C_LBR,
                                              I_FG + I_BLUE,
                                              C_FIN,
                                          ld,
                                              S_RESET
                                              );
                    else
                        fprintf (stdout, "%s%d\n", inval, ld);

            }
            else  /* Uncorrect symbol in input string (not a digit) */
            {
                /* print: "Uncorrect symbol in input string on [pos]: [%d]\n", (-ld)); */

                if (color)
                    fprintf (stdout, \
                                     "%c%c%d%c%d%c" \
                             WARN_UNCORR_SYM \
                                     "%s",

                                      C_ESC,
                                      C_LBR,
                                      I_BOLD,
                                      C_SPR,
                                      I_FG + I_RED,
                                      C_FIN,
                             (-ld),
                                      S_RESET
                                      );
                else
                    fprintf (stdout, WARN_UNCORR_SYM, (-ld));
            }

        } /////////////////////////
    }
    else  /* Uncorrect length of the input string.
             Too short or too long.  */
    {
        if (color)
            fprintf (stdout, \
                             "%c%c%d%c%d%c" \
                     WARN_UNCORR_LEN \
                             "%s",

                              C_ESC,
                              C_LBR,
                              I_BOLD,
                              C_SPR,
                              I_FG + I_RED,
                              C_FIN,
                              S_RESET
                              );
        else
            fprintf (stdout, WARN_UNCORR_LEN);
    }

}

int
main (int argc, char* argv[argc+1])
{
    /* Variables that are set according to the specified options.  */
    bool pr_color = false;
    bool pr_verbose = false;
    bool pr_single = false;
    bool g_stdin = false;
    bool v_check = false;

    set_program_name (argv[0]);

    int optc;

    while ( (optc = getopt_long (argc, argv, "cvsi", long_options, NULL)) != -1 )
        switch (optc)
        {
            case 'c': /* Color output.  */
                pr_color = true;
                break;

            case 'v': /* Verbose output.  */
                pr_verbose = true;
                break;

            case 's': /* Single digit output.  */
                pr_single = true;
                break;

            case 'i': /* Get data from stdin.  */
                g_stdin = true;
                break;

            case CHECK: /* Check number with last Luhn digit.  */
                v_check = true;
                break;

            case_GETOPT_HELP_CHAR;

            case_GETOPT_VERSION_CHAR (PROGRAM_NAME, AUTHORS);

            default:
                usage (EXIT_FAILURE);
        }

    int argint = optind;

    do
    {

        if (argint < argc)
        {
            prepare_result (argv[argint],
                            pr_color, pr_verbose, pr_single, v_check,
                            argint - 1);   // @TODO: check all cases for (argint-1) [weak point]- should be more complex value?
        }
        else  /* (argc >= argint) e.g. no string parameters sent to program.   */
        {
            if (g_stdin)
            {
                char word[MAX_STR_LEN];
                int ch;           // must be integer, 'cause 'char' type couldn't hold EOF
                int offset = 0;
                int word_count = 0;

                while ( (ch = getchar()) != EOF )
                {
                    if (ISSPACE(ch))
                    {
                        word[offset] = '\0';

                        if (offset > 0)
                        {
                            ++word_count;
                            prepare_result (word,
                                            pr_color, pr_verbose, pr_single, v_check,
                                            word_count);
                        }
                        offset = 0;
                    }
                    else
                    {
                        word[offset] = ch;
                        ++offset;

                        if (offset == MAX_STR_LEN - 1)
                        {
                            word[offset] = '\0';
                            ++word_count;
                            prepare_result (word,
                                            pr_color, pr_verbose, pr_single, v_check,
                                            word_count);
                            offset = 0;
                        }
                    }
                }
            }
            else
                usage (EXIT_FAILURE);
        }

    }
    while (++argint < argc);

    exit (EXIT_SUCCESS);

} // end main
/* vi: set et ts=4 sw=4: */
