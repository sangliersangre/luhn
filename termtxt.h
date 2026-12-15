/*  termtxt.h  */

#ifndef TERMTXT_H
#define TERMTXT_H 1

/* ANSI escape sequences for color output mode.  */
#define C_ESC      '\x1b'
#define C_LBR      '['
#define C_FIN      'm'
#define C_SPR      ';'
/* ANSI text effects.  */
#define I_RESET           0
#define I_BOLD            1
#define I_FAINT           2
#define I_UNDERLINE       4
#define I_BLINKING        5
#define I_INVERSE         7
/* Foreground and background.  */
#define I_FG              30
#define I_BG              40
/* Colors.  */
#define I_BLACK           0
#define I_RED             1
#define I_GREEN           2
#define I_YELLOW          3
#define I_BLUE            4
#define I_MAGENTA         5
#define I_CYAN            6
#define I_WHITE           7

/* String combinations */
#define S_RESET           "\x1b[0m"


#endif  /*  TERMTXT_H  */
// end termtxt.h
/* :vi set et ts=4 sw=4: */
